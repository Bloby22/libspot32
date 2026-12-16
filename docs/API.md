# Spotify API notes and honest limits

- libspot32 uses only the official Spotify Web API and OAuth 2.0
  Authorization Code flow with PKCE. You need your own app in the
  Spotify developer dashboard to get a `client_id`.
- Playback control (play, pause, next, volume) requires Spotify
  Premium and an active Spotify Connect device. The terminal shows
  and controls playback; audio plays on that device.
- There is no official way to stream Spotify audio into a terminal
  or to inject into the Spotify app. libspot32 does not decrypt,
  download, or bypass DRM, and it does not use unofficial clients.
- Access tokens expire after one hour; refresh them with the
  refresh token from the PKCE exchange (not stored by this library).
- The JSON helpers extract known fields from Spotify responses;
  they are not a general-purpose JSON parser.
