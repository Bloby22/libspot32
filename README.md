# libspot32

A small C library and terminal tools for controlling Spotify from
the terminal, built with CMake and no dependencies.

Playback runs on a Spotify Connect device (Premium required for
playback control); the terminal shows now-playing, search requests
and controls through the official Spotify Web API with OAuth PKCE.
It does not inject into Spotify or bypass DRM. See `docs/API.md`.

## Build

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build
./build/spot32 tui-demo
```

## Tools

- `spot32` - auth URL, API request builder, now-playing TUI, config check
- `spot32-pkce` - generate a PKCE verifier and challenge

```sh
./build/spot32-pkce
./build/spot32 auth-url <client_id> http://127.0.0.1:8888/callback <verifier>
./build/spot32 request search "Reznik Bila Nula"
curl -s -H "Authorization: Bearer $SPOTIFY_TOKEN" \
  https://api.spotify.com/v1/me/player/currently-playing | ./build/spot32 now
```

## Layout

- `include/libspot32/{core,api,parse,config,ui}/` - public headers
- `src/{core,api,parse,config,ui}/` - implementation
- `tools/`, `tests/`, `docs/`
- Root tool configs: `.clang-format`, `.clang-tidy`,
  `.editorconfig`, `.gitattributes`, `.env.example`
- CLI wrappers in 5 languages: `examples/{python,go,rust,javascript,shell}/`

## License

MIT
