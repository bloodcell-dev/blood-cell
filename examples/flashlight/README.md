# Blood Flashlight

An Android flashlight written in Blood. One big button turns the camera light on and off, and the screen turns white too.

- `app.blood`: the button, colors and text
- `android.blood`: connects the app to Android
- `native/torch.c`: switches the camera flash
- `native/torch_mac.c`: does nothing; lets the tests run on a Mac
- `bloodcell.json`: name, store id and version

```sh
blood check && blood test
bloodcell run          # build, install and open on a connected phone
```
