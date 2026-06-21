#!/usr/bin/env python3
"""
Desktop demo for the IoT Smart Climate Controller.

This mirrors the ESP32 dashboard/API with a simulated temperature source so the
coursework can be demonstrated without an ESP32 board.
"""

from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse
import json
import math
import time


HOST = "127.0.0.1"
PORT = 8080

TARGET_DAY_C = 23.0
TARGET_NIGHT_C = 20.0
HYST_C = 0.5
OVERHEAT_C = 35.0
DAY_LENGTH_S = 12 * 60 * 60
NIGHT_LENGTH_S = 12 * 60 * 60
MIN_OFF_DAY_S = 20
MIN_OFF_NIGHT_S = 60


class ClimateState:
    def __init__(self):
        self.started = time.monotonic()
        self.last_switch = 0.0
        self.mode = "AUTO"
        self.actuator_on = False
        self.target_day_c = TARGET_DAY_C
        self.target_night_c = TARGET_NIGHT_C
        self.system_status = "BOOTING"

    def temperature_c(self):
        seconds = time.monotonic() - self.started
        return 22.0 + 2.0 * math.sin(seconds / 30.0)

    def is_night(self):
        elapsed = time.monotonic() - self.started
        cycle = DAY_LENGTH_S + NIGHT_LENGTH_S
        return elapsed % cycle >= DAY_LENGTH_S

    def active_target_c(self):
        return self.target_night_c if self.is_night() else self.target_day_c

    def set_actuator(self, enabled):
        if self.actuator_on == enabled:
            return
        self.actuator_on = enabled
        self.last_switch = time.monotonic()

    def update_control(self):
        temp = self.temperature_c()

        if temp >= OVERHEAT_C:
            self.system_status = "OVERHEAT_CUTOFF"
            self.set_actuator(False)
            return

        self.system_status = "OK"

        if self.mode == "MANUAL_ON":
            self.set_actuator(True)
            return

        if self.mode == "MANUAL_OFF":
            self.set_actuator(False)
            return

        target = self.active_target_c()
        min_off = MIN_OFF_NIGHT_S if self.is_night() else MIN_OFF_DAY_S
        min_off_passed = self.last_switch == 0.0 or time.monotonic() - self.last_switch >= min_off

        if self.actuator_on and temp >= target + HYST_C:
            self.set_actuator(False)
        elif not self.actuator_on and temp <= target - HYST_C and min_off_passed:
            self.set_actuator(True)

    def status(self):
        self.update_control()
        temp = self.temperature_c()
        return {
            "temperatureC": round(temp, 2),
            "sensorOk": True,
            "period": "NIGHT" if self.is_night() else "DAY",
            "mode": self.mode,
            "targetDayC": round(self.target_day_c, 1),
            "targetNightC": round(self.target_night_c, 1),
            "activeTargetC": round(self.active_target_c(), 1),
            "hysteresisC": HYST_C,
            "overheatC": OVERHEAT_C,
            "actuatorOn": self.actuator_on,
            "systemStatus": self.system_status,
            "uptimeSeconds": int(time.monotonic() - self.started),
        }


STATE = ClimateState()

INDEX_HTML = """<!doctype html>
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
    <p>Desktop simulation of the ESP32 climate-control dashboard.</p>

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
"""


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        parsed = urlparse(self.path)

        if parsed.path == "/":
            self.send_text(200, "text/html; charset=utf-8", INDEX_HTML)
            return

        if parsed.path == "/api/status":
            self.send_json(200, STATE.status())
            return

        if parsed.path == "/api/mode":
            value = parse_qs(parsed.query).get("value", [""])[0].lower()
            if value == "auto":
                STATE.mode = "AUTO"
            elif value == "on":
                STATE.mode = "MANUAL_ON"
            elif value == "off":
                STATE.mode = "MANUAL_OFF"
            else:
                self.send_json(400, {"ok": False, "error": "invalid mode"})
                return
            STATE.update_control()
            self.send_json(200, {"ok": True})
            return

        if parsed.path == "/api/set":
            params = parse_qs(parsed.query)
            changed = False

            for key, attr in (("day", "target_day_c"), ("night", "target_night_c")):
                if key not in params:
                    continue
                try:
                    value = float(params[key][0])
                except ValueError:
                    continue
                if 10.0 <= value <= 35.0:
                    setattr(STATE, attr, value)
                    changed = True

            if not changed:
                self.send_json(400, {"ok": False, "error": "no valid target supplied"})
                return

            STATE.update_control()
            self.send_json(200, {"ok": True})
            return

        self.send_json(404, {"ok": False, "error": "not found"})

    def log_message(self, fmt, *args):
        print("%s - %s" % (self.address_string(), fmt % args))

    def send_text(self, status, content_type, body):
        encoded = body.encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(encoded)))
        self.end_headers()
        self.wfile.write(encoded)

    def send_json(self, status, body):
        self.send_text(status, "application/json", json.dumps(body))


def main():
    server = ThreadingHTTPServer((HOST, PORT), Handler)
    print("Desktop demo running at http://%s:%s" % (HOST, PORT))
    print("Status API: http://%s:%s/api/status" % (HOST, PORT))
    print("Press Ctrl+C to stop.")
    server.serve_forever()


if __name__ == "__main__":
    main()
