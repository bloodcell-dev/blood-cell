# Blood Cell

![Blood Cell: build phone apps in pure Blood. Glowing red blood cells on a dark background.](assets/blood-cell.jpg)

**Build phone apps in pure Blood. Widgets drawn on the GPU, and one command to create, run, sign and package them.**

> Status: **pre-alpha.** Android works from `create` to a signed Google Play bundle, tested on an emulator and not yet on a real phone or in a store release. iPhone and hot reload aren't built yet. [Blood](https://github.com/anomalyco/blood) itself is pre-alpha too, so expect everything to change.

---

## Why Blood Cell

Blood is a fast, safe, compiled language from Anomaly. It already has a GPU-drawn UI library (`ui`) with layout, text, controls, animation and hosts for iOS and Android. What it does not have yet is the part that turns that library into a phone app you can build, test on a device and publish:

- one command to create, run and build an app
- hot reload on a real phone
- store-ready builds (AAB for Google Play, IPA for the App Store), signed
- navigation, app lifecycle and safe areas that feel right on a phone
- phone features: notifications, camera, biometrics, secure storage, haptics

Blood Cell is that missing layer.

## What makes it different

Several good Blood mobile projects have started in the last two weeks. Blood Cell takes a different path from each of them:

| Project | How it draws | Notes |
|---|---|---|
| **Blood Native** | React Native Fabric views, run through Expo | Great if you want the React Native ecosystem. Needs JavaScript and Node in the toolchain. |
| **Bone Native** | The phone's own native views (UIKit, Android views), pure Blood | Native look. No hot reload or store CLI yet. |
| **Blood Cell** | **Its own pixels, drawn on the GPU with Anomaly's `ui` library** | The Flutter approach: the same app looks and behaves the same on every phone, with nothing but Blood and the platform SDKs. |

Drawing its own pixels is what makes Flutter light to update and consistent across devices. Blood Cell brings that model to Blood, and builds on Anomaly's official `ui` library instead of a new renderer, so improvements upstream flow straight into every Blood Cell app.

## Get started

You need [Blood](https://github.com/anomalyco/blood) 0.0.30, a JDK (17 or newer), and the Android SDK with its NDK, build-tools and platform 36. It has only been tried on a Mac with Apple silicon so far.

```sh
git clone https://github.com/bloodcell-dev/blood-cell
cd blood-cell/cli
blood build bloodcell.main -o ~/.local/bin/bloodcell   # any folder on your PATH
bloodcell doctor                                       # says what's missing, if anything
```

Then make an app and open it on a phone with USB debugging on, or on an emulator:

```sh
bloodcell create my_app --org com.yourname
cd my_app
bloodcell run
```

An app is plain Blood with the same `draw` and `on` model as `ui`: a state, messages, an update function and a view. No JavaScript, no Kotlin, no Swift files to maintain.

```blood
impl ui.App<Msg> for App {
    fn draw(s: App, mut v: ui.View<Msg>) {
        v.col("page", ui.Box { w: .Fill, h: .Fill, align: .Center, justify: .Center }) { mut v =>
            v.text("count", "${s.count}", v.style(ui.Style {}))
            ui.kit.button(mut v, "add", "Add one", ui.kit.ButtonStyle {}, .Dark, .Add)
        }
    }

    fn on(mut s: App, msg: Msg, mut _cmds: ui.Cmds<Msg>) {
        match msg { .Add => s.count += 1 }
    }
}
```

### Ship it

```sh
bloodcell key          # once per app: make its signing key
bloodcell build aab    # signed bundle for Google Play
bloodcell build apk    # signed file you can send to people
```

Back up the `signing/` folder somewhere private. Store updates need the same key, and it's left out of git on purpose. In CI, point `BLOODCELL_KEYSTORE` and `BLOODCELL_PASSWORD_FILE` at your key instead.

`bloodcell.json` holds the app's name, store id, version, build number and Android permissions. Raise `build` with every upload. The icon is in `android/res/`.

### What's in an app

| File | What it's for |
|---|---|
| `app.blood` | Your app |
| `app_tests.blood` | Its tests, run with `blood test` |
| `bloodcell.json` | Name, store id, version, permissions |
| `android.blood` | Connects your app to Android; rarely needs changing |
| `native/vendor/` | Blood's own Android host, in C, copied in when you build |

The app and the `bloodcell` command are written in Blood. The thin layer that talks to Android is C and comes from Blood's `ui.android` package. Apps can add C of their own, as the [flashlight example](examples/flashlight) does to switch on the camera light.

## Roadmap

**Milestone 0: Proof of life**
- [x] A `ui` counter app running on an Android emulator
- [ ] The same app on a real Android phone and a real iPhone
- [x] `bloodcell create`, `bloodcell run` and `bloodcell doctor`

**Milestone 1: Developer loop**
- [ ] Hot reload on device, keeping app state
- [ ] Navigation: stacks, tabs, sheets, back gestures
- [ ] Safe areas, keyboard handling, lifecycle (pause, resume)

**Milestone 2: Ship it**
- [x] `bloodcell key` and `bloodcell build` for signed APK and AAB
- [ ] Signed IPA for the App Store
- [x] Name, version and permissions from one config file, and an app icon
- [ ] Splash screens
- [ ] CI recipe that builds both stores' artifacts

**Milestone 3: Phone features**
- [ ] Notifications, secure storage, biometrics, clipboard, haptics (building on the community `ui.mobile` work in the Blood repo)
- [ ] Camera, location, deep links
- [ ] A plugin format so anyone can add a device feature in Blood

**Milestone 4: Ecosystem**
- [ ] Starter templates and a widget gallery
- [ ] Accessibility testing with VoiceOver and TalkBack
- [ ] First real app published on both stores

## Contributing

Blood Cell is at the very start, which is the best time to shape it.

- **Try and report:** run Blood's `ui` examples on your phone and open an issue with what worked and what broke.
- **Pick a milestone item:** comment on its issue before starting, so work isn't duplicated.
- **Share knowledge:** Android NDK, iOS signing, GPU rendering, or Flutter's engine internals are all very welcome.
- **Keep it Blood:** new code is Blood first. Platform glue stays as small as possible.

Please be kind in issues and reviews. A code of conduct will be added with the first release.

## Support the project

Blood Cell is built in the open by an independent developer. Sponsorship pays for real test devices, Apple developer fees and focused time. See **Sponsor** on this page once it's set up.

## License

Apache License 2.0. See [LICENSE](LICENSE).

---

Blood Cell is an independent project by [bloodcell-dev](https://github.com/bloodcell-dev) and is not affiliated with Anomaly. Flutter is a trademark of Google LLC; it is mentioned here only to describe the approach.
