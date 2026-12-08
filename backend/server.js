const express = require("express");
const cors = require("cors");
require("dotenv").config();

const app = express();
const PORT = 5000;

app.use(cors());
app.use(express.json());

app.get("/", (req, res) => {
  res.json({
    message: "Lexora Compiler Backend is Running!",
    status: "Success",
  });
});

app.get("/health", (req, res) => {
  res.json({
    status: "OK",
    project: "Lexora Compiler",
  });
});

app.listen(PORT, () => {
  console.log(`Lexora backend running at http://localhost:${PORT}`);
});