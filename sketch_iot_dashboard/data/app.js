// Dashboard IoT Multissensor — cliente WebSocket + Chart.js (servido pelo LittleFS do ESP32).
// Mensagens do ESP32:
//   ao vivo   {"t":12345,"ldr":57,"pot":12,"ldrMv":1881,"potMv":396}   (a cada 200 ms)
//   histórico {"hist":[[t,ldr,pot],...]}                                 (ao conectar)
(() => {
  'use strict';

  const JANELA_S = 60;
  const $ = (id) => document.getElementById(id);

  const serieLdr = [];
  const seriePot = [];
  let ultimoT = 0;        // em segundos (millis da placa / 1000)
  let framesNoSegundo = 0;

  const chart = new Chart($('chart'), {
    type: 'line',
    data: {
      datasets: [
        { label: 'LDR (%)', data: serieLdr, borderColor: '#f2b134', backgroundColor: 'rgba(242,177,52,.12)', fill: true },
        { label: 'Potenciômetro (%)', data: seriePot, borderColor: '#4fb3ff', backgroundColor: 'rgba(79,179,255,.08)', fill: true },
      ],
    },
    options: {
      animation: false,
      maintainAspectRatio: false,
      parsing: false,
      normalized: true,
      elements: { point: { radius: 0 }, line: { borderWidth: 2, tension: 0.25 } },
      interaction: { mode: 'nearest', axis: 'x', intersect: false },
      scales: {
        x: {
          type: 'linear',
          ticks: {
            color: '#8b98a5',
            stepSize: 10,
            callback: (v) => `${Math.round(v - ultimoT)} s`,
          },
          grid: { color: '#253040' },
        },
        y: { min: 0, max: 100, ticks: { color: '#8b98a5', callback: (v) => `${v}%` }, grid: { color: '#253040' } },
      },
      plugins: {
        legend: { labels: { color: '#e6edf3' } },
        tooltip: {
          callbacks: { title: (itens) => `${(itens[0].parsed.x - ultimoT).toFixed(1)} s` },
        },
      },
    },
  });

  function podar() {
    const limite = ultimoT - JANELA_S;
    while (serieLdr.length && serieLdr[0].x < limite) serieLdr.shift();
    while (seriePot.length && seriePot[0].x < limite) seriePot.shift();
  }

  function redesenhar() {
    chart.options.scales.x.min = ultimoT - JANELA_S;
    chart.options.scales.x.max = ultimoT;
    chart.update('none');
    const minMax = (s) => s.reduce((a, p) => [Math.min(a[0], p.y), Math.max(a[1], p.y)], [Infinity, -Infinity]);
    if (serieLdr.length) {
      const [lmin, lmax] = minMax(serieLdr);
      const [pmin, pmax] = minMax(seriePot);
      $('ldrMin').textContent = lmin; $('ldrMax').textContent = lmax;
      $('potMin').textContent = pmin; $('potMax').textContent = pmax;
    }
  }

  function adicionar(tMs, ldr, pot) {
    const x = tMs / 1000;
    // placa reiniciou (millis voltou): começa o gráfico do zero
    if (x < ultimoT - 1) { serieLdr.length = 0; seriePot.length = 0; }
    ultimoT = x;
    serieLdr.push({ x, y: ldr });
    seriePot.push({ x, y: pot });
  }

  function mostrarAtual(m) {
    $('ldr').textContent = m.ldr;
    $('pot').textContent = m.pot;
    $('ldrMv').textContent = m.ldrMv;
    $('potMv').textContent = m.potMv;
    $('ldrBarra').style.width = `${m.ldr}%`;
    $('potBarra').style.width = `${m.pot}%`;
    const s = Math.floor(m.t / 1000);
    $('uptime').textContent = `${Math.floor(s / 3600)}h ${String(Math.floor(s / 60) % 60).padStart(2, '0')}m ${String(s % 60).padStart(2, '0')}s`;
  }

  function tratar(evento) {
    let m;
    try { m = JSON.parse(evento.data); } catch { return; }
    if (Array.isArray(m.hist)) {
      serieLdr.length = 0; seriePot.length = 0; ultimoT = 0;
      for (const [t, ldr, pot] of m.hist) adicionar(t, ldr, pot);
    } else if (typeof m.t === 'number') {
      adicionar(m.t, m.ldr, m.pot);
      mostrarAtual(m);
      framesNoSegundo++;
    } else {
      return;
    }
    podar();
    redesenhar();
  }

  function setStatus(ok) {
    const el = $('status');
    el.textContent = ok ? 'ao vivo' : 'reconectando…';
    el.className = `status ${ok ? 'on' : 'off'}`;
  }

  let espera = 1000;
  function conectar() {
    const proto = location.protocol === 'https:' ? 'wss' : 'ws';
    const ws = new WebSocket(`${proto}://${location.host}/ws`);
    ws.onopen = () => { setStatus(true); espera = 1000; };
    ws.onmessage = tratar;
    ws.onclose = () => {
      setStatus(false);
      setTimeout(conectar, espera);
      espera = Math.min(espera * 2, 10000);  // backoff até 10 s
    };
    ws.onerror = () => ws.close();
  }

  setInterval(() => { $('fps').textContent = framesNoSegundo; framesNoSegundo = 0; }, 1000);
  conectar();
})();
