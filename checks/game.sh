#!/usr/bin/env bash
# This script runs only under the disposable Bubblewrap and Xvfb set up by smoke.py.
set -eu
test "$HOME" = /tmp/isd-home
test "$WINEPREFIX" = /tmp/isd-home/wine
test ! -e /dev/snd
test ! -e /home
test ! -e /game/IllusionScore.stg
mkdir -p "$WINEPREFIX"
export ALSA_CONFIG_PATH=/tmp/alsa-null.conf
printf 'pcm.!default { type null }\n' > "$ALSA_CONFIG_PATH"
wineserver -p120
trap 'wineserver -k || true' EXIT
wineboot -u
wine Illusion.exe > /tmp/first.log 2>&1 &
pid=$!
window 3400 @name z Right z 250 @input Shift_L 850 @title z 700 @difficulty z 900 @pilot z 3900 @play 1600 @stage F12
wait "$pid"
test -f IllusionScore.stg
cp IllusionScore.stg /tmp/first-save
wine Illusion.exe > /tmp/second.log 2>&1 &
pid=$!
window 3400 @reopen F12
wait "$pid"
cmp IllusionScore.stg /tmp/first-save
echo 'Both launches exited normally.'
