#ifndef PAGE_LOG_H
#define PAGE_LOG_H

#include <Arduino.h>

static const char pageLogTitle[] PROGMEM = "ATS-Mini DX Log";

static const char pageLog[] PROGMEM = R"HTML(<STYLE>
  TABLE.LOG { border-collapse: collapse; margin-bottom: 1em; }
  .LOG TH, .LOG TD { padding: 0.4em 0.5em; text-align: left; }
  .LOG THEAD TH { background-color: #80A0FF; font-size: 0.75em; }
  .LOG TBODY TR:nth-child(even) { background-color: #EDF2FF; }
  .LOG-NAV { max-width: 768px; margin: 1em auto; padding: 0 0.5em; display: flex; gap: 1em; align-items: center; }
  .LOG-NAV BUTTON, .LOG-NAV A.BUTTON { min-height: 44px; padding: 0.5em 1em; font: inherit; text-decoration: none; border: 1px solid #888; background: #EEE; color: #000; border-radius: 4px; display: inline-flex; align-items: center; }
</STYLE>
<H1>{{title}}</H1>
{{{navigation}}}
<P CLASS="LOG-NAV">
  <SPAN>{{count}} entries. Use <B>Menu &rarr; Log It</B> on the receiver to add the current reception.</SPAN>
</P>
<P CLASS="LOG-NAV">
  <A CLASS="BUTTON" HREF="/log.csv" DOWNLOAD="dxlog.csv">Download CSV</A>
  <FORM METHOD="POST" ACTION="/log/clear" ONSUBMIT="return confirm('Delete the whole DX log?')"><BUTTON TYPE="SUBMIT">Clear log</BUTTON></FORM>
</P>
<TABLE CLASS="LOG">
  <THEAD><TR><TH>UTC</TH><TH>Frequency</TH><TH>Mode</TH><TH>Band</TH><TH>RSSI</TH><TH>SNR</TH><TH>Station</TH></TR></THEAD>
  <TBODY>{{{rows}}}</TBODY>
</TABLE>
)HTML";

#endif // PAGE_LOG_H
