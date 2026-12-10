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

  // Porovnani vystupu: presne, s viditelnymi mezerami a tabulatory
  const vis = s => s.replace(/&/g, '&amp;').replace(/</g, '&lt;')
    .replace(/ /g, '<span class="ws">·</span>').replace(/\t/g, '<span class="ws">→\t</span>');
  document.querySelectorAll('.run').forEach(run => {
    const exp = run.querySelector('pre.io.out').textContent;
    const ta = run.querySelector('textarea');
    const res = run.querySelector('.cres');
    run.querySelector('.cmp .tbtn').onclick = () => {
      const got = ta.value.replace(/\r\n/g, '\n');
      if (got === exp) { res.innerHTML = '<span class="ok">Shoda, výstup sedí přesně.</span>'; return; }
      const a = exp.split('\n'), b = got.split('\n');
      let i = 0;
      while (i < a.length && i < b.length && a[i] === b[i]) i++;
      let msg;
      if (i >= a.length || i >= b.length) {
        if (exp.replace(/\n$/, '') === got.replace(/\n$/, '')) msg = 'Liší se jen odřádkování na úplném konci. Při vkládání se často ztratí, zkontroluj, že tvůj program končí <code>\\n</code>.';
        else msg = i >= b.length ? `Tvůj výstup je kratší, chybí řádek ${i + 1}.` : `Tvůj výstup má navíc řádek ${i + 1}.`;
      } else {
        msg = `První rozdíl je na řádku ${i + 1}.`;
      }
      const row = (k, arr) => k < arr.length ? vis(arr[k]) : '<i>(řádek chybí)</i>';
      res.innerHTML = `<span class="bad">Neshoda.</span> ${msg}` +
        (i < Math.max(a.length, b.length) ? `<pre>očekáváno: ${row(i, a)}\ntvůj:       ${row(i, b)}</pre><span class="side">· je mezera, → je tabulátor</span>` : '');
    };
  });
})();
