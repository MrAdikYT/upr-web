// Spusteni prelozeneho programu s argumenty a standardnim vstupem.
import { WASI, File, OpenFile, ConsoleStdout } from './wasi/index.js';

self.onmessage = async (e) => {
  const { module, args, stdin } = e.data;
  const out = [];
  const err = [];
  const fds = [
    new OpenFile(new File(new TextEncoder().encode(stdin))),
    new ConsoleStdout(b => out.push(b.slice())),
    new ConsoleStdout(b => err.push(b.slice())),
  ];
  const wasi = new WASI(['main', ...args], [], fds);
  const join = parts => {
    let n = 0; for (const p of parts) n += p.length;
    const all = new Uint8Array(n); let o = 0;
    for (const p of parts) { all.set(p, o); o += p.length; }
    return new TextDecoder().decode(all);
  };
  let code, crash = null;
  try {
    const inst = await WebAssembly.instantiate(module, { wasi_snapshot_preview1: wasi.wasiImport });
    code = wasi.start(inst);
  } catch (x) {
    crash = String(x && x.message || x);
    code = null;
  }
  self.postMessage({ stdout: join(out), stderr: join(err), code: crash ? null : (code ?? 0), crash });
};
