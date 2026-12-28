#!/bin/bash
#
# Check that the examples compile. Used by the GitHub workflow, and usable locally.
#
#   build-examples.sh pio <platform> <chip> [<example> ...]
#   build-examples.sh arduino <chip> [<example> ...]
#
# <platform> is a PlatformIO platform, such as espressif32@9.0.0; arduino uses
# arduino-cli with whatever ESP32 core is installed. <chip> is esp32 or esp32c3.
# Without examples, all of them are built. Work files go to tmp/.

set -e -u -o pipefail

usage() {
  sed -n '3,10p' "$0" | sed 's/^# \{0,1\}//' >&2
  exit 2
}

REPODIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
TEMPLATE="$REPODIR/extras/ci/templates/example-project"

BACKEND="${1:-}"
case "$BACKEND" in
  pio)
    [ $# -ge 3 ] || usage
    export HTTPS_CI_PLATFORM="$2"
    CHIP="$3"
    shift 3
    WORKDIR="$REPODIR/tmp/pio-$(echo "$HTTPS_CI_PLATFORM" | tr -c 'A-Za-z0-9.\n' '_')-$CHIP"
    ;;
  arduino)
    [ $# -ge 2 ] || usage
    CHIP="$2"
    shift 2
    WORKDIR="$REPODIR/tmp/arduino-$CHIP"
    ;;
  *)
    usage
    ;;
esac
case "$CHIP" in
  esp32|esp32c3) ;;
  *) usage ;;
esac

if [ $# -gt 0 ]; then
  EXAMPLES=("$@")
else
  EXAMPLES=()
  for ino in "$REPODIR"/examples/*/*.ino; do
    EXAMPLES+=("$(basename "$(dirname "$ino")")")
  done
fi

rm -rf "$WORKDIR"
mkdir -p "$WORKDIR"

# One project for all examples, so that the Arduino core is compiled only once
build_pio() {
  mkdir -p "$WORKDIR/lib"
  cp "$TEMPLATE/platformio.ini" "$WORKDIR/"
  ln -sfn "$REPODIR" "$WORKDIR/lib/esp32_idf5_https_server"
  rm -rf "$WORKDIR/src"
  cp -r "$REPODIR/examples/$1" "$WORKDIR/src"
  cp "$TEMPLATE"/src/*.h "$WORKDIR/src/"
  pio --no-ansi run -d "$WORKDIR" -e "$CHIP"
}

build_arduino() {
  cp -r "$REPODIR/examples/$1" "$WORKDIR/"
  cp "$TEMPLATE"/src/*.h "$WORKDIR/$1/"
  arduino-cli compile --no-color \
    --fqbn "esp32:esp32:$CHIP:PartitionScheme=min_spiffs" \
    --library "$REPODIR" --build-path "$WORKDIR/build-$1" "$WORKDIR/$1"
}

FAILED=0
for EXAMPLE in "${EXAMPLES[@]}"; do
  if [ ! -f "$REPODIR/examples/$EXAMPLE/$EXAMPLE.ino" ]; then
    echo "::error::No such example: $EXAMPLE"
    FAILED=$((FAILED + 1))
    continue
  fi
  LOG="$WORKDIR/$EXAMPLE.log"
  echo "::group::$EXAMPLE"
  if "build_$BACKEND" "$EXAMPLE" 2>&1 | tee "$LOG"; then
    echo "::endgroup::"
    echo "$EXAMPLE: OK"
  else
    echo "::endgroup::"
    echo "::error::$EXAMPLE does not compile: $(grep -m1 'error:' "$LOG" || echo 'see the log')"
    FAILED=$((FAILED + 1))
  fi
done

echo "$((${#EXAMPLES[@]} - FAILED)) of ${#EXAMPLES[@]} examples compiled"
[ "$FAILED" -eq 0 ]
