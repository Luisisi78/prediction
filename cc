<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8"/>
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0"/>
<title>Soccer Predictor</title>
<link href="https://fonts.googleapis.com/css2?family=Archivo+Black&family=Archivo:wght@400;500;600&family=DM+Mono&display=swap" rel="stylesheet"/>
<style>
  :root {
    --bg: #080b0f;
    --card: #0f1318;
    --card2: #141920;
    --border: #1e2630;
    --text: #e2e8f0;
    --muted: #5a6a7e;
    --green: #22c55e;
    --yellow: #eab308;
    --red: #ef4444;
    --blue: #3b82f6;
    --accent: #f97316;
  }
  *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    background: var(--bg);
    color: var(--text);
    font-family: 'Archivo', sans-serif;
    min-height: 100dvh;
    padding-bottom: 80px;
  }

  /* ── HEADER ── */
  .top-bar {
    background: var(--card);
    border-bottom: 1px solid var(--border);
    padding: 16px 20px 12px;
    position: sticky; top: 0; z-index: 50;
    display: flex; align-items: center; gap: 12px;
  }
  .top-bar .logo {
    font-family: 'Archivo Black', sans-serif;
    font-size: 18px;
    letter-spacing: -0.03em;
  }
  .logo span { color: var(--accent); }
  .status-dot {
    width: 8px; height: 8px; border-radius: 50%;
    background: var(--muted); margin-left: auto;
    transition: background 0.3s;
  }
  .status-dot.connected { background: var(--green); box-shadow: 0 0 6px var(--green); }
  .status-dot.error     { background: var(--red); }

  /* ── URL SETUP ── */
  .setup-panel {
    margin: 16px;
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 16px;
  }
  .setup-label {
    font-family: 'DM Mono', monospace;
    font-size: 10px;
    letter-spacing: 0.12em;
    text-transform: uppercase;
    color: var(--muted);
    margin-bottom: 8px;
  }
  .url-row { display: flex; gap: 8px; }
  .url-input {
    flex: 1;
    background: var(--bg);
    border: 1px solid var(--border);
    border-radius: 8px;
    padding: 10px 12px;
    color: var(--text);
    font-family: 'DM Mono', monospace;
    font-size: 12px;
    outline: none;
  }
  .url-input:focus { border-color: var(--accent); }
  .btn-connect {
    background: var(--accent);
    color: #000;
    border: none;
    border-radius: 8px;
    padding: 10px 16px;
    font-family: 'Archivo Black', sans-serif;
    font-size: 12px;
    cursor: pointer;
    white-space: nowrap;
    transition: opacity 0.15s;
  }
  .btn-connect:active { opacity: 0.7; }

  /* ── TABS ── */
  .tabs {
    display: flex;
    gap: 0;
    margin: 0 16px 16px;
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 4px;
  }
  .tab-btn {
    flex: 1;
    padding: 9px 4px;
    border: none;
    background: transparent;
    color: var(--muted);
    font-family: 'Archivo', sans-serif;
    font-size: 13px;
    font-weight: 600;
    border-radius: 7px;
    cursor: pointer;
    transition: all 0.15s;
  }
  .tab-btn.active { background: var(--accent); color: #000; }

  /* ── SECTION ── */
  .section { display: none; padding: 0 16px; }
  .section.active { display: block; }

  /* ── LEAGUE SELECTOR ── */
  .league-grid {
    display: grid;
    grid-template-columns: repeat(2, 1fr);
    gap: 8px;
    margin-bottom: 14px;
  }
  .league-chip {
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 10px;
    padding: 12px 10px;
    cursor: pointer;
    transition: all 0.15s;
    text-align: center;
  }
  .league-chip:active { transform: scale(0.96); }
  .league-chip.selected {
    border-color: var(--accent);
    background: rgba(249,115,22,0.08);
  }
  .chip-name {
    font-size: 12px;
    font-weight: 600;
    display: block;
  }
  .chip-code {
    font-family: 'DM Mono', monospace;
    font-size: 10px;
    color: var(--muted);
    margin-top: 2px;
    display: block;
  }

  .btn-run {
    width: 100%;
    background: var(--green);
    color: #000;
    border: none;
    border-radius: 10px;
    padding: 14px;
    font-family: 'Archivo Black', sans-serif;
    font-size: 15px;
    cursor: pointer;
    transition: opacity 0.15s;
    margin-bottom: 16px;
  }
  .btn-run:disabled { opacity: 0.4; cursor: not-allowed; }
  .btn-run:active:not(:disabled) { opacity: 0.8; }

  /* ── MATCH CARDS ── */
  .match-card {
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 16px;
    margin-bottom: 10px;
    animation: fadeUp 0.3s ease both;
  }
  @keyframes fadeUp {
    from { opacity:0; transform: translateY(12px); }
    to   { opacity:1; transform: translateY(0); }
  }
  .match-teams {
    display: flex;
    align-items: center;
    justify-content: space-between;
    margin-bottom: 14px;
  }
  .team-name {
    font-family: 'Archivo Black', sans-serif;
    font-size: 20px;
    letter-spacing: -0.02em;
  }
  .vs-badge {
    font-family: 'DM Mono', monospace;
    font-size: 11px;
    color: var(--muted);
    background: var(--bg);
    border: 1px solid var(--border);
    border-radius: 5px;
    padding: 3px 7px;
  }
  .prob-row {
    display: grid;
    grid-template-columns: 1fr 1fr 1fr;
    gap: 6px;
    margin-bottom: 10px;
  }
  .prob-box {
    background: var(--bg);
    border-radius: 8px;
    padding: 10px 6px;
    text-align: center;
    border: 1px solid var(--border);
    position: relative;
    overflow: hidden;
  }
  .prob-box::after {
    content: '';
    position: absolute;
    bottom: 0; left: 0;
    height: 3px;
    width: var(--pct);
    border-radius: 0 0 8px 8px;
    transition: width 0.6s ease;
  }
  .prob-box.win::after  { background: var(--green); }
  .prob-box.draw::after { background: var(--yellow); }
  .prob-box.lose::after { background: var(--red); }
  .prob-label {
    font-family: 'DM Mono', monospace;
    font-size: 9px;
    text-transform: uppercase;
    color: var(--muted);
    letter-spacing: 0.1em;
    margin-bottom: 4px;
  }
  .prob-value {
    font-family: 'Archivo Black', sans-serif;
    font-size: 22px;
    letter-spacing: -0.03em;
    line-height: 1;
  }
  .prob-box.win  .prob-value { color: var(--green); }
  .prob-box.draw .prob-value { color: var(--yellow); }
  .prob-box.lose .prob-value { color: var(--red); }

  .meta-row {
    display: flex;
    gap: 6px;
    flex-wrap: wrap;
    align-items: center;
  }
  .meta-tag {
    font-family: 'DM Mono', monospace;
    font-size: 10px;
    background: var(--card2);
    border: 1px solid var(--border);
    border-radius: 4px;
    padding: 2px 7px;
    color: var(--muted);
  }
  .momentum-bar {
    flex: 1;
    height: 4px;
    background: var(--border);
    border-radius: 99px;
    overflow: hidden;
    min-width: 60px;
  }
  .momentum-fill {
    height: 100%;
    border-radius: 99px;
    transition: width 0.5s ease;
  }

  /* ── SEARCH SECTION ── */
  .search-form {
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 16px;
    margin-bottom: 16px;
  }
  .field-label {
    font-family: 'DM Mono', monospace;
    font-size: 10px;
    letter-spacing: 0.1em;
    text-transform: uppercase;
    color: var(--muted);
    margin-bottom: 6px;
  }
  .field-input {
    width: 100%;
    background: var(--bg);
    border: 1px solid var(--border);
    border-radius: 8px;
    padding: 12px;
    color: var(--text);
    font-family: 'Archivo', sans-serif;
    font-size: 15px;
    outline: none;
    margin-bottom: 12px;
    text-transform: uppercase;
  }
  .field-input::placeholder { text-transform: none; color: var(--muted); }
  .field-input:focus { border-color: var(--accent); }
  select.field-input { cursor: pointer; }

  /* ── SPINNER ── */
  .spinner-wrap {
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 40px 0;
    gap: 14px;
  }
  .spinner {
    width: 36px; height: 36px;
    border: 3px solid var(--border);
    border-top-color: var(--accent);
    border-radius: 50%;
    animation: spin 0.7s linear infinite;
  }
  @keyframes spin { to { transform: rotate(360deg); } }
  .spinner-text {
    font-family: 'DM Mono', monospace;
    font-size: 12px;
    color: var(--muted);
  }

  /* ── EMPTY / ERROR ── */
  .empty-state {
    text-align: center;
    padding: 40px 20px;
    color: var(--muted);
    font-size: 14px;
    line-height: 1.6;
  }
  .empty-state .emoji { font-size: 36px; margin-bottom: 12px; display: block; }

  /* ── BOTTOM NAV ── */
  .bottom-nav {
    position: fixed;
    bottom: 0; left: 0; right: 0;
    background: var(--card);
    border-top: 1px solid var(--border);
    display: flex;
    padding: 8px 0 calc(8px + env(safe-area-inset-bottom));
  }
  .nav-item {
    flex: 1;
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 3px;
    padding: 6px;
    cursor: pointer;
    color: var(--muted);
    font-size: 10px;
    font-family: 'DM Mono', monospace;
    transition: color 0.15s;
  }
  .nav-item.active { color: var(--accent); }
  .nav-icon { font-size: 20px; }
</style>
</head>
<body>

<div class="top-bar">
  <div class="logo">⚽ Soccer<span>Pred</span></div>
  <div class="status-dot" id="statusDot"></div>
</div>

<!-- URL SETUP -->
<div class="setup-panel">
  <div class="setup-label">URL del servidor Colab (ngrok)</div>
  <div class="url-row">
    <input class="url-input" id="serverUrl" type="url"
           placeholder="https://xxxx.ngrok-free.app"
           value=""/>
    <button class="btn-connect" onclick="connect()">Conectar</button>
  </div>
  <div id="connectMsg" style="font-size:12px;color:var(--muted);margin-top:8px;font-family:'DM Mono',monospace;"></div>
</div>

<!-- TABS -->
<div class="tabs">
  <button class="tab-btn active" onclick="switchTab('leagues')">Ligas</button>
  <button class="tab-btn" onclick="switchTab('search')">Buscar</button>
</div>

<!-- LIGAS -->
<div class="section active" id="sec-leagues">
  <div class="league-grid" id="leagueGrid">
    <div class="empty-state"><span class="emoji">🔌</span>Conecta el servidor primero</div>
  </div>
  <button class="btn-run" id="btnRun" disabled onclick="runLeague()">▶ Predecir partidos</button>
  <div id="leagueResults"></div>
</div>

<!-- BUSCAR PARTIDO -->
<div class="section" id="sec-search">
  <div class="search-form">
    <div class="field-label">Equipo Local (abrev. ESPN)</div>
    <input class="field-input" id="homeTeam" placeholder="ej. BAR" maxlength="8"/>

    <div class="field-label">Equipo Visitante</div>
    <input class="field-input" id="awayTeam" placeholder="ej. RMA" maxlength="8"/>

    <div class="field-label">Liga</div>
    <select class="field-input" id="matchLeague">
      <option value="esp.1">La Liga</option>
      <option value="ita.1">Serie A</option>
      <option value="ger.1">Bundesliga</option>
      <option value="eng.1">Premier League</option>
      <option value="uefa.champions">Champions League</option>
      <option value="mex.1">Liga MX</option>
      <option value="usa.1">MLS</option>
      <option value="por.1">Portugal</option>
      <option value="eng.3">League One</option>
    </select>

    <button class="btn-run" onclick="runMatch()" style="margin-bottom:0">🔍 Predecir partido</button>
  </div>
  <div id="matchResult"></div>
</div>

<!-- BOTTOM NAV -->
<div class="bottom-nav">
  <div class="nav-item active" id="nav-leagues" onclick="switchTab('leagues')">
    <span class="nav-icon">🏆</span>Ligas
  </div>
  <div class="nav-item" id="nav-search" onclick="switchTab('search')">
    <span class="nav-icon">🔎</span>Buscar
  </div>
</div>

<script>
  let BASE_URL = localStorage.getItem("soccerUrl") || "";
  let selectedLeague = null;

  // ── restaurar URL guardada
  if (BASE_URL) {
    document.getElementById("serverUrl").value = BASE_URL;
    checkConnection(false);
  }

  function switchTab(tab) {
    document.querySelectorAll(".section").forEach(s => s.classList.remove("active"));
    document.querySelectorAll(".tab-btn").forEach(b => b.classList.remove("active"));
    document.querySelectorAll(".nav-item").forEach(n => n.classList.remove("active"));
    document.getElementById("sec-" + tab).classList.add("active");
    document.querySelector(`.tab-btn[onclick*="${tab}"]`).classList.add("active");
    document.getElementById("nav-" + tab).classList.add("active");
  }

  async function connect() {
    BASE_URL = document.getElementById("serverUrl").value.trim().replace(/\/$/, "");
    localStorage.setItem("soccerUrl", BASE_URL);
    await checkConnection(true);
  }

  async function checkConnection(showMsg) {
    const dot = document.getElementById("statusDot");
    const msg = document.getElementById("connectMsg");
    dot.className = "status-dot";
    try {
      const r = await fetch(BASE_URL + "/", { signal: AbortSignal.timeout(6000) });
      if (!r.ok) throw new Error("HTTP " + r.status);
      const data = await r.json();
      dot.className = "status-dot connected";
      if (showMsg) msg.textContent = "✅ Conectado — " + data.time;
      await loadLeagues();
    } catch(e) {
      dot.className = "status-dot error";
      if (showMsg) msg.textContent = "❌ No se pudo conectar. Revisa la URL y que Colab esté corriendo.";
    }
  }

  async function loadLeagues() {
    const grid = document.getElementById("leagueGrid");
    try {
      const r = await fetch(BASE_URL + "/leagues");
      const leagues = await r.json();
      grid.innerHTML = "";
      leagues.forEach(lg => {
        const chip = document.createElement("div");
        chip.className = "league-chip";
        chip.innerHTML = `<span class="chip-name">${lg.name.replace("_"," ")}</span><span class="chip-code">${lg.code}</span>`;
        chip.onclick = () => {
          document.querySelectorAll(".league-chip").forEach(c => c.classList.remove("selected"));
          chip.classList.add("selected");
          selectedLeague = lg;
          document.getElementById("btnRun").disabled = false;
        };
        grid.appendChild(chip);
      });
    } catch(e) {
      grid.innerHTML = `<div class="empty-state"><span class="emoji">⚠️</span>Error cargando ligas</div>`;
    }
  }

  async function runLeague() {
    if (!selectedLeague) return;
    const btn = document.getElementById("btnRun");
    const results = document.getElementById("leagueResults");
    btn.disabled = true;
    btn.textContent = "Analizando...";
    results.innerHTML = `<div class="spinner-wrap"><div class="spinner"></div><div class="spinner-text">Recolectando datos y calculando predicciones…</div></div>`;
    try {
      const r    = await fetch(`${BASE_URL}/predict/league/${selectedLeague.code}`);
      const data = await r.json();
      if (data.error) throw new Error(data.error);
      results.innerHTML = "";
      if (!data.matches || data.matches.length === 0) {
        results.innerHTML = `<div class="empty-state"><span class="emoji">📭</span>No hay partidos próximos para esta liga.</div>`;
      } else {
        data.matches.forEach((m, i) => {
          results.innerHTML += buildMatchCard(m, i * 60);
        });
      }
    } catch(e) {
      results.innerHTML = `<div class="empty-state"><span class="emoji">💥</span>${e.message}</div>`;
    }
    btn.disabled = false;
    btn.textContent = "▶ Predecir partidos";
  }

  async function runMatch() {
    const home   = document.getElementById("homeTeam").value.trim().toUpperCase();
    const away   = document.getElementById("awayTeam").value.trim().toUpperCase();
    const league = document.getElementById("matchLeague").value;
    const result = document.getElementById("matchResult");
    if (!home || !away) { alert("Ingresa ambos equipos."); return; }
    if (!BASE_URL) { alert("Conecta el servidor primero."); return; }
    result.innerHTML = `<div class="spinner-wrap"><div class="spinner"></div><div class="spinner-text">Calculando predicción…</div></div>`;
    try {
      const r    = await fetch(`${BASE_URL}/predict/match?home=${home}&away=${away}&league=${league}`);
      const data = await r.json();
      if (data.error) throw new Error(data.error);
      result.innerHTML = buildMatchCard(data, 0);
    } catch(e) {
      result.innerHTML = `<div class="empty-state"><span class="emoji">💥</span>${e.message}</div>`;
    }
  }

  function buildMatchCard(m, delay) {
    const winner = m.home_win > m.away_win ? "home" : (m.away_win > m.home_win ? "away" : "draw");
    const momH = ((m.momentum_home + 1) / 2 * 100).toFixed(0);
    const momA = ((m.momentum_away + 1) / 2 * 100).toFixed(0);
    const momHColor = m.momentum_home > 0 ? "var(--green)" : m.momentum_home < 0 ? "var(--red)" : "var(--yellow)";
    const momAColor = m.momentum_away > 0 ? "var(--green)" : m.momentum_away < 0 ? "var(--red)" : "var(--yellow)";
    return `
    <div class="match-card" style="animation-delay:${delay}ms">
      <div class="match-teams">
        <div class="team-name" style="color:${winner==='home'?'var(--green)':'var(--text)'}">${m.home}</div>
        <div class="vs-badge">VS</div>
        <div class="team-name" style="color:${winner==='away'?'var(--green)':'var(--text)'}">${m.away}</div>
      </div>
      <div class="prob-row">
        <div class="prob-box win" style="--pct:${m.home_win}%">
          <div class="prob-label">${m.home}</div>
          <div class="prob-value">${m.home_win}%</div>
        </div>
        <div class="prob-box draw" style="--pct:${m.draw}%">
          <div class="prob-label">Empate</div>
          <div class="prob-value">${m.draw}%</div>
        </div>
        <div class="prob-box lose" style="--pct:${m.away_win}%">
          <div class="prob-label">${m.away}</div>
          <div class="prob-value">${m.away_win}%</div>
        </div>
      </div>
      <div class="meta-row">
        <span class="meta-tag">${m.model}</span>
        <span class="meta-tag">⚡ ${m.atk_home} vs ${m.atk_away}</span>
        <div class="momentum-bar"><div class="momentum-fill" style="width:${momH}%;background:${momHColor}"></div></div>
        <div class="momentum-bar"><div class="momentum-fill" style="width:${momA}%;background:${momAColor}"></div></div>
      </div>
    </div>`;
  }
</script>
</body>
</html>
