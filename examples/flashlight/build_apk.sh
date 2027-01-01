#!/bin/sh
# Build flashlight.apk (debug-signed, arm64). Needs Blood 0.0.30 on PATH (or BLOOD=/path/to/blood), ANDROID_HOME with
# platform android-35, build-tools 35 and an NDK r27+, and a JDK for keytool.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
export BLOOD="${BLOOD:-blood}"
: "${ANDROID_HOME:?set ANDROID_HOME to your Android SDK}"
if [ -z "${ANDROID_NDK_HOME:-}" ]; then
  ANDROID_NDK_HOME=$(ls -d "$ANDROID_HOME"/ndk/* 2>/dev/null | sort -V | tail -1)
  export ANDROID_NDK_HOME
fi
bt=$(ls -d "$ANDROID_HOME"/build-tools/* | sort -V | tail -1)
jar=$(ls -d "$ANDROID_HOME"/platforms/android-*/android.jar | sort -V | tail -1)
out="$here/out"
rm -rf "$out"; mkdir -p "$out/lib/arm64-v8a"

sh "$here/native/sync_host.sh"
(cd "$here" && "$BLOOD" build flashlight --target android-arm64 --emit cdylib -o "$out/lib/arm64-v8a/libflashlight.so")

"$bt/aapt2" link -o "$out/base.apk" --manifest "$here/AndroidManifest.xml" -I "$jar" \
  --min-sdk-version 28 --target-sdk-version 35
(cd "$out" && zip -q -r base.apk lib)
"$bt/zipalign" -f 4 "$out/base.apk" "$out/aligned.apk"

ks="$HOME/.android/debug.keystore"
if [ ! -f "$ks" ]; then
  mkdir -p "$HOME/.android"
  keytool -genkeypair -v -keystore "$ks" -storepass android -alias androiddebugkey -keypass android \
    -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US"
fi
"$bt/apksigner" sign --ks "$ks" --ks-pass pass:android --out "$here/flashlight.apk" "$out/aligned.apk"
echo "built $here/flashlight.apk"
