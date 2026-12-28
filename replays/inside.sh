#!/usr/bin/env bash
# Only called from run.py, in a new PID namespace on an Xvfb desktop.
set -euo pipefail
test "$HOME" = /tmp/isd-home
test "$WINEPREFIX" = /tmp/isd-home/wine
test ! -e /dev/snd
test ! -e /home
sha256sum -c /work/checks
mkdir -p "$WINEPREFIX"
export ALSA_CONFIG_PATH=/tmp/alsa-null.conf
printf 'pcm.!default { type null }\n' > "$ALSA_CONFIG_PATH"
wineserver -p120
trap 'wineserver -k || true' EXIT
wineboot -u

if [[ "$TEST" == seed ]]; then
    test ! -e IllusionScore.stg
    wine Illusion.exe > /work/game.log 2>&1 &
    pid=$!
    window 3400 z Right z 250 Shift_L 900 F12
    wait "$pid"
    test "$(stat -c %s IllusionScore.stg)" = 5338
    exit 0
fi

sample > /work/game.log 2>&1 &
pid=$!
window 2250
touch /work/arm
# From the bottom, the Replay row is always five steps away.
# A fresh save skips Extra if moving down from Start.
window 210 Up Up Up Up Up z 450 z 450
case "$RATE" in
    20) key=Control_R ;;
    4) key=Control_L ;;
    1) key='' ;;
    *) exit 2 ;;
esac

if [[ -n "$key" && "$LATE" = 0 ]]; then
    if [[ "$RETRY" = 1 ]]; then
        window z 1040 +"$key" 80 BackSpace
    else
        window +"$key" 150 z
    fi
else
    window z 730
    if [[ "$RETRY" = 1 ]]; then window 350 BackSpace 940; fi
    if [[ -n "$key" ]]; then window +"$key"; fi
fi

for ((i=0; i < 40; ++i)); do
    if [[ -e /work/started ]]; then break; fi
    kill -0 "$pid"
    sleep 0.5
done
if [[ ! -e /work/started ]]; then
    echo "Playback did not start." >&2
    window F12
    exit 1
fi
for ((i=0; i < 3600 / RATE + 260; ++i)); do
    if [[ -f /work/finished ]]; then break; fi
    if ! kill -0 "$pid" 2>/dev/null; then break; fi
    sleep 0.5
done
window -Control_R -Control_L 420 F12
wait "$pid"
test -f /work/finished
