// Odevzdani reseni primo na webu: preklad clangem ve WebAssembly a spusteni proti testum.
(function () {
  const base = new URL('.', document.currentScript.src);
  const TIMEOUT = 5000;
  let compiler = null, compileSeq = 0;
  const pending = new Map();

  function getCompiler() {
    if (!compiler) {
      compiler = new Worker(new URL('compile-worker.js', base), { type: 'module' });
      compiler.onmessage = e => {
        const p = pending.get(e.data.id);
        if (!p) return;
        if ('progress' in e.data) { p.progress(e.data.progress); return; }
        pending.delete(e.data.id);
        p.resolve(e.data);
      };
      compiler.onerror = e => {
        for (const p of pending.values()) p.resolve({ ok: false, log: 'Překladač se nepodařilo spustit: ' + (e.message || 'neznámá chyba') });
        pending.clear();
        compiler = null;
      };
    }
    return compiler;
  }

  function compile(files, progress) {
    return new Promise(resolve => {
      const id = ++compileSeq;
      pending.set(id, { resolve, progress });
      getCompiler().postMessage({ id, files });
    });
  }

  function runOne(module, test) {
    return new Promise(resolve => {
      const w = new Worker(new URL('run-worker.js', base), { type: 'module' });
      const timer = setTimeout(() => { w.terminate(); resolve({ timeout: true, stdout: '', code: null }); }, TIMEOUT);
      w.onmessage = e => { clearTimeout(timer); w.terminate(); resolve(e.data); };
      w.onerror = e => { clearTimeout(timer); w.terminate(); resolve({ crash: e.message || 'chyba', stdout: '', code: null }); };
      w.postMessage({ module, args: test.args, stdin: test.stdin });
    });
  }

  const esc = s => s.replace(/&/g, '&amp;').replace(/</g, '&lt;');
  const vis = s => esc(s).replace(/ /g, '<span class="ws">·</span>').replace(/\t/g, '<span class="ws">→\t</span>');

  function diffHtml(exp, got) {
    const a = exp.split('\n'), b = got.split('\n');
    let i = 0;
    while (i < a.length && i < b.length && a[i] === b[i]) i++;
    const row = (k, arr) => k < arr.length ? vis(arr[k]) : '<i>(řádek chybí)</i>';
    return `<p>První rozdíl na řádku ${i + 1}:</p><pre>očekáváno: ${row(i, a)}\ntvůj:       ${row(i, b)}</pre>` +
      `<div class="two"><div><div class="lbl">očekávaný stdout</div><pre>${vis(exp) || '<i>(empty)</i>'}</pre></div>` +
      `<div><div class="lbl">tvůj stdout</div><pre>${vis(got) || '<i>(empty)</i>'}</pre></div></div>`;
  }

  function readFiles(list) {
    return Promise.all([...list].map(f => f.text().then(t => [f.name, t])));
  }

  document.querySelectorAll('.judge').forEach(box => {
    const tests = JSON.parse(box.querySelector('script[type="application/json"]').textContent);
    const input = box.querySelector('input[type=file]');
    const area = box.querySelector('textarea');
    const btn = box.querySelector('.jrun');
    const status = box.querySelector('.jstatus');
    const res = box.querySelector('.jres');

    const chosen = document.createElement('div');
    chosen.className = 'side jfiles';
    input.parentNode.after(chosen);
    const showFiles = () => {
      chosen.textContent = input.files.length ? 'Vybráno: ' + [...input.files].map(f => f.name).join(', ') : '';
    };
    input.addEventListener('change', showFiles);
    box.addEventListener('dragover', e => { e.preventDefault(); box.classList.add('drag'); });
    box.addEventListener('dragleave', () => box.classList.remove('drag'));
    box.addEventListener('drop', e => {
      e.preventDefault();
      box.classList.remove('drag');
      if (e.dataTransfer.files.length) { input.files = e.dataTransfer.files; showFiles(); }
    });

    btn.onclick = async () => {
      let files = {};
      if (input.files.length) {
        for (const [name, text] of await readFiles(input.files)) files[name.replace(/[^\w.\-]/g, '_')] = text;
      } else if (area.value.trim()) {
        files['main.c'] = area.value;
      }
      if (!Object.keys(files).some(n => n.endsWith('.c'))) {
        status.innerHTML = '<span class="bad">Vyber soubor <code>.c</code> nebo vlož kód.</span>';
        return;
      }
      btn.disabled = true;
      res.innerHTML = '';
      status.textContent = 'Překládám…';
      const c = await compile(files, p => {
        status.textContent = `Stahuji překladač (jen poprvé, asi 25 MB): ${Math.round(p * 100)} %`;
      });
      if (!c.ok) {
        status.innerHTML = '<span class="bad">Překlad selhal.</span>';
        res.innerHTML = `<pre class="jlog">${esc(c.log || '')}</pre>`;
        btn.disabled = false;
        return;
      }
      const module = await WebAssembly.compile(c.wasm);
      let warn = c.log.trim() ? `<details class="jwarn"><summary>Varování překladače</summary><pre class="jlog">${esc(c.log)}</pre></details>` : '';
      const rows = [];
      let passed = 0;
      for (let i = 0; i < tests.length; i++) {
        status.textContent = `Spouštím test ${i + 1} z ${tests.length}…`;
        const t = tests[i];
        const r = await runOne(module, t);
        const name = 'test_' + String(i).padStart(2, '0');
        let ok = false, why = '';
        if (r.timeout) why = `Program běžel déle než ${TIMEOUT / 1000} s (nekonečný cyklus nebo čeká na vstup).`;
        else if (r.crash) why = `Program spadl: ${esc(r.crash)}`;
        else if (r.stdout !== t.stdout) why = diffHtml(t.stdout, r.stdout);
        else if (r.code !== t.code) why = `Výstup sedí, ale návratový kód je ${r.code}, očekávaný ${t.code}.`;
        else ok = true;
        if (ok) passed++;
        const cmd = '$ ./main' + (t.args.length ? ' ' + t.args.join(' ') : '');
        rows.push(ok
          ? `<div class="jt ok"><b>✓ ${name}</b> <code>${esc(cmd)}</code></div>`
          : `<details class="jt bad"><summary><b>✗ ${name}</b> <code>${esc(cmd)}</code></summary><div class="jd">${why}` +
            (r.stderr ? `<div class="lbl">stderr</div><pre>${esc(r.stderr)}</pre>` : '') + `</div></details>`);
      }
      const all = passed === tests.length;
      status.innerHTML = `<span class="${all ? 'ok' : 'bad'}">Prošlo ${passed} z ${tests.length} testů.</span>`;
      res.innerHTML = warn + rows.join('');
      btn.disabled = false;
    };
  });
})();
