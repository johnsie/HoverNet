# Ghosts: racing your own best run

When you set a new personal best finish on a track (and lap count), the game also keeps **the path you drove** as a ghost. In your next race on
the same track and lap count the ghost is drawn beside you, so you race your own best time. It is on by default; **Settings, "Show my best run as
a ghost"** switches it off (a new best is still saved).

- **Local, desktop and browser alike.** The ghost is a small file (`ghost_<track>_<laps>.bin`, about 20 bytes per 48 ms of racing, 40 KB for a
  two-minute run) in the same per-user settings folder as the personal bests (`~/.config/hovernet`, `%APPDATA%\HoverNet`; the browser keeps it in
  IndexedDB with the other settings). Nothing is sent anywhere. Delete the file to forget the ghost.
- **The gap on the HUD.** While the ghost is shown, the status line adds `Ghost +1.2s` (you are behind it) or `Ghost -0.4s` (ahead). It is
  the difference between now and the race time at which the ghost passed the place you are at, taken from the part of its run within 15 seconds
  of now so a track that crosses itself does not match the wrong visit (`GhostRun::GapMs`). It is left out when you are more than about 12 m
  from the ghost's line or in another room, and when the ghost has finished.
- **Only drawn.** The ghost is not a craft in the race: it cannot hit anything or be hit, does not change the state hash, and is not sent to
  a server, so it works the same in a local race and a race on a HoverNet server. It is drawn with the craft of the room it is in, so walls hide
  it like any other craft. It uses the same craft model as yours in another colour, and disappears a second after it finishes.
- **One ghost per track and lap count**, replaced only by a faster finish. A race you quit does not save one.
- **Format** (`GhostRun.h`): `HNGHOST1`, laps, finish time, track name, then samples (time, position, orientation, room) at most every 48 ms;
  the game draws between two samples. A file that is truncated, oversized (limits in the header) or whose times do not increase is ignored.

Tests: `HoverNetGhostRun` (the format, interpolation, damaged files, file names) and `HoverNetGhost` (`scripts/test-ghost.sh`: the real client
saves a ghost on a new best, shows it in the next race, does not replace it with a slower run, hides it when the setting is off).

Not yet: a ghost taken from a server replay or a friend's run, several ghosts, and a ghost in the web client's
real-browser test (it builds and shares the code; the headless browser test does not finish a race).

## Racing against a saved race

**Watch a Replay** (on the main menu; the Leaderboards rows too) puts a **RACE** button beside **WATCH** on every replay (My races, Server replays, and each leaderboard row). RACE starts an
ordinary local race on that replay's track, lap count and weapons setting in which **every player of the saved race is a ghost** (the same drawn-only craft as your own best-run ghost).
Nothing is asked about whose craft to follow.

- **How the ghosts are made.** The replay is run once through the headless race with its recorded inputs (`BuildReplayGhosts`, `ReplayGhosts.cpp`), which gives each player's position, heading
  and room every 48 ms from the start of the countdown to their finish. The new race is not influenced by it: the ghosts are not in the level, cannot hit or be hit, do not change the state hash and
  are not sent anywhere, so racing a replay changes no replay or simulation rule (no rules version bump).
- **Where you start.** On the first grid place the replay's players do not use (the same place as the first of them if the track has no more).
- **The results card** counts the saved race's players in the field: you are ahead of a ghost only if you finished with a better time (a ghost that never finished is behind), so "Position 2 / 3" means one ghost beat you. The button says RACE THE REPLAY AGAIN (same ghosts, same grid place). XP and the profile still count the race itself, not the ghosts.
- **The HUD** shows `Ghost +1.2s` / `Ghost -0.4s`: your gap to the replay's winner.
- **Restart (F5) keeps the ghosts**; going back to the main menu, or choosing another race, drops them. They are never shown in an online race or a replay.
- A replay recorded under other rules or on a different version of the track is refused with a message, as when watching.
- Test: `HoverNetReplayGhostsTest` (run from the repository root) checks every ghost sample equals the headless race's craft at that time; `HOVERNET_TEST_GHOST=1` prints
  `GHOSTTEST field N of M ghosts shown`.
