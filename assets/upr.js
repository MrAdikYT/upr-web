(function () {
  // Stopky
  const start = document.getElementById('tstart');
  if (start) {
    let iv = null;
    start.onclick = () => {
      const t0 = Date.now();
      clearInterval(iv);
      iv = setInterval(() => {
        const s = (Number(start.dataset.min) || 120) * 60 - Math.floor((Date.now() - t0) / 1000);
        const el = document.getElementById('tclock');
        if (s <= 0) { el.textContent = 'Čas vypršel'; clearInterval(iv); return; }
        el.textContent = String(Math.floor(s / 60)).padStart(2, '0') + ':' + String(s % 60).padStart(2, '0');
      }, 250);
    };
  }

  // Kopirovani vstupu a kodu
  document.querySelectorAll('pre.io.in:not(.empty), pre.code').forEach(pre => {
    const b = document.createElement('button');
    b.type = 'button'; b.className = 'copy'; b.textContent = 'Kopírovat';
    b.onclick = () => {
      navigator.clipboard.writeText(pre.textContent).then(() => {
        b.textContent = 'Zkopírováno';
        setTimeout(() => { b.textContent = 'Kopírovat'; }, 1500);
      });
    };
    const w = document.createElement('div');
    w.className = 'cw';
    pre.parentNode.insertBefore(w, pre);
    w.appendChild(pre);
    w.appendChild(b);
  });

  // Porovnani vystupu po radcich: sedici radek zelene, rozdilny cervene, mezery a tabulatory viditelne
  const esc = s => s.replace(/&/g, '&amp;').replace(/</g, '&lt;');
  const vis = s => esc(s).replace(/ /g, '<span class="ws">·</span>').replace(/\t/g, '<span class="ws">→\t</span>');
  const split = s => { const nl = s.endsWith('\n'); const a = s.split('\n'); if (nl) a.pop(); return { a, nl }; };

  function sideHtml(me, other) {
    const n = Math.max(me.a.length, other.a.length);
    let h = '';
    for (let i = 0; i < n; i++) {
      const no = `<span class="no">${i + 1}</span>`;
      if (i >= me.a.length) { h += `<span class="ln miss">${no}<i>(řádek chybí)</i></span>`; continue; }
      const line = me.a[i], o = other.a[i];
      const last = i === me.a.length - 1;
      const nlBad = last && i === other.a.length - 1 && me.nl !== other.nl;
      const same = o !== undefined && line === o && !nlBad;
      let txt;
      if (same || o === undefined) txt = vis(line);
      else {
        let k = 0;
        while (k < line.length && k < o.length && line[k] === o[k]) k++;
        txt = vis(line.slice(0, k)) + (k < line.length ? `<span class="dch">${vis(line.slice(k))}</span>` : '');
        if (line.length < o.length) txt += '<span class="dch end"> </span>';
      }
      if (last && !me.nl) txt += '<span class="ws nonl">(bez \\n na konci)</span>';
      h += `<span class="ln ${same ? 'ok' : o === undefined ? 'bad extra' : 'bad'}">${no}${txt}</span>`;
    }
    return h || '<i>(empty)</i>';
  }

  const rad = n => n + (n === 1 ? ' řádek' : n < 5 ? ' řádky' : ' řádků');

  function summary(a, b) {
    const n = Math.max(a.a.length, b.a.length);
    let good = 0, first = -1;
    for (let i = 0; i < n; i++) {
      const lastNl = i === a.a.length - 1 && i === b.a.length - 1 && a.nl !== b.nl;
      if (a.a[i] !== undefined && a.a[i] === b.a[i] && !lastNl) good++;
      else if (first < 0) first = i;
    }
    let msg = `Sedí ${good} z ${a.a.length} ${a.a.length === 1 ? "řádku" : "řádků"}.`;
    if (first >= 0) msg += ` První rozdíl je na řádku ${first + 1}.`;
    if (b.a.length < a.a.length) msg += ` Na konci ti chybí ${rad(a.a.length - b.a.length)}.`;
    if (b.a.length > a.a.length) msg += ` Máš navíc ${rad(b.a.length - a.a.length)}.`;
    if (a.a.join('\n') === b.a.join('\n') && a.nl !== b.nl) msg = 'Liší se jen odřádkování na úplném konci: ' + (a.nl ? 'tvůj výstup nekončí <code>\\n</code>.' : 'máš <code>\\n</code> navíc.');
    return msg;
  }

  window.uprDiff = function (exp, got) {
    const a = split(exp), b = split(got);
    return `<p>${summary(a, b)} <span class="side">· je mezera, → je tabulátor</span></p>` +
      `<div class="two"><div><div class="lbl">očekávaný stdout</div><pre class="lines">${exp ? sideHtml(a, b) : '<i>(empty)</i>'}</pre></div>` +
      `<div><div class="lbl">tvůj stdout</div><pre class="lines">${got ? sideHtml(b, a) : '<i>(empty)</i>'}</pre></div></div>`;
  };

  document.querySelectorAll('.run').forEach(run => {
    const exp = run.querySelector('pre.io.out').textContent;
    const ta = run.querySelector('textarea');
    const res = run.querySelector('.cres');
    run.querySelector('.cmp .tbtn').onclick = () => {
      const got = ta.value.replace(/\r\n/g, '\n');
      if (got === exp) { res.innerHTML = '<span class="ok">Shoda, výstup sedí přesně.</span>'; return; }
      let note = '';
      if (exp.endsWith('\n') && got.replace(/\n$/, '') === exp.replace(/\n$/, '')) note = '<p class="side">Při vkládání se poslední odřádkování často ztratí, zkontroluj, že tvůj program končí <code>\\n</code>.</p>';
      res.innerHTML = '<span class="bad">Neshoda.</span>' + window.uprDiff(exp, got) + note;
    };
  });
})();
