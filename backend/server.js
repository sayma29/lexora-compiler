const express = require("express");
const cors = require("cors");
const fs = require("fs/promises");
const os = require("os");
const path = require("path");
const { spawn } = require("child_process");

require("dotenv").config();

const app = express();
const PORT = 5000;

app.use(cors({ origin: "http://localhost:5173" }));
app.use(express.json({ limit: "64kb" }));

app.get("/", (req, res) => {
  res.json({ message: "Lexora Compiler Backend is Running!", status: "Success" });
});

app.get("/health", (req, res) => {
  res.json({ status: "OK", project: "Lexora Compiler" });
});

function runProcess(command, args, cwd, input = "", timeout = 5000) {
  return new Promise((resolve, reject) => {
    const child = spawn(command, args, {
      cwd,
      windowsHide: true,
      shell: false
    });

    let stdout = "";
    let stderr = "";
    let timedOut = false;
    let outputLimited = false;
    const maxOutput = 64 * 1024;

    const timer = setTimeout(() => {
      timedOut = true;
      child.kill();
    }, timeout);

    function collect(current, chunk, stream) {
      const next = current + chunk.toString();
      if (next.length > maxOutput) {
        outputLimited = true;
        child.kill();
        return next.slice(0, maxOutput);
      }
      return next;
    }

    child.stdout.on("data", chunk => {
      stdout = collect(stdout, chunk);
    });

    child.stderr.on("data", chunk => {
      stderr = collect(stderr, chunk);
    });

    child.on("error", error => {
      clearTimeout(timer);
      reject(error);
    });

    child.on("close", code => {
      clearTimeout(timer);
      resolve({ code, stdout, stderr, timedOut, outputLimited });
    });

    child.stdin.on("error", () => {});
    child.stdin.end(input);
  });
}

app.post("/run", async (req, res) => {
  const { language, code, input = "" } = req.body || {};

  const configs = {
    C: {
      filename: "main.c",
      compiler: "gcc",
      compileArgs: file => [file, "-std=c11", "-o", "program.exe"],
      execute: ["./program.exe"]
    },
    "C++": {
      filename: "main.cpp",
      compiler: "g++",
      compileArgs: file => [file, "-std=c++17", "-o", "program.exe"],
      execute: ["./program.exe"]
    },
    Java: {
      filename: "Main.java",
      compiler: "javac",
      compileArgs: file => [file],
      execute: ["java", "-cp", ".", "Main"]
    }
  };

  if (!configs[language] || typeof code !== "string" ||
      typeof input !== "string" || !code.trim()) {
    return res.status(400).json({
      success: false,
      output: "Invalid language, code, or input."
    });
  }

  let tempDir;

  try {
    tempDir = await fs.mkdtemp(path.join(os.tmpdir(), "lexora-"));
    const config = configs[language];
    await fs.writeFile(path.join(tempDir, config.filename), code, "utf8");

    const compile = await runProcess(
      config.compiler,
      config.compileArgs(config.filename),
      tempDir,
      "",
      15000
    );

    if (compile.code !== 0 || compile.timedOut || compile.outputLimited) {
      return res.json({
        success: false,
        output: compile.stderr || compile.stdout ||
          (compile.timedOut ? "Compilation timed out." : "Compilation failed.")
      });
    }

    const execution = await runProcess(
      config.execute[0],
      config.execute.slice(1),
      tempDir,
      input,
      5000
    );

    let output = execution.stdout;
    if (execution.stderr) output += "\n" + execution.stderr;
    if (execution.timedOut) output += "\nExecution timed out.";
    if (execution.outputLimited) output += "\nOutput limit reached.";

    res.json({
      success: execution.code === 0 && !execution.timedOut,
      output: output || (execution.code === 0 ? "(No output)" : "Program failed.")
    });

  } catch (error) {
    res.status(500).json({
      success: false,
      output: "Execution error: " + error.message
    });
  } finally {
    if (tempDir) {
      await fs.rm(tempDir, { recursive: true, force: true }).catch(() => {});
    }
  }
});

app.listen(PORT, "127.0.0.1", () => {
  console.log(`Lexora backend running at http://localhost:${PORT}`);
});
