# OrbisNet SDK

Software development kit for OrbisNet meant for making TSC (Title Service Config) and Game Redirects and so on

With the SDK you write an **extension**: a small PS4 module that OrbisNet loads into one specific game. An extension can:

- send a game's requests to your own server
- hook and patch game code
- make HTTP requests and open WebSockets
- carry a game's peer-to-peer traffic over OrbisNet
- show a menu in the PS4 system UI

## Guides

- @subpage getting_started
- @subpage extensions
- @subpage title_service
- @subpage hooking
- @subpage http
- @subpage websocket
- @subpage peer_networking
- @subpage puiext
- @subpage troubleshooting

The full API is listed under **Topics**.
