#ifndef DXLOG_H
#define DXLOG_H

#include "Common.h"

#define DXLOG_PATH "/dxlog.csv"

// Append the current reception to the log. Returns false if the log is full or cannot be written.
bool dxLogAdd();

// Number of entries in the log
int dxLogCount();

// Delete the log
void dxLogClear();

#endif // DXLOG_H
