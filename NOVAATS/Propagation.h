#ifndef PROPAGATION_H
#define PROPAGATION_H

#include "Common.h"

// HF propagation outlook from NOAA space weather data (10.7 cm solar flux and
// the planetary K index), rated per amateur/broadcast band for day and night.

struct Propagation
{
  bool valid;
  uint16_t sfi;        // 10.7 cm solar flux index
  float kp;            // Planetary K index
  uint32_t fetchedAt;  // millis() of the last successful fetch
  char timestamp[20];  // UTC time of the data
};

extern Propagation propagation;

// Download the latest data over Wi-Fi. Blocks for a few seconds. True on success.
bool propagationFetch();

// Rating 0..3 (closed, poor, fair, good) for a band given in metres (80, 40, 30, 20, 17, 15, 12, 10)
uint8_t propagationRating(uint8_t band, bool night);
const char *propagationRatingName(uint8_t rating);

void drawPropagation();

#endif // PROPAGATION_H
