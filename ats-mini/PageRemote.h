#ifndef PAGE_REMOTE_H
#define PAGE_REMOTE_H

#include <Arduino.h>

static const char pageRemoteTitle[] PROGMEM = "ATS-Mini Remote";

static const char pageRemote[] PROGMEM = R"HTML(<STYLE>
  .RC { max-width: 480px; margin: 0 auto; padding: 0 0.5em; }
  .RC .FREQ { text-align: center; font-size: 2.4em; font-variant-numeric: tabular-nums; margin: 0.2em 0 0; }
  .RC .SUB { text-align: center; color: #555; margin: 0 0 0.8em; min-height: 1.4em; }
  .RC .ROW { display: grid; grid-template-columns: repeat(3, 1fr); gap: 0.5em; margin-bottom: 0.5em; }
  .RC .ROW.TWO { grid-template-columns: repeat(2, 1fr); }
  .RC BUTTON { min-height: 52px; font: inherit; font-size: 1.05em; border: 1px solid #888; border-radius: 6px; background: #EEF2FF; cursor: pointer; }
  .RC BUTTON:active { background: #C8D4FF; }
  .RC .LABEL { text-align: center; color: #555; font-size: 0.85em; margin: 0.6em 0 0.2em; }
  .RC METER { width: 100%; height: 14px; }
  .RC .ERR { color: #B00; text-align: center; }
</STYLE>
<H1>{{title}}</H1>
{{{navigation}}}
<DIV CLASS="RC">
  <P CLASS="FREQ" ID="freq">--</P>
  <P CLASS="SUB" ID="sub"></P>
  <METER ID="rssi" MIN="0" MAX="80" VALUE="0" TITLE="Signal"></METER>
  <P CLASS="LABEL">Tuning</P>
  <DIV CLASS="ROW"><BUTTON DATA-K="rrrrrrrrrr">&laquo; -10</BUTTON><BUTTON DATA-K="r">&lsaquo; -1</BUTTON><BUTTON DATA-K="R">+1 &rsaquo;</BUTTON></DIV>
  <DIV CLASS="ROW"><BUTTON DATA-K="RRRRRRRRRR">+10 &raquo;</BUTTON><BUTTON DATA-K="b">Band -</BUTTON><BUTTON DATA-K="B">Band +</BUTTON></DIV>
  <P CLASS="LABEL">Volume and mode</P>
  <DIV CLASS="ROW"><BUTTON DATA-K="v">Vol -</BUTTON><BUTTON DATA-K="V">Vol +</BUTTON><BUTTON DATA-K="M">Mode</BUTTON></DIV>
  <DIV CLASS="ROW"><BUTTON DATA-K="s">Step -</BUTTON><BUTTON DATA-K="S">Step +</BUTTON><BUTTON DATA-K="W">Bandwidth</BUTTON></DIV>
  <P CLASS="LABEL">Knob</P>
  <DIV CLASS="ROW"><BUTTON DATA-K="e">Click</BUTTON><BUTTON DATA-K="E">Press</BUTTON><BUTTON DATA-K="o">Wake</BUTTON></DIV>
  <P CLASS="LABEL">Direct frequency</P>
  <DIV CLASS="ROW TWO"><INPUT TYPE="TEXT" ID="direct" PLACEHOLDER="e.g. 9580 kHz or 104.1 MHz"><BUTTON ID="go">Tune</BUTTON></DIV>
  <P CLASS="ERR" ID="err"></P>
</DIV>
<SCRIPT>
const send = body => fetch('/remote/key', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body}).catch(() => {});
document.querySelectorAll('.RC BUTTON[data-k]').forEach(b => b.onclick = () => send('k=' + encodeURIComponent(b.dataset.k)));
document.getElementById('go').onclick = () => {
  const t = document.getElementById('direct').value.trim().toLowerCase();
  const n = parseFloat(t);
  if(isNaN(n)) return;
  let hz = t.includes('mhz') ? n * 1e6 : t.includes('khz') ? n * 1e3 : (n < 1000 ? n * 1e6 : n * 1e3);
  send('f=' + Math.round(hz));
};
async function poll() {
  try {
    const s = await (await fetch('/status.json')).json();
    document.getElementById('freq').textContent = s.frequency;
    document.getElementById('sub').textContent = [s.band, s.mode, s.station, 'Vol ' + s.volume].filter(Boolean).join(' · ');
    document.getElementById('rssi').value = s.rssi;
    document.getElementById('err').textContent = '';
  } catch(e) { document.getElementById('err').textContent = 'Connection lost'; }
  setTimeout(poll, 1000);
}
poll();
</SCRIPT>
)HTML";

#endif // PAGE_REMOTE_H
