# SampAudioStream

[![GitHub release](https://img.shields.io/github/v/release/Walter-Correa/SampAudioStream?include_prereleases&color=blue)](https://github.com/Walter-Correa/SampAudioStream/releases)
[![License: MPL 2.0](https://img.shields.io/badge/License-MPL%202.0-brightgreen.svg)](https://opensource.org/licenses/MPL-2.0)
[![Platform](https://img.shields.io/badge/platform-SA--MP%20%7C%20open.mp-orange.svg)](https://open.mp)

**SampAudioStream** is a high-performance, asynchronous C++20 universal audio streaming plugin and native component engineered specifically for **San Andreas Multiplayer (SA-MP)** and **open.mp**.

It allows Pawn developers to play audio from **YouTube, SoundCloud, Twitch, Kick, Vimeo, TikTok**, and hundreds of other video/audio platforms—as well as **live broadcasts, Shoutcast/Icecast online radios, HLS streams, and direct MP3/OGG/WAV/FLAC links**—with **no installation on Windows** and **a single package on Linux** (32-bit `libcurl`), **zero `ffmpeg` dependency**, built-in **in-memory MP3 transcoding**, **spatial 3D/world/interior filtering**, **time-synchronized radius playback**, **asynchronous in-game music search**, and **synchronized multi-player radio channels**.

---

## Extending Standard SA-MP / open.mp AudioStream

| Feature / Capability | Standard `PlayAudioStreamForPlayer` | SampAudioStream |
| :--- | :--- | :--- |
| **Platform Architecture** | Built-in server native | ✅ Unified dual-runtime binary: native **open.mp Component** + **SA-MP Plugin** (32-bit `x86`) |
| **Server Dependencies** | None | ✅ Windows: none · Linux: 32-bit `libcurl` only (the server log prints the exact install command); static CRT (`/MT` & `-static-libstdc++`), embedded codecs, auto-provisioned `yt-dlp` + `quickjs-ng` |
| **Transcoding Engine** | Client plays direct HTTP audio only | ✅ Embedded static C++ pipeline (`libopus`, `libogg`, `fdk-aac`, `mp3lame`, `dr_libs`, `stb_vorbis`) + ICY `StreamTitle` framing |
| **Video, Audio & Live Sites** | Direct `.mp3`/`.ogg`/Shoutcast only | ✅ YouTube (videos & lives incl. RFC 8216 ADTS/fMP4), SoundCloud, Twitch, Kick, Vimeo, TikTok, HLS (`.m3u8` / MPEG-TS), extensionless Shoutcast/Icecast & more |
| **Drop-In Compatibility** | Native behavior | ✅ Transparently hooks `PlayAudioStreamForPlayer` & `StopAudioStreamForPlayer`, LAN-aware local URLs, CP1252 Pawn encoding default + full `SA_*` API |
| **World / Interior / Volume** | Global `usepos` only; no server volume scaling | ✅ Native `worldid`, `interiorid`, and `volume` (`0.0`–`200.0`) parameters |
| **Radius Time Synchronization** | Static URL starts from beginning per player | ✅ `SA_PlayAudioStream` paces finite tracks at `1x` real-time so latecomers entering the radius hear the current timestamp |
| **In-Game Music Search** | ❌ None | ✅ Non-blocking `SA_SearchAudioStream` returning structured results via callbacks for interactive Pawn dialogs |
| **Dynamic 3D Attachment** | Static coordinates only | ✅ `SA_AttachAudioStreamToPlayer` & `SA_AttachAudioStreamToVehicle` |
| **Synchronized Radio Channels** | ❌ None | ✅ `SA_CreateAudioStreamChannel`, `SA_QueueChannelAudioStream`, `SA_SkipChannelAudioStream`, 3D positional/vehicle/player channels, queue manipulation & loop modes, elapsed/listener queries, creator ownership, passwords, destroy policies, and atomic JSON disk persistence |
| **Caching & Memory Footprint** | Uncached client HTTP requests | ✅ In-memory LRU+TTL metadata/search cache + ~30s sliding ring buffers (zero MP3 disk bloat) |

---

## Documentation Hub

Modular guides and exhaustive API documentation are available in the [`docs/`](docs/) directory:

| Guide | Description |
| :--- | :--- |
| **[📖 Getting Started](docs/getting-started.md)** | Requirements, installation for SA-MP & open.mp, firewall setup, first startup log, `config.json` reference, troubleshooting, and FAQ. |
| **[🔊 Playback, Hooking & Spatial Audio](docs/playback-and-spatial.md)** | `SA_PlayAudioStreamForPlayer` vs. `SA_PlayAudioStream`, radius time sync, live streams, volume, pause, and 3D entity attachment. |
| **[🔎 Music Search & Synced Channels](docs/search-and-channels.md)** | Asynchronous `SA_SearchAudioStream` dialog workflows and synchronized multi-player radio stations with passwords, creator lifecycle, and queues. |
| **[⚙️ Architecture, Transcoding & Caching](docs/architecture-and-caching.md)** | Internal C++20 worker pool, embedded codecs, HLS/MPEG-TS live decoding, LRU RAM cache, and ~30s ring buffers. |
| **[📚 Complete API Reference](docs/api-reference.md)** | Exhaustive reference for all 96 `SA_*` natives, hooked vanilla natives, 22 callbacks, enums, constants, and helpers (plus optional `audio.normalize_volume` equalization for transcoded/proxy streams and live broadcasts, excluding direct passthrough). |
| **[⚠️ Important Notes](#important-notes)** | Extractor (`yt-dlp`) dependency notice, server owner content responsibility, and non-affiliation disclaimer. |

---

## Important Notes

* **Platform Extractor Dependency (`yt-dlp`):** Platform streams (YouTube, SoundCloud, Twitch, etc.) are resolved by `yt-dlp`, which the plugin downloads and keeps updated automatically. When a platform changes its internals, extraction may fail temporarily until a new `yt-dlp` release is published and picked up by the automatic update. Direct audio URLs and internet radios do not depend on `yt-dlp`. See [Troubleshooting](docs/getting-started.md#6-troubleshooting) for how to force an update and [the YouTube Cookies Guide](docs/youtube-cookies.md) if YouTube challenges your VPS IP with *"Sign in to confirm you're not a bot"*.
* **Content Responsibility:** SampAudioStream does not host, store, or distribute any media. It only relays audio that the server owner (or players, through your scripts) chooses to play. Server owners are solely responsible for ensuring they have the rights to broadcast the content played on their servers and for complying with the terms of service of the platforms they stream from.
* **No Affiliation:** SampAudioStream is an independent community project and is not affiliated with, endorsed by, or sponsored by YouTube, Google, SoundCloud, Twitch, Take-Two Interactive, Rockstar Games, the SA-MP team, or the open.mp team. All trademarks belong to their respective owners.

---

## Quick Start & Installation

Follow these 5 steps to install SampAudioStream and play your first track:

1. **Download the release archive for your server OS:** download `SampAudioStream-Windows.zip` or `SampAudioStream-Linux.zip` from [GitHub Releases](https://github.com/Walter-Correa/SampAudioStream/releases) (matching the **server** host OS). Verify the archive contains `plugins/`, `components/`, `include/SampAudioStream.inc`, and `filterscripts/FS_SampAudioStream_Demo.{pwn,amx}`. ([Full details](docs/getting-started.md#2-installation))
2. **Check host dependencies:** **Windows** requires nothing extra; **Linux** requires 32-bit `libcurl` (`libcurl.so.4`). If `libcurl` is missing on Linux, the server log prints the exact install command for your distribution. ([Distribution commands](docs/getting-started.md#1-requirements))
3. **Copy the binary folder and include file:** copy **only one** binary folder (`plugins/` **or** `components/` — never both) plus `include/SampAudioStream.inc` into `pawno/include/` (SA-MP) or `qawno/include/` (open.mp). ([Installation guide](docs/getting-started.md#2-installation))

   | Server Runtime | Binary Folder | Config Edit Required? |
   | :--- | :--- | :--- |
   | SA-MP 0.3.7 | `plugins/` | Yes, add `plugins SampAudioStream.dll` (or `.so`) in `server.cfg` |
   | open.mp (recommended) | `components/` | No (loaded automatically) |
   | open.mp legacy mode | `plugins/` | Yes, add `"SampAudioStream"` under `pawn.legacy_plugins` in `config.json` |

   > [!IMPORTANT]
   > Copy **only one** binary folder (`plugins/` **or** `components/`). Loading both in the same server process is rejected.

4. **Open the streaming TCP port:** allow inbound TCP traffic on every port of `network.http_port` (default `7778-7785`, the first free one is used) in your OS firewall and VPS security group (note: LAN players automatically receive local/loopback URLs when `lan_aware_urls` is `true`, while remote players require port-forwarding). Start the server and confirm `HTTP audio streaming server listening on ...` appears in the console log. ([Firewall & verification steps](docs/getting-started.md#3-open-the-audio-port-firewall))
5. **Include `<SampAudioStream>` in your Pawn script and compile:** place `#include <SampAudioStream>` **after** `<open.mp>` or `<a_samp>`, then recompile and start playing audio. Confirm `yt-dlp ... downloaded and SHA-256 verified` and `QuickJS-ng downloaded and SHA-256 verified` appear on first boot. ([First startup log](docs/getting-started.md#4-first-startup-what-the-log-should-show))

```pawn
#include <open.mp> // Or <a_samp>
#include <SampAudioStream>

CMD:play(playerid, params[])
{
    if (isnull(params)) return SendClientMessage(playerid, -1, "Usage: /play <URL or song name>");

    // Works with YouTube, SoundCloud, Twitch, direct MP3, radios, or plain search text
    SA_PlayAudioStreamForPlayer(playerid, params, 0.0, 0.0, 0.0, 50.0, false, -1, -1, 90.0);
    return 1;
}

CMD:zone(playerid, params[])
{
    if (isnull(params)) return SendClientMessage(playerid, -1, "Usage: /zone <URL or song name>");

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    // Everyone entering the 35m radius hears the song synchronized at its current timestamp
    SA_PlayAudioStream(params, x, y, z, 35.0, true, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), 85.0);
    return 1;
}
```

See [`FS_SampAudioStream_Demo.pwn`](FS_SampAudioStream_Demo.pwn) for a complete plug-and-play English showcase filterscript (`/audiomenu` / `/sa`) demonstrating all 96 `SA_*` natives, hooked vanilla functions, player mute/source tracking, global pause, stream listing/stats, playlist import, seeking, queue item moving, listener skip voting, previous-track history, live radio text inspection/overrides, boombox/vehicle attachment, volume/position/distance controls, local music library browsing, channel playlist mode, sound effects, on-screen stream text toggle, persistent or temporary channels, and synchronized radio channels.

---

## Complete API Reference

All 96 `SA_*` natives, hooked vanilla functions, 22 callbacks, constants, and enums are documented with signatures and examples in **[`docs/api-reference.md`](docs/api-reference.md)**:

* **[Playback & Control](docs/api-reference.md#1-playback--control-natives):** `SA_PlayAudioStreamForPlayer`, `SA_PlayAudioStream`, `SA_StopAudioStreamForPlayer`, `SA_StopAudioStream`, `SA_PauseAudioStreamForPlayer`, `SA_PauseAudioStream`, `SA_SeekAudioStream`, `SA_SetPlayerAudioStreamMuted`, `SA_IsPlayerAudioStreamMuted`, `SA_SetPlayerAudioStreamGroupMuted`, `SA_IsPlayerAudioStreamGroupMuted`, `SA_GetPlayerAudioStreamSource`, `SA_SetPlayerAudioStreamVolume`, `SA_SetAudioStreamVolume`, `SA_SetPlayerAudioStreamDistance`, `SA_SetAudioStreamDistance`, `SA_SetPlayerAudioStreamPos`, `SA_SetAudioStreamPos`
* **[Spatial & Entity Attachment](docs/api-reference.md#2-spatial--attachment-natives):** `SA_AttachAudioStreamToPlayer`, `SA_AttachAudioStreamToVehicle`
* **[Asynchronous Music Search](docs/api-reference.md#3-asynchronous-music-search-natives):** `SA_SearchAudioStream`, `SA_CancelAudioStreamSearch`
* **[Synchronized Radio Channels](docs/api-reference.md#4-synchronized-radio-channel-natives):** `SA_CreateAudioStreamChannel`, `SA_DestroyAudioStreamChannel`, `SA_SetAudioStreamChannelName`, `SA_GetAudioStreamChannelLiveTitle`, `SA_SetAudioStreamChannelLiveTitle`, `SA_PlayChannelAudioStream`, `SA_QueueChannelAudioStream`, `SA_QueueChannelAudioStreamPlaylist`, `SA_SeekChannelAudioStream`, `SA_RemoveAudioStreamChannelQueue`, `SA_InsertAudioStreamChannelQueue`, `SA_ReplaceAudioStreamChannelQueue`, `SA_MoveAudioStreamChannelQueue`, `SA_ShuffleAudioStreamChannelQueue`, `SA_SkipChannelAudioStream`, `SA_StopChannelAudioStream`, `SA_PauseChannelAudioStream`, `SA_SetChannelAudioStreamVolume`, `SA_SetAudioStreamChannelLoop`, `SA_GetAudioStreamChannelLoop`, `SA_SetAudioStreamChannelPos`, `SA_ClearAudioStreamChannelPos`, `SA_SetAudioStreamChannelGroup`, `SA_GetAudioStreamChannelGroup`, `SA_AttachAudioStreamChannelToPlayer`, `SA_AttachAudioStreamChannelToVehicle`, `SA_JoinAudioStreamChannel`, `SA_LeaveAudioStreamChannel`, `SA_IsPlayerInAudioStreamChannel`, `SA_GetPlayerAudioStreamChannel`, `SA_SetAudioStreamChannelPass`, `SA_CheckAudioStreamChannelPass`, `SA_SetAudioStreamChannelCreator`, `SA_SetAudioStreamChannelDestroy`, `SA_GetAudioStreamChannelDestroy`, `SA_SetAudioStreamChannelIdleSuspend`, `SA_GetAudioStreamChannelIdleSuspend`, `SA_GetAudioStreamChannelCount`, `SA_GetAudioStreamChannelID`, `SA_GetAudioStreamChannelInfo`, `SA_GetAudioStreamChannelTrack`, `SA_GetAudioStreamChannelElapsed`, `SA_GetAudioStreamChannelListener`, `SA_GetAudioStreamChannelQueue`, `SA_GetAudioStreamChannelQueueLabel`, `SA_SetAudioStreamChannelQueueLabel`, `SA_SetAudioStreamChannelDescription`, `SA_GetAudioStreamChannelDescription`, `SA_SetAudioStreamChannelQueueDescription`, `SA_GetAudioStreamChannelQueueDescription`, `SA_GetAudioStreamChannelTrackDescription`, `SA_FindAudioStreamChannelQueue`, `SA_ClearAudioStreamChannelQueue`
* **[Diagnostics & Metadata](docs/api-reference.md#5-diagnostics--metadata-natives):** `SA_GetPlayerAudioStreamID`, `SA_GetAudioStreamCount`, `SA_GetAudioStreamID`, `SA_GetAudioStreamOwner`, `SA_GetAudioStreamElapsed`, `SA_GetAudioStreamURL`, `SA_GetAudioStreamStats`, `SA_GetAudioStreamInfo`, `SA_GetAudioStreamLiveTitle`, `SA_SetAudioStreamLiveTitle`, `SA_IsAudioStreamExtractorReady`, `SA_GetAudioStreamHttpPort`
* **[Hooked Vanilla Natives](docs/api-reference.md#6-hooked-vanilla-sa-mp-natives):** `PlayAudioStreamForPlayer`, `StopAudioStreamForPlayer`
* **[Callbacks](docs/api-reference.md#7-callbacks):** `OnAudioStreamProcessing`, `OnAudioStreamWaiting`, `OnAudioStreamReady`, `OnAudioStreamStart`, `OnAudioStreamFinished`, `OnAudioStreamError`, `OnAudioStreamLiveTitleChange`, `OnPlayerAudioStreamSourceChange`, `OnPlayerAudioStreamNoConnect`, `OnAudioStreamSearchResults`, `OnAudioStreamSearchResultItem`, `OnAudioStreamChannelDestroyed`, `OnAudioStreamChannelTrackWaiting`, `OnAudioStreamChannelTrackStart`, `OnAudioStreamChannelQueueEnd`, `OnAudioStreamChannelError`, `OnAudioStreamChannelReconnecting`, `OnAudioStreamChannelRestored`, `OnAudioStreamChannelPlaylistQueued`, `OnAudioStreamChannelLiveTitleChange`, `OnAudioStreamChannelLabelChange`, `OnAudioStreamLoginChange`

---

## Building from Source

### Prerequisites
* **CMake 3.20+** and **Git** (dependencies `nlohmann_json`, `asio`, `ogg`, `opus`, `fdk-aac`, `mp3lame_static`, `dr_libs`, `stb`, and `sqlite3` are fetched automatically via CMake `FetchContent`)
* **Windows:** Visual Studio 2022 (Desktop C++ workload)
* **Linux:** GCC 10+ / Clang with `gcc-multilib g++-multilib` (for `-m32` x86 builds)
* **SDKs in `deps/`:**
  ```bash
  git clone --depth 1 --recurse-submodules --shallow-submodules https://github.com/openmultiplayer/open.mp-sdk.git deps/open.mp-sdk
  git clone --depth 1 https://github.com/maddinat0r/samp-plugin-sdk.git deps/samp-plugin-sdk
  ```
  The commits used by official builds are pinned in `cmake/sdk-pins.txt`.

### Compiling on Windows (1-Click Script)
Run the automated MSVC build script:
```cmd
build_msvc.bat
```
*(Automatically configures CMake for `Win32`, compiles Release binaries, runs `core_tests`, and builds `dist/SampAudioStream-Windows.zip`.)*

### Compiling on Linux
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=cmake/linux-x86.cmake
cmake --build build --parallel
ctest --test-dir build -R core_tests --output-on-failure
```

To run only some tests, set `SAS_TEST_FILTER` to a comma-separated list of parts of their names (for example `SAS_TEST_FILTER=TestRound88 ./build/sampaudiostream_tests`). Without it, every test runs.

---

## Version history

<details>
<summary>Show the version history</summary>

### 2.6.1 — 30/12/2026
- **Stopped Audio No Longer Keeps Playing**:
  - The SA-MP client ignores a stop that arrives while it is still connecting to the stream sent just before it, and then plays that stream anyway. This happened, for example, when a player left a channel next to a car with speakers on and was muted right after: the car's music kept playing even though the server had stopped it. A stop sent within `10` s of a play is now sent again after `1.5`, `5` and `10` s, while the player should still hear nothing and unless something new was sent in between.
- **One Command per Player and Tick**:
  - Scripts often change a player's audio several times in one callback (leave a channel, stop a stream, join another). Each change used to reach the client at once, so it could get a play immediately followed by a stop or another play, and the client could keep the wrong one or play both. Commands are now held until the end of the server tick and only the last one per player is sent. Something started and stopped inside the same tick never reaches the client.
  - The client writes its own `Audio stream: <url>` line in the chat when it receives a play, which now happens after every message sent in the same callback. A script that hides that line by clearing the chat right after the play must clear it from a short timer (about `200` ms) instead.
- **Fewer Leftover Sounds and Streams**:
  - `StopAudioStreamForPlayer` (hooked native and include) now leaves the channel before stopping the personal stream, so a player in a channel no longer gets the channel and then a stop.
  - Muting personal audio (`SA_SetPlayerAudioStreamMuted(playerid, true, true)`) now ends a sound that is playing; it used to start again, cut short, after the unmute.
  - A stream played with the plain `PlayAudioStreamForPlayer` by a script without the include now waits while personal audio is muted, and gives way at once to a source with a higher priority or when the player is outside its range.
  - Joining a channel suspended for being idle no longer plays a nearby speaker or boombox for a moment before the channel comes back.
  - `OnAudioStreamError` no longer fires for a stream the script already replaced or stopped.
- **Clearer "Did Not Connect" Warning**:
  - The warning for a player who did not open the audio within `15` s now names the audio (personal stream, channel, global stream or channel range). When a client from outside the server has listened in the last hour, it says the port is open and points to the player's side, instead of suggesting the server firewall.
- **Shorter YouTube Login Message**:
  - The line logged when the plugin starts using a browser's YouTube login is now `YouTube login in use: Firefox (profile: ...).`, printed once per profile until that login is lost. With `debug` on, every switch is logged. The advice to use a secondary account stays in the [YouTube login guide](docs/youtube-cookies.md).
- **Running Only Some Tests**:
  - `SAS_TEST_FILTER` runs only the tests whose names contain one of its comma-separated parts, so the suite can be split into parts that run at the same time. Without it, every test runs, as before.

### 2.6.0 — 20/12/2026
- **New Browser Logins Without a Restart**:
  - When YouTube blocks the server and no browser has a valid login, signing in to YouTube in the browser now takes effect on the next blocked video, in about a minute. The plugin used to ignore the browsers for 30 minutes after a failed check, so a new login needed a server restart. It now retries early, at most once per minute, only the browser profiles whose cookies changed.
- **Channels Come Back After a Missing Login**:
  - A playlist channel that stopped because YouTube asked for a login used to forget its track, so it stayed silent even after a restart until someone played something. It now keeps the first refused track and its position, and tries again when a player joins the channel (at most once per minute) or after a server restart. Channels stopped by broken links or by age-restricted videos still stay stopped.
- **Firefox Logins Work While Firefox Is Open**:
  - Firefox keeps recent cookies in a separate file (`cookies.sqlite-wal`) that `yt-dlp` does not read, so a new login could stay unnoticed until Firefox was closed. The plugin now gives `yt-dlp` a temporary, complete copy of the profile's cookies, deleted right after use, and notices logins that only changed that file. The Firefox profile is never modified. This adds SQLite to the plugin (no new files to install).
- **New Callback for the YouTube Login**:
  - `OnAudioStreamLoginChange(bool:working, const source[])` fires once when YouTube asks for a login and none works, and once when the login is back, so scripts can warn the staff. Age-restricted videos do not fire it.
- **One Video No Longer Stops YouTube**:
  - When YouTube blocks the server, a removed, private or age-restricted video could make the plugin give up a working browser login, so every YouTube song failed for up to 30 minutes. With `cookies.txt`, an age-restricted video stopped YouTube until the file was replaced or the server restarted. The login now stays in use, the player gets the real error of that video, and `OnAudioStreamLoginChange` no longer reports a lost login in these cases. A network error while a Firefox login is checked no longer counts as a refused login either.
- **No More Pauses on Slow YouTube Downloads**:
  - YouTube limits a request for a whole file to about twice the playback speed, so a small dip in the server's connection made a song pause every few seconds. Files that `yt-dlp` marks for download in pieces (YouTube does) are now downloaded in pieces of up to `2 MB`, as `yt-dlp` does, which YouTube serves at full speed. Starting in the middle of a song is also much faster. A connection that fails before a piece starts is tried again after `0.5` s and `1.5` s, like the first request of a song. Other files are downloaded as before.
- **Demo Filterscript Updated to 2.6.0 (`FS_SampAudioStream_Demo.pwn`)**:
  - `OnAudioStreamLoginChange` warns the RCON admins in game and logs when the YouTube login stops working and when it is back.
- **Maintenance Automation** (repository only):
  - The weekly check opens a Deno / QuickJS-ng pull request only when the latest `yt-dlp` requires a newer runtime than the plugin ships, marked as urgent; a newer runtime that is not required is only printed in the run log. It fails with a clear message if `yt-dlp` changes how it declares that minimum.
  - The unit tests may run for up to `600` s in the Build and Release workflows, since the YouTube login tests made the suite longer.

### 2.5.1 — 11/12/2026
- **Live Radios Stay Near the Live Edge**:
  - Many radio servers (Icecast/SHOUTcast) answer a new connection with a burst of past audio, sometimes close to a minute of it. A new live channel used to queue all of it, so a listener connected before the first audio (such as the driver who turns on a vehicle's speakers) heard the radio up to 30 s behind the live edge and behind anyone who joined later. The start of a live radio (not HLS) is now held until the burst is over (it starts about 1.3 s later than before on a radio with a one-minute burst, measured on Hunter FM), and only its newest 48 KB (about 3 s at 128 kbps, the same as a later join) go out. This applies to channels and to personal streams the plugin transcodes, and again after a reconnection.
  - Live HLS streams (such as YouTube lives) now go out at real time, with the same ~3 s lead as a channel join, instead of one segment at a time. A listener who joined between two segments ran dry until the next one arrived and heard a different point than earlier listeners (on a YouTube live: 7 s of silence in 2 minutes and 12.7 s apart); now the stream is steady and every listener hears the same point.
  - Pausing a live radio (channel or personal stream) no longer makes it resume where it stopped, behind the live edge by the whole pause: the radio keeps being read and its audio dropped while paused, so it comes back live.
  - A personal live radio the plugin transcodes comes back near the live edge, like a channel join, after anything that takes it off the player for a while (a sound played over it, a personal mute, a pause, new position or distance options), instead of where the player left it, which put them further behind each time, up to 30 s.
  - A listener that falls more than 30 s behind now resumes from the start of an MP3 frame instead of the middle of one.
  - An audio link without an audio extension (a text-to-speech or download link, for example) whose reply has a length and no `icy-*` headers is now played as a file, titled like other files. It used to be treated as a live radio, which with this version would also have cut it to its last seconds.
- **Names of Live Streams**:
  - A YouTube live (or another platform live) is now titled with its stream name alone; yt-dlp appends the current date and time to the title of a live stream, and that used to show up on screen and in `OnAudioStreamChannelTrackStart` (for example `lofi hip hop radio 2026-12-11 12:10`).
  - A platform live pasted without a label into a channel queue now takes that stream name as its label, like a video does, instead of keeping the raw link. Live radios (Icecast/SHOUTcast, HLS links) still keep their link or the label given by the script, since their title is the song playing.

### 2.5.0 — 07/12/2026
- **Automatic Reconnection**:
  - When a channel's track fails because of the network (DNS, timeouts, refused or dropped connections, including a live radio dropping mid-stream), the channel waits and tries the same track again (`5`, `15`, `30`, then every `60` s) instead of failing at once, so radios and playlists come back by themselves when a server's connection returns.
  - The new `OnAudioStreamChannelReconnecting(channelid, attempt, wait_ms, error_code, error_message[])` callback reports each wait, and the channel reads the new `SA_STATE_RECONNECTING` state. Listeners stop hearing the channel while it waits and are attached again when the audio returns; failed retries fire nothing else, and `OnAudioStreamChannelTrackStart` fires once the track is really back.
  - Retries last up to the new `channels.reconnect_seconds` (`600` s by default; `0` keeps the old behaviour), or up to `60` s for a finished track with another entry after it, so playlists move on instead of stalling. Then `OnAudioStreamChannelError` fires and the channel moves on or stops as before. Local library files, HTTP errors (such as `404`) and unavailable videos are never retried.
  - Behaviour change: network failures no longer fire `OnAudioStreamChannelError` right away; scripts that announce errors should also handle `OnAudioStreamChannelReconnecting`.
- **Live Radio Titles From the Stream Itself**:
  - A Shoutcast/Icecast radio's song title (ICY `StreamTitle`) is now read from the audio stream the plugin is already playing instead of a separate connection every `audio.live_title_poll_seconds`. A new title fires `OnAudioStreamChannelLiveTitleChange` / `OnAudioStreamLiveTitleChange` about `5` s after the new song reaches the listeners (it used to arrive anywhere from right away to well over `30` s later, since only 2 polls ran at a time for all radios), and the radio no longer sees an extra listener every `30` s.
  - Radios that send no titles inside their stream are still polled as before, starting `10` s after the track starts; `audio.live_title_poll_seconds = 0` still turns live titles off.
  - Radios that interleaved titles in their audio without being asked no longer have those bytes mixed into the sound.
- **Radio Links Ending in `.mp3`**:
  - A link ending in an audio extension (`.mp3`, `.ogg`, `.aac`...) used to be taken as a finite file without asking the server, so radio mounts such as `/stream.mp3` started with the file name as their title, were paced like a file, and on global streams were transcoded instead of going straight to the players. Such a link is now checked once when it is resolved (a `HEAD`, or a short ranged `GET` when the server refuses `HEAD`); when the server answers with Shoutcast/Icecast `icy-*` headers it plays as a live radio, like links without an extension, with the station name as the title from the start.
  - Real files are unchanged, and a link whose check fails is still played as a file. Personal streams at `100` % volume still go straight to the player without the check.
- **Demo Filterscript Updated to 2.5.0 (`FS_SampAudioStream_Demo.pwn`)**:
  - `OnAudioStreamChannelReconnecting` tells a channel's listeners once that the connection was lost and is being retried, and logs every retry; channel states show "Reconnecting".
- **Updated Libraries**:
  - nlohmann/json 3.12.0, asio 1.39.0, libogg 1.3.6, libopus 1.6.1, fdk-aac 3.0.0, `stb_vorbis` 1.25 (stricter checks on malformed Ogg files) and the latest `dr_libs` (`dr_flac`, `dr_wav` and `dr_mp3` fixes for malformed files).
- **Fixes**:
  - open.mp reported the component as version 2.2.0; it now reports the real version.
  - When yt-dlp failed, the error in the server log and in `OnAudioStreamChannelError` was the start of its output, usually retry warnings ("Retrying (1/3)..."), cut off before the real reason and split over several lines. It is now the final `ERROR:` line on a single line, with link parameters removed.
- **Maintenance Automation** (repository only):
  - A weekly workflow opens pull requests for new Deno / QuickJS-ng releases (with recomputed download hashes) and new open.mp / SA-MP SDK commits, and keeps an issue listing newer library releases; each says whether a new release is needed. See [docs/maintenance.md](docs/maintenance.md).
  - Changes waiting for a release are listed under "Unreleased" in this version history, or under a version written by hand. The Release workflow asks how to pick the version (auto, the default, uses the version written by hand; patch, minor or major are for "Unreleased"), sets it in every file, dates the changelog with the release day and publishes it.

### 2.4.0 — 23/11/2026
- **Channel and Track Descriptions**:
  - New `SA_SetAudioStreamChannelDescription` / `SA_GetAudioStreamChannelDescription` give a channel a free-text description, and `SA_SetAudioStreamChannelQueueDescription` / `SA_GetAudioStreamChannelQueueDescription` do the same for each queue entry. Text is cleaned of control characters and cut to 256 UTF-8 bytes.
  - An entry's description belongs to the entry: it follows moves, shuffles, removals of other entries, queue loops and playlist mode, and `SA_GetAudioStreamChannelTrackDescription` returns the description of the track that is playing.
  - Persistent channels save both descriptions (`description_hex` / `pawn_description_hex`); files from older versions load with empty descriptions.
- **Idle Channel Suspension**:
  - New `SA_SetAudioStreamChannelIdleSuspend` / `SA_GetAudioStreamChannelIdleSuspend`: after a grace time with no joined listener, a channel stops and frees its transcoder slot, and the next listener resumes it at the same track (library files at the same second; online tracks from the beginning, since seeking them means downloading everything before that point). Scripts see the new `SA_STATE_SUSPENDED` state.
  - While suspended, skipping moves the saved position without starting playback; positioned channels are never suspended.
  - Persistent channels save the option and the saved second; after a restart they come back suspended instead of playing to nobody.
- **Fresher Next-Track Links**:
  - Channels now prepare the next track about 60 seconds before the current one ends instead of as soon as it starts, and a cached media link older than 3 minutes is resolved again, so the next track rarely starts with an expired link (a rejected link used to cost about 10 seconds of silence while it was resolved again).
- **Rename a Queue Entry (`SA_SetAudioStreamChannelQueueLabel`)**:
  - Changes an entry's label (the name scripts show in lists) without touching its URL, position or description; persistent channels save it. The original label is remembered and comes back when the label is set to `""` (read it with `SA_GetAudioStreamChannelQueueLabel(..., original = true)`).
  - Entries added without a label, such as pasted links, take the real track title in the background a few seconds after being added (live radios excluded), so lists stop showing raw links; the new `OnAudioStreamChannelLabelChange` callback tells scripts when that happens so open menus can refresh.
  - `SA_ReplaceAudioStreamChannelQueue` takes an optional `keep_label` to keep the name the entry was showing (custom or original).
  - The listeners' on-screen stream text shows the entry label for finite tracks, and renaming the playing entry updates it right away.
- **Replace a Queue Entry (`SA_ReplaceAudioStreamChannelQueue`)**:
  - Replaces an entry in place with a new URL and label without removing and re-adding it; its description is cleared unless `keep_description = true`. Replacing the entry that is playing starts the new track at once in its place, and on a suspended channel the saved track becomes the new one.
- **Join Without the Password (`ignore_password`)**:
  - `SA_JoinAudioStreamChannel` takes an optional `bool:ignore_password` (default `false`), so scripts can let a channel's creator or admins join a password-protected channel without the password. Existing calls are unchanged.
- **Demo Filterscript Updated to 2.4.0 (`FS_SampAudioStream_Demo.pwn`)**:
  - Channel menu > Channel Description and queue item > Edit Description set and show both descriptions, queue lists show each item's description, and listeners get the track description when a track starts (`SA_GetAudioStreamChannelTrackDescription`).
  - Channel menu > Toggle Idle Suspension turns idle suspension on or off and shows whether the channel is suspended.
  - The channel creator and RCON admins join password-protected channels without typing the password (`SA_JoinAudioStreamChannel` with `ignore_password = true`).
  - Queue item > Replace With URL / Query replaces the item in place (`SA_ReplaceAudioStreamChannelQueue`), Replace Keeping the Name keeps its name (`keep_label`), and Rename Item sets its label (`SA_SetAudioStreamChannelQueueLabel`) showing the current and original names (blank restores the original).
  - `OnAudioStreamChannelLabelChange` logs when an item added without a name gets its real title.

### 2.3.1 — 22/11/2026
- **Attach With Range in One Update**:
  - `SA_AttachAudioStreamChannelToPlayer` and `SA_AttachAudioStreamChannelToVehicle` take an optional `Float:distance`. A value above `0.0` sets the hearing range together with the attachment, so listeners get one re-dispatch instead of the two caused by `SA_SetAudioStreamChannelPos` followed by an attach (which could make the SA-MP client play two streams at once). `0.0` keeps the current range; non-finite values are rejected.
- **Vehicle Attachments Follow World and Interior**:
  - Streams and channels attached with `SA_AttachAudioStreamToVehicle` / `SA_AttachAudioStreamChannelToVehicle` now follow the vehicle's virtual world (and interior on open.mp; SA-MP 0.3.7 has no `GetVehicleInterior`), so a sound car moved into another world is no longer heard by players in the original world at the same coordinates. Player attachments already tracked world and interior.
- **HTTP Port List (`network.http_port`)**:
  - `network.http_port` is now a list of TCP ports, single ports and ascending ranges separated by commas, tried in order (default `"7778-7785"`, e.g. `"7778-7780,7785,7792"`). The first free port is used immediately; when every port is busy, as happens right after a quick server restart, the list is retried every 250 ms for up to 3 s before falling back to an OS-assigned port with a warning.
  - Legacy integers keep working (`7778` is a one-port list, `0` the default list); invalid lists fall back to the default.
  - A busy fixed port no longer fails initialization; it follows the same retry and fallback.
- **English System Error Messages**:
  - Socket and file errors in the log are described in English (for example `address already in use (10048)`) instead of the localized text Windows returns.
- **Range Groups**:
  - New `SA_SetAudioStreamChannelGroup` / `SA_GetAudioStreamChannelGroup` put a channel in a range group (`1..31`), and `SA_SetPlayerAudioStreamGroupMuted` / `SA_IsPlayerAudioStreamGroupMuted` let a player stop hearing that group through range while joined channels keep playing, so scripts can offer separate "hear boomboxes" and "hear car speakers" options instead of muting everything. The group is saved with persistent channels.
- **Titles Without File Extensions**:
  - Music library tracks, folder playlist imports and direct audio file links now use the file name without its audio extension as title and queue label (`Artist - Song.mp3` shows as `Artist - Song`), which also reaches `OnAudioStreamReady`, `OnAudioStreamChannelTrackStart` and the on-screen stream text. The `library://` references keep the full file name.
- **Demo Filterscript Updated to 2.3.1 (`FS_SampAudioStream_Demo.pwn`)**:
  - Attaching a channel to your vehicle or to yourself asks for the radius and passes it in the attach call (`SA_AttachAudioStreamChannelToVehicle` / `SA_AttachAudioStreamChannelToPlayer` with `distance`).
  - Library track lists, the track menu and queue labels show names without the audio extension.
  - New range group demos: Channel > Spatial > Set Range Group (`SA_SetAudioStreamChannelGroup` / `SA_GetAudioStreamChannelGroup`) and main menu > Mute a Range Group (`SA_SetPlayerAudioStreamGroupMuted` / `SA_IsPlayerAudioStreamGroupMuted`).
- **No Restart When Joining or Leaving a Channel Inside Its Range**:
  - Joining (`SA_JoinAudioStreamChannel`) or leaving (`SA_LeaveAudioStreamChannel`) a positioned channel while standing inside its range no longer restarts the audio: the client already plays the same stream, so the plugin only moves the player between the channel and range tiers and fires `OnPlayerAudioStreamSourceChange`. Typical case: getting in or out of a car whose speakers are on.

### 2.3.0 — 21/11/2026
- **Sound Effects Folder (`audio.sound_dir`) & `SA_PlayAudioStreamSoundForPlayer`**:
  - New `audio.sound_dir` folder (`"scriptfiles/SampAudioStream/sound"`, created on startup) for short sound effects such as alerts, notifications, jingles and gameplay sounds, kept apart from the music library (a startup warning is logged when it overlaps `audio.music_dir`).
  - New `SA_PlayAudioStreamSoundForPlayer(playerid, sound[], posX, posY, posZ, distance, usepos)` serves `.mp3`, `.ogg` and `.wav` files up to 5 MB as-is from memory through the new `/f/<code>` route (no transcoder, immediate start), plays them above every other source (`SA_SOURCE_SOUND`) and then resumes what the player was hearing: channels and radios continue live and interrupted transcoded personal streams resume where they were cut.
- **Playlist Continues After Out-of-List Tracks**:
  - In channel playlist mode, a track started with `SA_PlayChannelAudioStream` (such as a live radio played over the list) now continues into the playlist when it ends, is skipped or fails, starting after the item that was playing before it (or from the first item); previously the channel stopped. `LOOP_TRACK` repeats the out-of-list track and `LOOP_QUEUE` wraps past the last item.
- **Large Channel Queues**:
  - New `SA_FindAudioStreamChannelQueue(channelid, item[], start_index)` finds a URL in a channel queue inside the plugin and returns its index (or `-1`), so scripts can check or highlight queued tracks with one call instead of reading every entry.
  - Playlist imports allow more time for big lists (`60s` up to 200 items plus `10s` per further 100 items, `140s` at the 1000-item maximum).
- **Lower Prefetch Memory**:
  - `performance.max_prefetch_mb` now defaults to `8` (was `16`): a typical YouTube track still downloads whole, while the worst case for many simultaneous large files is halved.
  - Local music library files no longer load up to `max_prefetch_mb` into RAM; they are read from disk through a fixed buffer of at most `1 MB`.
- **Demo Filterscript Updated to 2.2.0/2.3.0 Features (`FS_SampAudioStream_Demo.pwn`)**:
  - Added a Music Library menu (refresh, folders, tracks, private/global/channel playback and whole-folder import via `library://`), channel playlist mode (toggle, highlighted current item, play any item), a sound effect player, an on-screen stream text toggle (`stream_text`), a persistent/temporary step in channel creation and the `SA_SOURCE_SOUND` label.
  - Fixed the dialog range check that ignored the live radio text, global live text and queue item dialogs.
  - The channel queue, library folder and library track lists are paged (only the visible page is read), queued tracks are marked through `SA_FindAudioStreamChannelQueue`, whole-folder imports request up to 1000 items.
  - Compiles without warnings: the large dialog buffers are `static` (estimated stack use drops from about 26 KB to 10 KB, inside the default 16 KB) and `<open.mp>` is included directly when available, falling back to `<a_samp>` on legacy SA-MP toolchains.

### 2.2.0 — 20/11/2026
- **Cleaner On-Screen Text & Preserved Apostrophes**:
  - Single-player and global sessions no longer emit an HTTP `icy-name:` header (preventing duplicated station/title text in the client); synchronized channels continue sending `icy-name:` as the channel name.
  - Inline `StreamTitle` preserves apostrophes (`'` is no longer stripped; only `\r`, `\n`, `\0`, and `';` sequences are sanitized) and formats live radio stream updates as `"<song> - <station>"` when a station name is available and not already included.
- **Short Endpoint URLs (`/s/` & `/c/`)**:
  - Replaced legacy 32-hex `/stream/<token>` and `/channel/ch_<token>` routes with compact 10-character alphanumeric CSPRNG codes under `/s/<code>` (with optional `/<version>` when options update and `?resume=<offset>`) and `/c/<code>`.
- **Channel Playlist Mode**:
  - Added non-destructive channel playlist mode (`SA_SetAudioStreamChannelPlaylist`, `SA_IsAudioStreamChannelPlaylist`, `SA_GetAudioStreamChannelQueuePos`, `SA_PlayAudioStreamChannelQueue`) with persisted mode/position, loop-aware wraparound, pre-resolution of the next track, and support for out-of-list `SA_PlayChannelAudioStream(url)` overrides without mutating the list.
- **Local Music Library (`audio.music_dir` & `library://`)**:
  - Added on-demand scanning of 1-level subfolders and loose root files in `audio.music_dir` (`"scriptfiles/SampAudioStream/music"`, configurable), exposed via `SA_RefreshAudioLibrary`, `SA_GetAudioLibraryFolderCount`, `SA_GetAudioLibraryFolder`, and `SA_GetAudioLibraryTrack`, and playable/importable across all stream and channel natives using `library://<folder>/<file>`, `library:///<file>`, `library://<folder>`, or `library://` with strict path containment and transcoded finite playback.
- **Direct File Titles & Optional On-Screen Stream Text (`bool:stream_text = true`)**:
  - Direct audio files now report their file name (from the URL path) as the track title instead of `"Direct Audio Stream"`; live radios with a file-like link still switch to their `icy-name` when available.
  - `SA_PlayAudioStreamForPlayer`, `SA_PlayAudioStream` and hooked `PlayAudioStreamForPlayer` gained a trailing `bool:stream_text = true` parameter; `false` hides the on-screen stream text for server-processed playback (useful for short sound effects).
- **Live Radio Station Names (`icy-name`)**:
  - Direct live radios now report the station's `icy-name` as the track title (instead of `"Direct Audio Stream"` / `"Radio Stream"`) once it is known from the link probe or the first ICY poll.
- **Per-Channel Persistence**:
  - `SA_CreateAudioStreamChannel` gained a trailing `bool:persistent = true` parameter. Persistent channels are saved and restored as before; non-persistent channels live only in memory, are never written to disk, and are destroyed on GMX. The global `channels.persist_channels` option was removed (old config files keep loading; the key is ignored).
- **Single-Track Playlist Link Handling**:
  - Playlist-only YouTube links passed to single-track playback (`SA_PlayAudioStreamForPlayer`, `SA_PlayAudioStream`, hooked `PlayAudioStreamForPlayer`, channel tracks) now resolve only their first entry instead of extracting the whole playlist.
- **Automatic HTTP Connection Limits (`network.max_http_connections` removed)**:
  - The total number of simultaneous HTTP audio connections is now derived from the server's player slots (`player slots × 2 + 64`, minimum `128`, up to `2064`), read from `maxplayers` (SA-MP `server.cfg`) or `max_players` (open.mp `config.json`). Existing config files that still contain `network.max_http_connections` keep loading without warnings; the key is simply ignored.
  - On Linux, the plugin now raises the process open file descriptor soft limit (`RLIMIT_NOFILE`) by itself, only up to what the connection limit needs, and warns only when the system hard limit is too low.
  - The startup listening log now shows the computed limit and player slots, and the total connection limit warning no longer points to a config key.

### 2.1.0 — 19/11/2026
- **Live Internet Radio Text & Script Overrides (`73 SA_*` Natives, `19` Callbacks)**:
  - Added periodic ICY `StreamTitle` polling (`audio.live_title_poll_seconds`, default `30s`, `0` to disable or `10..300s`, capped at 2 concurrent `64 KB` probes) for direct Shoutcast/Icecast radio streams (including extension mounts like `.mp3`), while permanently skipping finite files (`Content-Length`), HLS playlists, and `yt-dlp` extractors.
  - Added `OnAudioStreamLiveTitleChange(playerid, streamid, const title[])` and `OnAudioStreamChannelLiveTitleChange(channelid, const title[])`, plus `SA_GetAudioStreamLiveTitle`, `SA_SetAudioStreamLiveTitle`, `SA_GetAudioStreamChannelLiveTitle`, and `SA_SetAudioStreamChannelLiveTitle` to read, filter, or customize outgoing HUD radio text separately from channel names and track metadata without re-firing callbacks.
- **Queue Display Labels, Item Moving & One-Time Shuffle**:
  - Added optional `label[]` support to `SA_QueueChannelAudioStream` and `SA_InsertAudioStreamChannelQueue` plus automatic entry-title labeling for `SA_QueueChannelAudioStreamPlaylist`, persisted across restarts/loops and readable with `SA_GetAudioStreamChannelQueueLabel`.
  - Added `SA_ShuffleAudioStreamChannelQueue(channelid)` and `SA_MoveAudioStreamChannelQueue(channelid, from_index, to_index)` (preserving raw UTF-8/Pawn labels losslessly and pre-resolving queue index `0` when changed).
- **Audio Normalization, Client No-Connect Feedback & Playlist Error Clarity**:
  - Added optional sliding-RMS AGC loudness normalization (`audio.normalize_volume`, default `false`) with peak limiting for server-transcoded/proxied streams and channels.
  - Added `OnPlayerAudioStreamNoConnect` handling/notifications and improved `OnAudioStreamChannelPlaylistQueued` error reporting when queues or concurrent transcoder limits block playback.
- **Interactive Demo Filterscript Enhancements (`FS_SampAudioStream_Demo.pwn`)**:
  - Added live radio text announcements (`Now playing...`), live text inspection/editing dialogs, queue item action submenu (`Move to Top`, `Move Up`, `Move Down`, `Remove`), listener majority skip voting (`Vote to Skip Track`), and per-channel in-memory previous track history (`Previous Track`).

### 2.0.0 — 18/11/2026
- **Breaking API & Storage Standardization (`AudioStream` Naming + `scriptfiles/SampAudioStream/`)**:
  - Standardized all Pawn natives and callbacks to consistent `AudioStream` / `ChannelAudioStream` naming (`SA_SetAudioStreamVolume`, `SA_SearchAudioStream`, `SA_CancelAudioStreamSearch`, `SA_CreateAudioStreamChannel`, `SA_DestroyAudioStreamChannel`, `SA_PlayChannelAudioStream`, `SA_QueueChannelAudioStream`, `SA_SkipChannelAudioStream`, `SA_StopChannelAudioStream`, `SA_PauseChannelAudioStream`, `SA_SetChannelAudioStreamVolume`, `SA_JoinAudioStreamChannel`, `SA_LeaveAudioStreamChannel`, `SA_IsPlayerInAudioStreamChannel`, `SA_GetPlayerAudioStreamChannel`, `SA_GetPlayerAudioStreamID`, `SA_GetAudioStreamInfo`, `OnAudioStreamSearchResults`, and `OnAudioStreamSearchResultItem`).
  - Uses `scriptfiles/SampAudioStream/` as the default runtime directory for binaries, extractor caches, configuration, and persisted channels.
  - Added background Deno `v2.9.8` provisioning (`extractor.js_runtime`: `"auto"` / `"deno"` / `"quickjs"`) making Deno the preferred JS challenge runtime with `quickjs-ng` as automatic fallback, plus single automatic extractor re-resolution and debug diagnostics on HTTP 403/410 media errors.
- **Complete Synchronized Channel Management**:
  - Added optional creator tracking (`creator_playerid`, storing creator name at creation time + `SA_SetAudioStreamChannelCreator`), channel passwords (`SA_SetAudioStreamChannelPass`, `SA_CheckAudioStreamChannelPass`, password check in `SA_JoinAudioStreamChannel`), channel destruction policies (`SA_CHANNEL_DESTROY_MANUAL`, `SA_CHANNEL_DESTROY_ON_DISCONNECT`, `SA_CHANNEL_DESTROY_ON_TIMEOUT` whose countdown resets/stays paused whenever the creator is online; `SA_SetAudioStreamChannelDestroy`, `SA_GetAudioStreamChannelDestroy`, `OnAudioStreamChannelDestroyed`), and full introspection/queue natives (`SA_GetAudioStreamChannelCount`, `SA_GetAudioStreamChannelID`, `SA_GetAudioStreamChannelInfo`, `SA_GetAudioStreamChannelTrack`, `SA_GetAudioStreamChannelQueue`, `SA_ClearAudioStreamChannelQueue`).
  - Added channel track lifecycle callbacks (`OnAudioStreamChannelTrackStart`, `OnAudioStreamChannelQueueEnd`, `OnAudioStreamChannelError`) and persistence restore callback (`OnAudioStreamChannelRestored`).
  - Added configurable channel and queue capacity limits (`channels.max_channels`, `channels.max_queue_per_channel`).
  - Added spatial 3D channel positioning and entity attachment (`SA_SetAudioStreamChannelPos`, `SA_ClearAudioStreamChannelPos`, `SA_AttachAudioStreamChannelToPlayer`, `SA_AttachAudioStreamChannelToVehicle`), with attached sources playing without distance attenuation.
  - Added channel queue editing (`SA_InsertAudioStreamChannelQueue`, `SA_RemoveAudioStreamChannelQueue`) and loop modes (`SA_SetAudioStreamChannelLoop`, `SA_GetAudioStreamChannelLoop` supporting `OFF`/`TRACK`/`QUEUE`).
  - Added channel elapsed playback query (`SA_GetAudioStreamChannelElapsed`), indexed listener lookup (`SA_GetAudioStreamChannelListener`), and channel renaming (`SA_SetAudioStreamChannelName`).
  - Added atomic JSON channel persistence across restarts and GMX (`channels.persist_channels`, `channels.channel_restore_grace_seconds`).
- **Dynamic Range, Position, Search & Encoding Control**:
  - Added `SA_SetPlayerAudioStreamDistance`, `SA_SetAudioStreamDistance`, `SA_SetPlayerAudioStreamPos`, and `SA_SetAudioStreamPos` with immediate spatial listener evaluation and MP3-frame-aligned playback resumption (`?resume=`) for transcoded streams (avoiding mid-frame glitches), plus clean parameter re-dispatch for passthrough streams.
  - Enhanced `SA_AttachAudioStreamToPlayer` and `SA_AttachAudioStreamToVehicle` to immediately fetch the target entity's current position (plus `worldid`/`interiorid` for players), enforce `usepos = true` automatically, and refresh active playback/listeners even when started with `usepos = false`.
  - Added bidirectional `cp1252` ↔ UTF-8 text conversion for channel names, URLs/queries, queue items, and track metadata, plus error reporting (`error_code`, `error_message[]`, and `SA_ERR_SEARCH_FAILED`) in `OnAudioStreamSearchResults`.
- **Processing Callback & Per-Call Direct-File Transcoding**:
  - Added `OnAudioStreamProcessing(playerid, streamid, const url[], bool:from_cache)` alongside the `bool:notify_processing = true` parameter on `SA_PlayAudioStreamForPlayer`, `SA_PlayAudioStream`, and the `PlayAudioStreamForPlayer` hook.
  - Added `bool:process_direct_audio_files = false` to `SA_PlayAudioStreamForPlayer`, `SA_PlayAudioStream`, and `PlayAudioStreamForPlayer` so direct music file links (`.mp3`, `.ogg`, `.wav`, `.flac`, `.aac`, `.m4a`, `.opus`) can be selectively transcoded for full pause, volume, distance, and `OnAudioStreamFinished` support while keeping live radio streams and `.pls`/`.m3u` playlists in zero-slot passthrough.
- **Automatic Direct HTTP/HTTPS Passthrough, Cache Pruning & Lifecycle Reliability**:
  - Enabled automatic passthrough detection for `https://` native direct-audio URLs and probed `audio/*` radios (preserving `SourceType::DirectAudio` across `MetadataCache` hits) while always transcoding platform URLs, `.m3u8` (HLS) playlists, and `.m4a`/`.opus` containers.
  - Added automatic age-based `yt-dlp-cache/youtube-sigfuncs` pruning (`extractor.yt_dlp_cache_max_age_days`, default `7` days, `0` = off, plus internal `64 MB` cap protecting `< 1h` files) at startup and asynchronously during idle maintenance ticks, keeping `challenge-solver` scripts and other subdirs untouched.
  - Added automatic creator reconnection & rename tracking across `OnPlayerConnect`, `SetPlayerName` (AMX hook on SA-MP; `PlayerChangeEventHandler` on open.mp), and disconnect snapshot so `SA_CHANNEL_DESTROY_ON_TIMEOUT` resets/pauses reliably when returning; dispatched `OnAudioStreamChannelDestroyed` asynchronously on the next tick; enforced creator requirement for automatic channel destroy policies; grouped startup extractor/public-IP readiness logs with the banner (<= `1.5s`); and packaged both `.pwn` and compiled `-d0` `.amx` demo filterscripts under `filterscripts/`.
  - Fixed Pawn `INVALID_PLAYER_ID` callback mapping (`-1` -> `65535` across all callbacks including global streams and channel errors) and fixed `HttpStreamingServer::Stop()` partial-bind cleanup hangs when an explicit port is already in use.
  - Added `available_at` respect (non-blocking `Tick()` deferral + watchdog exclusion) alongside `OnAudioStreamWaiting(playerid, streamid, wait_ms)` and `OnAudioStreamChannelTrackWaiting(channelid, wait_ms)` callbacks to notify scripts when platform playback waits for media availability.
  - Renamed the plugin/component binaries and Pawn include to `SampAudioStream.dll` / `SampAudioStream.so` and `SampAudioStream.inc`.
  - Added automatic YouTube anti-bot cookie fallback (`scriptfiles/SampAudioStream/cookies.txt` + browser discovery controlled by `extractor.cookies_from_browser`, Firefox-first then Chromium family) and `SA_ERR_AUTH_REQUIRED` (`10`), with step-by-step instructions in [`docs/youtube-cookies.md`](docs/youtube-cookies.md).
- **Extended Stream Controls, Channel Persistence, Seeking & Diagnostics (`66 SA_*` Natives, 16 Callbacks)**:
  - Standardized diagnostics and queue-item naming (`SA_RemoveAudioStreamChannelQueue`, `SA_InsertAudioStreamChannelQueue`, `SA_IsAudioStreamExtractorReady`, `SA_GetAudioStreamHttpPort`).
  - Added per-player muting (`SA_SetPlayerAudioStreamMuted`, `SA_IsPlayerAudioStreamMuted`), active source inspection and change notifications (`SA_GetPlayerAudioStreamSource`, `OnPlayerAudioStreamSourceChange`), global/personal stream pause (`SA_PauseAudioStream`), active stream listing/metrics (`SA_GetAudioStreamCount`, `SA_GetAudioStreamID`, `SA_GetAudioStreamOwner`, `SA_GetAudioStreamElapsed`, `SA_GetAudioStreamURL`, `SA_GetAudioStreamStats`), channel playlist importing (`SA_QueueChannelAudioStreamPlaylist`, `OnAudioStreamChannelPlaylistQueued`), and transcoded track seeking (`SA_SeekAudioStream`, `SA_SeekChannelAudioStream`).

### 1.1.0 — 17/11/2026
- **Live HLS & MPEG-TS Overhaul**:
  - Sequence-based HLS live tracking (`#EXT-X-MEDIA-SEQUENCE`) starting at the live edge (last 3 segments) to play at live time without repeating DVR segments (> 64 entries) or rotating-token URLs, while keeping full playback from index 0 for VOD (`#EXT-X-ENDLIST`).
  - Tolerates isolated failing live segments (1 immediate retry, then skip with throttled `Warn` logs) while failing cleanly on sustained outages (3 consecutive failures or 15s without success), and finishes cleanly as normal EOF after 30s on stalled error-free live playlists.
  - Ignores transient stale CDN edge playlists without repeating audio, handles `#EXT-X-DISCONTINUITY` / `#EXT-X-DISCONTINUITY-SEQUENCE` sequentially without skipping or replaying segments, and resets MPEG-TS / FDK-AAC decoder state cleanly on mid-stream PAT/PMT/PID/codec changes.
- **Security & Container Hardening**:
  - Added SSRF protection blocking loopback, private LAN, link-local/cloud metadata, CGNAT, multicast, IPv6 local targets, and self-loopback requests to the plugin's own HTTP server across requests and HTTP redirects (plus Linux `CURLOPT_OPENSOCKETFUNCTION` peer validation), configurable via `network.allow_private_network_urls`.
  - Hardened WebM/EBML, MP4/M4A, FLAC, Ogg, WAV, and MPEG-TS parsers against malformed headers, non-faststart MP4 layouts, integer overflows, and unbounded allocations; stopped misclassifying early decoder/container failures as network interruptions.
- **Streaming, Concurrency & Playback Reliability**:
  - Added HTTP `Range`-resume recovery on interrupted finite downloads, bounded HTTP slow-writer disconnects, ring-buffer track generation isolation, and deterministic EOF drain cleanup without stale playback callbacks.
  - Preserved pause states across pre-ready extraction and synchronized radio channel transitions, and enforced configurable arbitration (`audio.player_priority_order`).
- **Configuration, Pawn Bridge & Runtime Stability**:
  - Added `audio.transcoder_burst_ms`, `performance.max_concurrent_transcoders`, `network.allow_private_network_urls`, `audio.player_priority_order`, and `scripting.pawn_text_encoding` (`utf8` / `cp1252`), with strict validation/clamping and `server.cfg` port/bind detection on SA-MP.
  - Added single-instance runtime guard (`RuntimeInstanceGuard`), `SA_Internal_PlayerDisconnect` ALS hook, full native parameter forwarding across AMX/open.mp, and require-before-include compiler guard in `sampaudiostream.inc`.
- **Build, Linux x86 Compatibility & Release Pipeline**:
  - Updated Linux 32-bit CI builds to `debian:bullseye` (`cmake/linux-x86.cmake`) verifying `glibc <= 2.31`, static `libstdc++`/`libgcc`, strict 7-symbol exports (`exports.map`), static MSVC `/MT` verification on Windows, and streamlined release archives.

### 1.0.0 — 14/11/2026
- Initial public release of **SampAudioStream**:
  - **Unified Dual-Runtime Binary**: Exports both open.mp Native Component (`ComponentEntryPoint`) and legacy SA-MP Plugin (`Supports`, `Load`, `Unload`, `AmxLoad`, `AmxUnload`, `ProcessTick`) across Windows and Linux (`32-bit x86`).
  - **Zero Manual Host Dependencies**:
    - Statically linked MSVC runtime (`/MT`) on Windows and static `libgcc`/`libstdc++` with strict symbol version script (`exports.map`) on Linux.
    - Embedded static C++ audio codecs (`libopus`, `libogg`, `fdk-aac`, `mp3lame_static`, `dr_libs`, `stb_vorbis`) eliminating any external `ffmpeg` requirement.
    - Self-managed asynchronous provisioning of `yt-dlp` and `quickjs-ng` (`qjs`) into `scriptfiles/SampAudioStream/bin/`.
  - **Broad Media & Live Stream Support**:
    - Plays YouTube videos & lives, SoundCloud, Twitch, Kick, Vimeo, TikTok, HLS (`.m3u8` master & live playlists with built-in MPEG-TS demuxer), WebM/Matroska, MP4/M4A, Ogg, WAV, FLAC, ADTS, MP3, `.pls`/`.m3u`, and Shoutcast/Icecast HTTP radios.
  - **Transparent Native Hooking + Rich `SA_*` API**:
    - Hooks `PlayAudioStreamForPlayer` and `StopAudioStreamForPlayer` (both ALS in `sampaudiostream.inc` and AMX native table patching in C++ across SA-MP and open.mp).
    - Adds `worldid`, `interiorid`, and `volume` (`0.0`–`200.0`) controls.
    - Global `SA_PlayAudioStream` with `1x` real-time pacing on finite tracks so players entering the radius hear the current timestamp, while live broadcasts stream directly in real time.
    - Dynamic 3D tracking via `SA_AttachAudioStreamToPlayer` and `SA_AttachAudioStreamToVehicle`.
  - **Asynchronous Search & Synced Radio Channels**:
    - Non-blocking `SA_SearchAudioStream` returning metadata items via `OnAudioStreamSearchResultItem` and `OnAudioStreamSearchResults`.
    - Shared multi-player channels (`SA_CreateAudioStreamChannel`, `SA_PlayChannelAudioStream`, `SA_QueueChannelAudioStream`, `SA_SkipChannelAudioStream`, `SA_JoinAudioStreamChannel`) with real-time synchronized HTTP endpoints.
  - **Bounded Memory & Caching**:
    - In-memory LRU+TTL cache for extracted track metadata (`3600s` default) and search results (`900s` default), plus ~30s circular ring buffers (~480 KB at 128 kbps, min 256 KB) freed immediately on completion or stop.

</details>

---

## Author & Credits

* [@Walter-Correa](https://github.com/Walter-Correa) - Concept and development of **SampAudioStream**, with the assistance of **Artificial Intelligence**.

---

## License

This project is licensed under the **Mozilla Public License 2.0 (MPL-2.0)**. See the [LICENSE](LICENSE) file for complete legal terms.
