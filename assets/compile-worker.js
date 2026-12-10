// Preklad C kodu na WebAssembly (clang bezi primo v prohlizeci).
import { runClang } from './clang/bundle.js';

const dec = new TextDecoder();

self.onmessage = async (e) => {
  const { id, files } = e.data;
  let log = '';
  const collect = b => { if (b) log += dec.decode(b, { stream: true }); };
  const sources = Object.keys(files).filter(n => n.endsWith('.c'));
  try {
    const out = await runClang(
      ['clang', '-std=gnu11', '-O1', '-Wall', '-Wextra', '-Wno-unused-parameter', ...sources, '-o', 'main.wasm'],
      files,
      {
        stdout: collect, stderr: collect,
        fetchProgress: ({ totalLength, doneLength }) => {
          self.postMessage({ id, progress: totalLength ? doneLength / totalLength : 0 });
        },
      });
    self.postMessage({ id, ok: true, wasm: out['main.wasm'], log });
  } catch (err) {
    if (err && typeof err.code === 'number') {
      self.postMessage({ id, ok: false, log });
    } else {
      self.postMessage({ id, ok: false, log: log + '\n' + String(err && err.stack || err) });
    }
  }
};
