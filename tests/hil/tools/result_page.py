"""One self contained page with the result of a run."""
from html import escape

LABEL = {"pass": "OK", "partial": "partly", "fail": "FAIL", "none": "–", "skip": "not covered", "info": "note"}
KIND = {"i2c_speed": "I2C speed", "spi_speed": "SPI speed", "spi_mode": "SPI mode", "uart_baud": "UART baud rate",
        "uart_parity": "UART parity", "uart_stop": "UART stop bits", "uart_data": "UART data bits",
        "uart_blocking": "UART blocking", "pwm_freq": "PWM frequency", "adc_resolution": "ADC resolution",
        "one_wire": "One Wire", "gpio_out": "GPIO output", "gpio_in": "GPIO input"}
PINS = ["AN", "RST", "CS", "SCK", "MISO", "MOSI", "PWM", "INT", "RX", "TX", "SCL", "SDA"]
CSS = """:root{--bg:#f6f7f5;--fg:#1c211d;--mut:#5d665f;--line:#d5dad4;--card:#fff;--ok:#1d7a46;--okb:#dff1e5;--part:#8a5a00;--partb:#fbeccb;--bad:#b3261e;--badb:#fbdedb}
@media(prefers-color-scheme:dark){:root{--bg:#141815;--fg:#e8ece7;--mut:#9aa59c;--line:#323a34;--card:#1c211d;--ok:#7fd6a0;--okb:#1c3b28;--part:#f1c566;--partb:#41330f;--bad:#ff9d95;--badb:#4a1f1b}}
body{margin:0;background:var(--bg);color:var(--fg);font:15px/1.5 system-ui,sans-serif}main{max-width:1000px;margin:auto;padding:28px 16px}
h1{font-size:24px;margin:0 0 4px}h2{font-size:17px;margin:32px 0 8px}p{color:var(--mut);margin:4px 0 12px;max-width:75ch}
.v{display:inline-block;font-weight:700;padding:6px 12px;border-radius:6px;margin:12px 0}.w{overflow-x:auto}
table{border-collapse:collapse;width:100%;background:var(--card);font-variant-numeric:tabular-nums}
th,td{border:1px solid var(--line);padding:5px 9px;text-align:left}th{font-weight:600;color:var(--mut)}
.pass{background:var(--okb);color:var(--ok)}.partial,.skip{background:var(--partb);color:var(--part)}.fail{background:var(--badb);color:var(--bad);font-weight:700}.none,.info{color:var(--mut)}"""


def table(head, rows):
    return "<div class=w><table><tr>" + "".join(f"<th>{h}</th>" for h in head) + "</tr>" + \
        "".join("<tr>" + "".join(c if c.startswith("<td") else f"<td>{c}</td>" for c in r) + "</tr>" for r in rows) + "</table></div>"


def param(r):
    if r["test"].startswith("gpio"):
        return PINS[r["param"]] if r["param"] < 12 else str(r["param"])
    if r["test"].startswith("spi_loop"):
        return f"{r['param'] // 10} Hz, mode {r['param'] % 10}"
    return str(r["param"])


def page(run):
    n = run["sockets"]
    colour = {"FAILED": "fail", "PASSED": "pass"}.get(run["verdict"], "partial")
    count = {s: sum(r["status"] == s for r in run["results"]) for s in ("pass", "fail", "skip")}
    cover = [[KIND.get(r["kind"], r["kind"]), escape(r["value"]), str(r["clicks"]),
              *[f"<td class={s}>{LABEL[s]}</td>" for s in r["sockets"]]] for r in run["coverage"]]
    bad = [[f"mikroBUS {r['socket']}" if r["socket"] else "MCU", r["test"], param(r), str(r["expected"]), str(r["measured"]), escape(r.get("why", ""))]
           for r in run["results"] if r["status"] == "fail"]
    groups = {}
    for r in run["results"]:
        if r["status"] == "skip":
            groups.setdefault((r["test"], r["why"]), {}).setdefault(r["socket"], []).append(param(r))
    skipped = [[t, "; ".join(f"{s}" + (f" ({', '.join(dict.fromkeys(p))})" if t.startswith(("gpio", "pwm")) else "") for s, p in x.items()), escape(w)]
               for (t, w), x in groups.items()]
    return f"""<!DOCTYPE html><html lang=en><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>{escape(run['mcu'])} mikroBUS test</title><style>{CSS}</style><main>
<h1>{escape(run['mcu'])} mikroBUS test</h1><p>{escape(run['board'])} · {escape(run['date'])} · mikroSDK {escape(run['sdk'])} · core clock {run['clock_khz'] / 1000:g} MHz, Delay error {run['clock_error']:+.2f}%</p>
<div class="v {colour}">{run['verdict']}</div><p>{count['pass']} checks passed, {count['fail']} failed, {count['skip']} could not be done with the current wiring.</p>
<h2>What click boards need</h2><p>Each row is a setting used by mikroSDK click drivers, with the number of clicks that use it. "Partly" means the peripheral works but the input pin or a real device was not proven, for example without a jumper wire.</p>
{table(['Peripheral', 'Setting', 'Clicks', *[f'mikroBUS {i}' for i in range(1, n + 1)]], cover)}
<h2>Failures</h2>{table(['Socket', 'Test', 'Setting', 'Expected', 'Measured', 'Note'], bad) if bad else '<p>None.</p>'}
<h2>Not covered</h2>{table(['Test', 'Sockets', 'Reason'], skipped) if skipped else '<p>Everything was covered.</p>'}
</main></html>"""
