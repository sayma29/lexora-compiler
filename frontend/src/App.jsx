
import { useState } from 'react'
import Editor from '@monaco-editor/react'
import './App.css'

const samples = {
  C: `#include <stdio.h>

int main() {
    printf("Hello, Lexora!");
    return 0;
}`,
  'C++': `#include <iostream>
using namespace std;

int main() {
    cout << "Hello, Lexora!";
    return 0;
}`,
  Java: `public class Main {
    public static void main(String[] args) {
        System.out.println("Hello, Lexora!");
    }
}`
}

const editorLanguages = {
  C: 'c',
  'C++': 'cpp',
  Java: 'java'
}

function App() {
  const [language, setLanguage] = useState('C++')
  const [code, setCode] = useState(samples['C++'])
  const [input, setInput] = useState('')
  const [output, setOutput] = useState(
    'Your program output will appear here.'
  )
  const [hasRun, setHasRun] = useState(false)
  const [loading, setLoading] = useState(false)

  const changeLanguage = (value) => {
    setLanguage(value)
    setCode(samples[value])
    setOutput('Language changed. Ready to write your code.')
    setHasRun(false)
  }

  const handleRun = async () => {
    if (!code.trim()) {
      setOutput('Please write some code first.')
      return
    }

    setLoading(true)
    setHasRun(true)
    setOutput('Compiling and running your code...')

    try {
      const response = await fetch('http://127.0.0.1:5000/run', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json'
        },
        body: JSON.stringify({
          language,
          code,
          input
        })
      })

      const data = await response.json()

      if (!response.ok) {
        setOutput(data.output || 'Request failed.')
        return
      }

      setOutput(
        (data.success
          ? 'Execution successful\n\n'
          : 'Execution failed\n\n') +
        (data.output || 'No output received.')
      )
    } catch (error) {
      setOutput(
        'Cannot connect to Lexora backend.\n' +
        'Please make sure the backend server is running.'
      )
    } finally {
      setLoading(false)
    }
  }

  return (
    <div className="app">
      <aside className="sidebar">
        <div className="brand">
          <div className="brand-icon">L</div>
          <span>LEXORA</span>
        </div>

        <div className="side-section">
          <p className="side-label">WORKSPACE</p>
          <div className="side-link active">⌘ &nbsp; Compiler</div>
          <div className="side-link">▤ &nbsp; My Programs</div>
          <div className="side-link">◷ &nbsp; History</div>
        </div>

        <div className="sidebar-bottom">
          <div className="side-link">⚙ &nbsp; Settings</div>
          <div className="profile">
            <div className="avatar">L</div>
            <div>
              <strong>Lexora User</strong>
              <small>Free workspace</small>
            </div>
          </div>
        </div>
      </aside>

      <main className="main">
        <header className="topbar">
          <div>
            <span className="breadcrumb">Workspace</span>
            <span className="breadcrumb-separator"> / </span>
            <strong>Online Compiler</strong>
          </div>

          <div className="status">
            <span className="status-dot"></span>
            Compiler workspace
          </div>
        </header>

        <section className="workspace">
          <div className="page-heading">
            <div>
              <h1>Online Compiler</h1>
              <p>Write, compile and test your code in one place.</p>
            </div>
            <span className="version">LEXORA v1.0</span>
          </div>

          <div className="toolbar">
            <div className="file-tab">
              <span className="file-dot"></span>
              <span>
                main.
                {language === 'C'
                  ? 'c'
                  : language === 'C++'
                    ? 'cpp'
                    : 'java'}
              </span>
            </div>

            <div className="toolbar-actions">
              <label htmlFor="language">Language</label>

              <select
                id="language"
                value={language}
                onChange={(e) => changeLanguage(e.target.value)}
                disabled={loading}
              >
                <option>C</option>
                <option>C++</option>
                <option>Java</option>
              </select>

              <button
                className="run-button"
                onClick={handleRun}
                disabled={loading}
              >
                {loading ? 'Running...' : '▶ Run Code'}
              </button>
            </div>
          </div>

          <div className="editor-panel">
            <div className="panel-heading">
              <span>CODE EDITOR</span>
              <span className="editor-hint">
                Monaco Editor · {language}
              </span>
            </div>

            <div className="editor">
              <Editor
                height="360px"
                language={editorLanguages[language]}
                theme="vs-dark"
                value={code}
                onChange={(value) => setCode(value ?? '')}
                options={{
                  fontSize: 14,
                  fontFamily: 'Consolas, monospace',
                  minimap: { enabled: false },
                  lineNumbers: 'on',
                  automaticLayout: true,
                  scrollBeyondLastLine: false,
                  tabSize: 4,
                  wordWrap: 'off',
                  padding: { top: 15, bottom: 15 },
                  roundedSelection: true,
                  suggestOnTriggerCharacters: true
                }}
              />
            </div>
          </div>

          <div className="bottom-panels">
            <section className="input-panel">
              <div className="panel-heading">
                <span>CUSTOM INPUT</span>
                <span className="muted">STDIN</span>
              </div>

              <textarea
                className="input-area"
                placeholder="Enter your input here..."
                value={input}
                onChange={(e) => setInput(e.target.value)}
              />
            </section>

            <section className="output-panel">
              <div className="panel-heading">
                <span>OUTPUT</span>
                <span className="muted">
                  {hasRun ? 'STATUS' : 'CONSOLE'}
                </span>
              </div>

              <div className="output-content">
                <span className="output-symbol">&gt;_</span>
                <p style={{ whiteSpace: 'pre-wrap' }}>
                  {output}
                </p>
              </div>
            </section>
          </div>

          <footer className="footer">
            <span>LEXORA · Multi-Language Compiler</span>
            <span>Built for learning and programming</span>
          </footer>
        </section>
      </main>
    </div>
  )
}

export default App
