#ifndef LIBSPOT32_SPOT32_H
#define LIBSPOT32_SPOT32_H
/* libspot32: dependency-free core for a Spotify terminal client.
   Builds official Spotify Web API requests and parses responses.
   Playback happens on a Spotify Connect device (Premium); this
   library does not decrypt, download or inject into Spotify. */
#include "libspot32/core/types.h"
#include "libspot32/core/encode.h"
#include "libspot32/api/request.h"
#include "libspot32/parse/json.h"
#include "libspot32/config/config.h"
#include "libspot32/ui/tui.h"
#endif
