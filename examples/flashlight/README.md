# Blood Flashlight

An Android flashlight written in Blood. One big button turns the camera light on and off, and the screen turns white too.

- `app.blood`: the button, colors and text
- `android.blood`: connects the app to Android
- `native/torch.c`: switches the camera flash
- `native/torch_mac.c`: does nothing; lets the tests run on a Mac
- `native/vendor/`: a copy of Blood's Android host, made by `native/sync_host.sh` when you build. It isn't in git.

```sh
blood check && blood test
ANDROID_HOME=~/Library/Android/sdk ./build_apk.sh   # writes flashlight.apk
```

Needs Blood 0.0.30. If `blood` isn't on your `PATH`, put `BLOOD=/path/to/blood` before the command.
