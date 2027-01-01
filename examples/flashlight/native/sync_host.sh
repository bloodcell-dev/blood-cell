#!/bin/sh
# Copy the native Android host (C + headers) of Blood's ui.android into native/vendor, from the
# package versions in package.lock. Blood only compiles C files that live inside the package, so
# the app carries a copy, kept in the layout its #include "../../ui_*.h" lines expect.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
cd "$here/.."
cached() { "${BLOOD:-blood}" pkg info "$1" | sed -n 's/^ *cached: //p'; }
ui=$(cached ui); android=$(cached ui.android)
[ -d "$ui" ] && [ -d "$android/host" ] || { echo "packages not fetched: run 'blood pkg lock' first" >&2; exit 1; }
rm -rf "$here/vendor"
mkdir -p "$here/vendor/android/host" "$here/vendor/mac"
cp "$ui"/ui_*.h "$here/vendor/"
cp "$ui/mac/ui_types.h" "$here/vendor/mac/"  # shared types, despite the folder name
cp "$android/AndroidApp.h" "$here/vendor/android/"
for f in "$android"/host/*.c "$android"/host/*.h "$android"/host/*.inc; do
  case "$f" in *_test.c) continue ;; esac
  cp "$f" "$here/vendor/android/host/"
done
chmod -R u+w "$here/vendor"
echo "vendored the ui.android host"
