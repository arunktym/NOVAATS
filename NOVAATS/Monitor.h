#ifndef MONITOR_H
#define MONITOR_H

#include "Common.h"

// Band monitor: repeatedly sweeps the current band and draws a waterfall of
// signal strength over time. Blocks until the encoder is clicked or rotated.
void monitorRun();

#endif // MONITOR_H
