Kaiju Editor is a 3DS HOME Menu theme editor, forked from [Kame Editor](https://gitlab.com/beelzy/kame-editor), with a single-window interface and features modelled on Umami 3DS Theme Editor. kame-tools is included. What's new: see the [changelog](https://github.com/BakuretsuBaka/Kaiju-Editor/blob/kaiju-editor/CHANGELOG.md).

## Which file do I need?

**Most computers are Intel/AMD.** The wrong file gives "This app can't run on your PC".

| Your computer | How to tell | Download (under *Assets* below) |
|---|---|---|
| **Windows, Intel/AMD** (almost every Windows PC) | *Settings → System → About*: "x64-based processor" | `…-windows-x86_64-setup.exe` |
| Windows, ARM (Snapdragon, some Surface models) | "ARM-based processor" | `…-windows-arm64-setup.exe` |
| Mac with Apple M1/M2/M3/M4 | *Apple menu → About This Mac*: "Chip: Apple M…" | `…-macOS-arm64.dmg` |
| Mac with Intel | "Processor: … Intel …" | `…-macOS-x86_64.dmg` |
| Linux, Intel/AMD | `uname -m` says `x86_64` | `…-linux-x86_64.tar.gz` |
| Linux, ARM (Raspberry Pi…) | `uname -m` says `aarch64` | `…-linux-arm64.tar.gz` |

Windows also has a `-portable.zip` of each: extract it first (right-click → *Extract All*), then start `kaiju-editor.exe` from the extracted folder.

## First start

* **Windows:** "Windows protected your PC" appears because the app is not signed by a paid publisher. Click **More info**, then **Run anyway**.
* **Mac:** drag the app into *Applications*, then right-click it and choose **Open** the first time.
* **Linux:** extract the archive and run `./kaiju-editor`.

Needs a 64-bit computer with Windows 10/11, macOS 12 or newer, or a Linux as recent as Ubuntu 22.04, and graphics with OpenGL 3.3. Problems starting it? See [If it does not start](https://github.com/BakuretsuBaka/Kaiju-Editor#if-it-does-not-start).

The builds were produced and tested automatically. Extra interface languages besides English, German and French are not included yet.
