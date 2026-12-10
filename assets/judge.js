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

  if (document.querySelector('.judge')) {
    const stop = e => {
      if (e.dataTransfer && [...e.dataTransfer.types].includes('Files')) {
        e.preventDefault();
        e.dataTransfer.dropEffect = 'none';
      }
    };
    window.addEventListener('dragover', stop);
    window.addEventListener('drop', stop);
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
    let picked = [];
    const showFiles = () => {
      chosen.textContent = picked.length ? 'Vybráno: ' + picked.map(f => f.name).join(', ') : '';
    };
    const addFiles = list => {
      for (const f of list) {
        if (!/\.[ch]$/i.test(f.name)) continue;
        picked = picked.filter(g => g.name !== f.name).concat(f);
      }
      showFiles();
    };
    input.addEventListener('change', () => { picked = []; addFiles([...input.files]); });
    const over = e => {
      e.preventDefault();
      e.stopPropagation();
      if (e.dataTransfer) e.dataTransfer.dropEffect = 'copy';
      box.classList.add('drag');
    };
    box.addEventListener('dragenter', over);
    box.addEventListener('dragover', over);
    box.addEventListener('dragleave', e => { if (!box.contains(e.relatedTarget)) box.classList.remove('drag'); });
    box.addEventListener('drop', e => {
      e.preventDefault();
      e.stopPropagation();
      box.classList.remove('drag');
      const dt = e.dataTransfer;
      let list = dt && dt.files ? [...dt.files] : [];
      if (!list.length && dt && dt.items) {
        list = [...dt.items].filter(it => it.kind === 'file').map(it => it.getAsFile()).filter(Boolean);
      }
      if (list.length) {
        picked = [];
        addFiles(list);
        if (!picked.length) chosen.textContent = 'Přetáhni soubory .c nebo .h.';
      } else {
        chosen.textContent = 'Soubory se nepodařilo načíst, vyber je tlačítkem.';
      }
    });

    btn.onclick = async () => {
      let files = {};
      if (picked.length) {
        for (const [name, text] of await readFiles(picked)) files[name.replace(/[^\w.\-]/g, '_')] = text;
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
