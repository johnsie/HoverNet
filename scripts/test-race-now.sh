#!/usr/bin/env bash
# RACE NOW against a real HoverNet server (docs/online-push.md): with nobody else there the client hosts a race, waits, gives up and starts a practice race; with a second
# player arriving (a bot) it starts the race by itself after a short delay and the race runs and verifies.
#   scripts/test-race-now.sh build/HoverNetAuthServer build/HoverNetAuthBot build/HoverNetGame2Player
set -uo pipefail
server="${1:?usage: $0 <server> <bot> <client>}"; bot="${2:?}"; client="${3:?}"
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
dir="$(mktemp -d)"; trap 'kill $(jobs -p) 2>/dev/null; rm -rf "$dir"' EXIT
export HOME="$dir/home"; mkdir -p "$HOME"
fail=0
start_server() {
  "$server" --lobby --port 0 --limit-ticks 500 --start-delay-ms 500 > "$dir/server.txt" 2>&1 &
  for _ in $(seq 1 100); do grep -q "listening on" "$dir/server.txt" 2>/dev/null && break; sleep 0.1; done
  port=$(sed -n 's/.*listening on [0-9.]*:\([0-9]*\),.*/\1/p' "$dir/server.txt" | head -1)
  [ -n "$port" ] || { echo "FAIL: the server did not start"; cat "$dir/server.txt"; exit 1; }
}
# 1. Nobody else: the client hosts, waits, gives up, and a practice race starts.
start_server
HOVERNET_TEST_MENU=authserver HOVERNET_TEST_MENU_FORCE=1 HOVERNET_TEST_AUTH_SERVER="127.0.0.1:$port" HOVERNET_TEST_RACENOW=1 HOVERNET_TEST_RACENOW_TRACK=ClassicH HOVERNET_TEST_RACENOW_GIVEUP_MS=3000 \
  timeout -s KILL 90 "$client" --play --frames 100000 > "$dir/alone.txt" 2>&1 &
cpid=$!
for _ in $(seq 1 600); do grep -q "RACENOWTEST practice" "$dir/alone.txt" 2>/dev/null && break; sleep 0.1; done
pkill -KILL -P "$cpid" 2>/dev/null; kill -KILL "$cpid" 2>/dev/null; wait "$cpid" 2>/dev/null
if grep -q "RACENOWTEST hosting ClassicH" "$dir/alone.txt" && grep -q "RACENOWTEST giving up" "$dir/alone.txt" && grep -q "RACENOWTEST practice" "$dir/alone.txt"; then echo "ok   with nobody else online RACE NOW hosts, waits, gives up and starts a practice race"; else echo "FAIL: alone: $(grep -a RACENOWTEST "$dir/alone.txt" | tr '\n' '|')"; tail -3 "$dir/alone.txt"; fail=1; fi
kill $(jobs -p) 2>/dev/null; sleep 0.5
# 2. A second player arrives: the race starts by itself, runs and verifies. (The test bot rebuilds its own simulation when the server resends the HelloAck for a race that starts
#    with fewer players than seats and reports DIVERGED on it; the client verifies every tick, so this checks the client and that the bot got the result. With two seats the bot agrees too.)
start_server
HOVERNET_TEST_MENU=authserver HOVERNET_TEST_MENU_FORCE=1 HOVERNET_TEST_AUTH_SERVER="127.0.0.1:$port" HOVERNET_TEST_RACENOW=1 HOVERNET_TEST_RACENOW_TRACK=ClassicH HOVERNET_TEST_RACENOW_START_MS=1500 HOVERNET_TEST_RACENOW_GIVEUP_MS=60000 \
  timeout -s KILL 150 "$client" --auth-verify --auth-script --frames 100000 > "$dir/pair.txt" 2>&1 &
cpid=$!
for _ in $(seq 1 300); do grep -q "RACENOWTEST hosting ClassicH" "$dir/pair.txt" 2>/dev/null && break; sleep 0.1; done
"$bot" --port "$port" --name Joiner --join-race ClassicH --track ClassicH > "$dir/bot.txt" 2>&1 &
wait "$cpid"; status=$?
if [ $status -eq 0 ] && grep -q "RACENOWTEST starting with 2 players" "$dir/pair.txt" && grep -q "auth client: [1-9][0-9]* ticks verified, 0 tick failures" "$dir/pair.txt" && grep -q "result received" "$dir/bot.txt"; then echo "ok   a second player joined, the race (8 seats, 2 players) started by itself, ran and verified on the client, and the result reached both"; else echo "FAIL: pair (status $status): $(grep -a RACENOWTEST "$dir/pair.txt" | tr '\n' '|')"; tail -3 "$dir/pair.txt"; tail -2 "$dir/bot.txt"; fail=1; fi
[ $fail -eq 0 ] && echo "race now: hosting, the wait, the give-up and the by-itself start all work"
exit $fail
