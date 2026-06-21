#pragma once

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>IoT Smart Climate Controller</title>
  <style>
    body { font-family: Arial, sans-serif; margin: 24px; background: #f4f4f4; color: #111; }
    .box { max-width: 760px; margin: auto; background: white; padding: 22px; border-radius: 12px; box-shadow: 0 2px 10px rgba(0,0,0,0.08); }
    h1 { margin-top: 0; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(160px, 1fr)); gap: 12px; }
    .card { background: #fafafa; border: 1px solid #ddd; border-radius: 10px; padding: 14px; }
    .label { font-size: 13px; color: #555; }
    .value { font-size: 24px; font-weight: bold; margin-top: 4px; }
    button { padding: 10px 14px; margin: 4px; border: 0; border-radius: 8px; cursor: pointer; background: #111; color: #fff; }
    input { padding: 9px; width: 90px; }
    .warn { color: #b00020; font-weight: bold; }
    .ok { color: #007a2f; font-weight: bold; }
    code { background: #eee; padding: 2px 5px; border-radius: 4px; }
  </style>
</head>
<body>
  <div class="box">
    <h1>IoT Smart Climate Controller</h1>
    <p>Remote status dashboard for the ESP32 climate-control prototype.</p>

    <div class="grid">
      <div class="card"><div class="label">Temperature</div><div class="value" id="temp">--</div></div>
      <div class="card"><div class="label">Period</div><div class="value" id="period">--</div></div>
      <div class="card"><div class="label">Active Target</div><div class="value" id="target">--</div></div>
      <div class="card"><div class="label">Actuator</div><div class="value" id="actuator">--</div></div>
      <div class="card"><div class="label">Mode</div><div class="value" id="mode">--</div></div>
      <div class="card"><div class="label">System</div><div class="value" id="status">--</div></div>
    </div>

    <h2>Control</h2>
    <button onclick="setMode('auto')">AUTO</button>
    <button onclick="setMode('on')">MANUAL ON</button>
    <button onclick="setMode('off')">MANUAL OFF</button>

    <h2>Targets</h2>
    <p>
      Day target: <input id="day" type="number" step="0.5" min="10" max="35"> °C
      Night target: <input id="night" type="number" step="0.5" min="10" max="35"> °C
      <button onclick="saveTargets()">Save</button>
    </p>

    <h2>API</h2>
    <p>Status endpoint: <code>/api/status</code></p>
  </div>

<script>
async function refresh() {
  try {
    const r = await fetch('/api/status');
    const s = await r.json();

    document.getElementById('temp').textContent = s.temperatureC === null ? 'ERROR' : s.temperatureC.toFixed(2) + ' °C';
    document.getElementById('period').textContent = s.period;
    document.getElementById('target').textContent = s.activeTargetC.toFixed(1) + ' °C';
    document.getElementById('actuator').textContent = s.actuatorOn ? 'ON' : 'OFF';
    document.getElementById('mode').textContent = s.mode;
    document.getElementById('status').textContent = s.systemStatus;
    document.getElementById('status').className = s.systemStatus === 'OK' ? 'value ok' : 'value warn';

    syncTargetInputs(s);
  } catch (e) {
    document.getElementById('status').textContent = 'DISCONNECTED';
    document.getElementById('status').className = 'value warn';
  }
}

function syncTargetInputs(s, force = false) {
  const day = document.getElementById('day');
  const night = document.getElementById('night');

  if (force || document.activeElement !== day) {
    day.value = s.targetDayC.toFixed(1);
  }

  if (force || document.activeElement !== night) {
    night.value = s.targetNightC.toFixed(1);
  }
}

async function setMode(value) {
  await fetch('/api/mode?value=' + encodeURIComponent(value));
  refresh();
}

async function saveTargets() {
  const day = document.getElementById('day').value;
  const night = document.getElementById('night').value;
  await fetch('/api/set?day=' + encodeURIComponent(day) + '&night=' + encodeURIComponent(night));
  document.getElementById('day').blur();
  document.getElementById('night').blur();
  refresh();
}

refresh();
setInterval(refresh, 2000);
</script>
</body>
</html>
)rawliteral";
