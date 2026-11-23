# Putting online racing first (2.3.86)

The main menu and the results card now lead to online racing, and online racing has reasons and a way to work when the server is quiet. Offline play stays (the tutorial,
practice and learning a track are offline) as the smaller door.

## RACE NOW

- **Main menu (modern menus):** the big button is **RACE NOW**; the offline door is **PRACTICE OFFLINE** (it opens the race screen). The Continue card is gone.
- **What RACE NOW does:** it opens the online screen, joins the best open race (one that has not started, has seats and someone in it; the evening race's track first
  while it is live), or hosts one on the **track of the day**. Everybody who hosts uses the same track, so the people who arrive meet. The host's race starts by itself
  **15 seconds after the first other player arrives** (at once with eight players); the host can still press Start Race earlier.
- **Nobody comes:** after **30 seconds** alone the screen is left and a **practice race** starts: the players of the newest saved race (see
  [ghosts.md](ghosts.md)) become ghosts, or with no saved race a plain practice race on the track of the day. It says so, and it counts as practice (half XP, no league).
- The main menu's big button only opens the lobby (it does not auto-join); the lobby has no RACE NOW button. The results card's RACE NOW / RACE ONLINE still runs the flow above.
- Hooks for tests: `HOVERNET_TEST_RACENOW=1` (start in Race now), `_TRACK`, `_START_MS`, `_GIVEUP_MS`. Test: `scripts/test-race-now.sh`.

## The evening race

Every day at **19:00 UTC** a public race is announced under the big button ("Evening race at 19:00 UTC: The River, in 3 h 12 min"; green and "live now" for the thirty
minutes after). The track is chosen by the date from five official tracks that ship with every version (`RaceEvents.h`, test `HoverNetRaceEvents`). Nothing is scheduled on
the server: during the window RACE NOW prefers a race on that track, and a host picks it, so players who come at that time find each other.

## Goals and XP

- **Offline races earn half the XP** (the achievements are not halved); online races add the +50 online bonus. Races against saved races' ghosts are offline.
- **Online goals** (main menu, under the evening race; `Profile.h`): finish a race online today (+100 XP), finish five this week (+300), win one this week (+200). Weeks start
  on Monday, UTC. Each pays once per day or week; the results card's XP line says so. Progress is kept in the profile on this device and counts only races on a server.
- The existing **Globe** decal is the online-only unlock (finish a race online). New decals or patterns would change the craft design format, so none were added.

## The results card

After an offline race the first button is **RACE ONLINE**, after an online race **RACE NOW**; both go straight into RACE NOW (RACE AGAIN and the lobby step back).
The tutorial's card has neither.

## Not done

- **Rematch with the same players** and **your place this week on the main menu** (they need the server to hold a group together, or a connection from the main menu).
- A server-held evening race: today the evening race is a meeting time and a track, not a race the server starts.
- The web build and Windows were not run with these changes.
