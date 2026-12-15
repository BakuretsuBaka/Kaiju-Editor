[![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-bakubaka-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/bakubaka)

# <img src="resources/icons/icon-64x64.png"> Kaiju Editor

A 3DS HOME Menu theme editor made in Qt. It is a fork of [Kame Editor](https://gitlab.com/beelzy/kame-editor) by beelzy, with a single-window interface and features inspired by [Umami 3DS Theme Editor](https://github.com/BakuretsuBaka/Umami-3DS-Theme-Editor).

![screenshot](screenshot.png)

Theme files are built by the command line tool [kame-tools](https://gitlab.com/beelzy/kame-tools), which comes included. **[Download the latest release](https://github.com/BakuretsuBaka/Kaiju-Editor/releases/latest)**, and see [Installation](#installation) below for which file to pick. To make the packages yourself, run `packaging/package.sh <version>`.

## Installation

### 1. Find out which computer you have

**Windows: nothing to check.** There is one Windows download for every Windows PC; on ARM laptops (Snapdragon, some Surface models) Windows runs it through its built-in emulation.

On a Mac or Linux there are two kinds of processors, and each needs its own download:

| System | Where to look | What it says | You need |
|---|---|---|---|
| Mac | *Apple menu → About This Mac* | "Chip: Apple M1/M2/M3/M4…" | **Apple Silicon** |
| | | "Processor: … Intel …" | **Intel** |
| Linux | run `uname -m` in a terminal | `x86_64` | **Intel/AMD** |
| | | `aarch64` (Raspberry Pi and other ARM boards) | **ARM** |

### 2. Download the right file

Open the [latest release](https://github.com/BakuretsuBaka/Kaiju-Editor/releases/latest) and download, under *Assets* (the version number in the names changes):

| Your computer | File |
|---|---|
| **Windows** (any Windows PC, ARM laptops included) | `Kaiju-Editor-…-windows-x86_64-setup.exe` |
| Mac, Apple Silicon | `Kaiju-Editor-…-macOS-arm64.dmg` |
| Mac, Intel | `Kaiju-Editor-…-macOS-x86_64.dmg` |
| Linux, Intel/AMD | `Kaiju-Editor-…-linux-x86_64.tar.gz` |
| Linux, ARM | `Kaiju-Editor-…-linux-arm64.tar.gz` |

`x86_64` means Intel/AMD, `arm64` means ARM. Windows also has a `-portable.zip`, for running Kaiju without installing it. Releases up to 2.1.1 also had separate Windows ARM files; they are no longer needed.

### 3. Install and start it

**Windows (setup.exe):** run the file. Windows says "Windows protected your PC" because the app is not signed by a paid publisher: click **More info**, then **Run anyway**. Kaiju installs for your user only (no admin rights needed) and appears in the Start menu. It updates itself later.

**Windows (portable.zip):** right-click the zip, choose **Extract All**, open the extracted folder and start `kaiju-editor.exe`. Do not start it from inside the zip without extracting: it cannot find its files there. Keep the whole folder together.

**Mac:** open the `.dmg` and drag *Kaiju Editor* into *Applications*. The first time, right-click the app and choose **Open**, then **Open** again (or allow it under *System Settings → Privacy & Security*). It updates itself later.

**Linux:** extract the archive (`tar -xzf Kaiju-Editor-…tar.gz`) and run `./kaiju-editor` in the extracted folder.

### Requirements

* A 64-bit computer
* Windows 10 or 11, macOS 12 (Monterey) or newer, or Linux with glibc 2.35 or newer (Ubuntu 22.04, or 24.04 for ARM, and similar)
* Graphics with OpenGL 3.3, which every computer from about 2012 on has

### If it does not start

| What you see | What it means | What to do |
|---|---|---|
| "This app can't run on your PC" | A file for another system: for example the Windows ARM file of an older release on an Intel/AMD PC | Download `…-windows-x86_64-setup.exe` |
| "Windows protected your PC" | Windows does not know the publisher yet | Click **More info**, then **Run anyway** |
| "…dll was not found" or "The code execution cannot proceed" | The portable version was started from inside the zip, or a file was moved out of its folder | Extract the whole zip and start `kaiju-editor.exe` from the extracted folder |
| "OpenGL Version Not Supported" | The graphics driver is too old, or the computer is from before about 2012 | Update the graphics driver; very old computers cannot run Kaiju |
| Mac: "cannot be opened because Apple cannot check it" or "is damaged" | macOS blocks apps that are not notarized | Right-click the app, choose **Open**; or run `xattr -dr com.apple.quarantine "/Applications/Kaiju Editor.app"` in Terminal |
| The file vanishes, or nothing happens | An antivirus program removed it | Restore it from the antivirus quarantine and allow it |
| Linux: "GLIBC_2.35 not found" | The Linux version is too old | Use a newer distribution |
| The bottom of the console preview (NEW, SOURCE, LOAD) is cut off | The screen is not tall enough for the console at its real size | Accept Kaiju's offer to make the interface smaller, or choose a size under *Settings → Interface Size*; you can also scroll the preview |

## What is different from Kame Editor

* One native window: sidebar pages and the console preview replace the floating dock widgets
* Undo and redo, unsaved-changes marker, recent files, Show in File Manager
* Drag and drop: images onto either preview screen, themes anywhere in the window
* Images of any size (PNG, JPEG, GIF, BMP or WebP) can be cropped or stretched to fit a texture
* Both screens from one picture, split around the hinge of the chosen console (3DS, 3DS XL, 2DS, New 3DS, New 3DS XL or New 2DS XL), and export of the two as one image
* Export of single textures, preview images per screen, theme colors and flags, music (BCSTM or WAV) and sound effect sets
* A check before deploying that warns about music or sound effects a console would reject
* A screen eyedropper next to every color
* Drop targets for every texture above the preview, with animation, folder, sound and music controls below it
* Auto Colors in four styles, taken from the wallpapers with readable text, a color group filter, copy and paste of color groups, an image palette
* Built-in audio: imports WAV, MP3, OGG, BCSTM, BFSTM, BRSTM, BCWAV, BFWAV, DSP, IDSP, ADX and HPS, writes BCSTM and BCWAV, and plays them without external tools
* Resource library with categories, large previews and recoloring, the downloadable resource pack of Umami, and `.umamipack` import and export
* Themezer: search with pictures of the results, apply found parts to the open theme, open, add to the library, play a theme's music, upload, and install on a 3DS with a QR code
* Open from the Web: Themezer, Theme Plaza, 3DSThem.es and official themes from their archives, direct ZIP links, and search by name
* Uploads credit the creators of borrowed parts and fill in the music info from the audio tags
* Export Theme ZIP / folder, save the preview image, send to CHMM2 over the network
* Update check at start; the installed Windows version and the macOS app can update themselves
* Status bar with music and sound effect sizes, arrow key cursor control and a sound mute for the preview
* Light, dark or automatic appearance and a freely picked accent color, with the dark look and a red accent as the default (picking #45a463 brings back the original green look)
* Nothing is written next to your own files: cropped copies, color-reduced copies, autosaves and the copy a theme is built from stay in Kaiju's own folders
* Damaged or crafted themes from the web are refused with an error: the bundled kame-tools is built with extra bounds checks

![The Colors page](screenshot-colors.png)

Themezer sign-in uses the app registration of Umami 3DS Theme Editor, so Themezer's permission page shows that name.

Compared with Umami, the extra interface languages are still missing: Kaiju is available in English, German and French.

## Bugs fixed from Kame Editor

Reported in Kame Editor's tracker:

* A looping song could click where it repeats ([#22](https://gitlab.com/beelzy/kame-editor/-/work_items/22))
* Palettes from other programs could not be loaded; JASC and Microsoft `.pal`, GIMP `.gpl` and hex lists now work ([#45](https://gitlab.com/beelzy/kame-editor/-/work_items/45))
* Possible crash at start on Linux under Wayland ([#39](https://gitlab.com/beelzy/kame-editor/-/work_items/39), [#44](https://gitlab.com/beelzy/kame-editor/-/work_items/44))
* Windows: building a theme could fail with "can't fopen" for paths with unusual characters ([#37](https://gitlab.com/beelzy/kame-editor/-/work_items/37), [#40](https://gitlab.com/beelzy/kame-editor/-/work_items/40))

The Linux and Windows fixes have not been tried on real machines.

Found in the code:

* Cancelling Save on an imported or restored theme wrote to the autosave and then deleted it
* A save that failed was reported as done
* Deploying could delete the theme source file, or build from a stale temporary copy
* Importing could erase an existing folder with the same name in a custom import path; now every import gets its own folder
* Importing a theme replaced the open one without asking about unsaved changes, and deleted its autosave
* Color-reduced copies of every texture were written next to the user's pictures
* Only four of the nine age ratings were saved, and the Autoboot flag was ignored
* Colors with very low opacity and the hidden back button's shadow position were saved wrongly
* Playback produced noise at the loop point and ignored the loop end
* The editor hung or crashed when kame-tools could not start, or without a sound system
* A crash on exit, and one when quitting during image conversion
* The About page and the palette tooltips were never translated

Found in kame-tools (fixed by a patch applied when Kaiju builds it, see `packaging/kame-tools/`):

* Unpacking a damaged or crafted theme could read and write outside its memory, or accept impossible values
* Its image library (stb_image 2.25 from 2020) is replaced by 2.30

## Features inherited from Kame Editor

* Interactive preview in a 3DS skin, with zoom levels, scrolling modes, a 3D folder and pausable animations
* Helpful tooltips that say what each property does
* Previewing, converting and managing audio
* Preview image generation on deploy
* Color palette files
* Importing theme archives

## Building

### Dependencies

The following libraries should be installed to a location your compiler can find them in. On Linux, this should be provided by the package manager of your distro. We've added extra search paths for Mac users, so they can also have it in `/usr/local` if they are building from Homebrew.

* [Qt6](https://www.qt.io/download-qt-installer)
* [portaudio](http://www.portaudio.com/download.html)

Please make sure you put these tools somewhere on your PATH or in the same directory as the final kaiju-editor executable.
* [kame-tools](https://gitlab.com/beelzy/kame-tools) - for actually bundling and making the final theme files. `packaging/build-kame-tools.sh <folder>` builds the pinned version with Kaiju's patch.

To build Kaiju Editor, clone this project and just run `qmake` and then `make` in the root directory of the project. You can now run the `kaiju-editor` binary (in `build/`). Please note that you can still run Kaiju Editor without having the tools in your PATH listed above, but the features provided by them will be missing.

### Windows (MinGW)

Some build instructions for making Windows builds on MinGW have been provided by [luigoalma](https://github.com/luigoalma). You can find the build instructions in [MINGW.md](MINGW.md).

## Packaging Considerations

### Shared Library
Kame-Editor is configured to create shared library builds, which means out of the box, it requires libraries and the Qt6 framework to reside in a shared library location. For most Linux users, this is not normally a problem (the dependency requirements are not too complicated). There is a [PKGBUILD](https://aur.archlinux.org/cgit/aur.git/tree/PKGBUILD?h=kame-editor-git) for this in the AUR, so distro maintainers who want to package Kame Editor for their distro can look at it. You may also need to look at the PKGBUILDs of [kame-tools](https://aur.archlinux.org/cgit/aur.git/tree/PKGBUILD?h=kame-tools-git), [rstmcpp](https://aur.archlinux.org/cgit/aur.git/tree/PKGBUILD?h=rstmcpp-git) and [vgmstream](https://aur.archlinux.org/cgit/aur.git/tree/PKGBUILD?h=vgmstream-kode54-git) since they aren't normally provided by most distros.

### Standalone/Static
For users who want to bundle Kame Editor as a standalone app, you can use [macdeployqt](https://doc.qt.io/qt-5.9/osx-deployment.html) or [windeployqt](https://doc.qt.io/qt-5/windows-deployment.html) for non-Linux platforms, so that the Qt6 frameworks and portaudio get bundled with the app. Additionally, you should include the tools listed in the build section above in the same location as the kame-editor executable.

I never actually tried building Kame Editor statically, but you're welcome to try it.

## Issues

On some graphics configurations, [OpenGL](https://stackoverflow.com/questions/53768408/qt3d-qt-glx-qglx-findconfig-failed-to-finding-matching-fbconfig-warning) [multisampling](https://forum.qt.io/topic/102442/linux-build-qt-glx-problem) [doesn't](https://github.com/YosysHQ/nextpnr/issues/240) work properly if you build with Qt5.12 and up, so an extra argument has been provided to disable it if this happens to you:

`kaiju-editor --no-msaa`

### Wayland

OpenGL fails to start under Wayland on some systems, so Kaiju Editor uses X11 (XWayland) when it is available. Set `QT_QPA_PLATFORM` to choose another platform, for example:

`QT_QPA_PLATFORM=wayland kaiju-editor`

## Unit Tests

Go into the `test` folder and run `qmake ../kaiju-editor.pro "CONFIG += test"`. Run `make` and then run `test/build/kaiju-tests` to build and run the tests. They need kame-tools on the PATH, OpenGL 3.3 and a sound device; on Linux without a screen, a virtual one (`xvfb-run`) and a null sound sink work, see the `tests` job in `.github/workflows/build.yml`. CI runs them on every push, and a release is only published when they pass.

## Translations

German and French cover the whole interface. Both were revised and extended by an AI model and have not been checked by native speakers, so corrections are welcome, as are other languages. See the [Qt6 guide](https://doc.qt.io/qt-6/linguist-translators.html) for how to do this. You will need Qt Linguist, which you can get [here](https://github.com/lelegard/qtlinguist-installers/releases) without installing the whole Qt framework. The translation files are in [translations/](translations/).

The files also translate the standard dialog buttons and menu entries that Qt provides. If you update them with `lupdate`, keep those entries (the `QPlatformTheme`, `QCocoaTheme`, `MAC_APPLICATION_MENU`, `QLineEdit` and `QWidgetTextControl` contexts).

### Qt6 Core Translations

Qt6 provides some of the translations for standard buttons, so we don't have to provide those. To include those, install qt6 translations and use `lconvert -o translations/qtbase_[locale].qm [path/to/qtbase_locale.qm]`. `[locale]` is the two letter locale code for the language you want to include. Also don't forget to include the qm file in `kameeditor.qrc`.

## Attribution

The list of archived themes (`resources/web-themes.txt.gz`) comes from Umami 3DS Theme Editor.

### Audio decoders

* [dr_mp3](https://github.com/mackron/dr_libs) by David Reid, public domain or MIT-0
* [stb_vorbis](https://github.com/nothings/stb) by Sean Barrett, public domain or MIT
* Format handling informed by [Umami 3DS Theme Editor](https://github.com/BakuretsuBaka/Umami-3DS-Theme-Editor), MIT

### Qt6

* modified and updated for Qt6 [qAccordion](https://github.com/crapp/qaccordion) by Christian Rapp, GPL 3.0
* ColorDialog updated for Qt6 from [Qt Color Widgets](https://gitlab.com/mattbas/Qt-Color-Widgets) by Mattia Basaglia, LGPLv3+

### Other libs

* [portaudio](http://www.portaudio.com) by Ross Bencina and Phil Burk, MIT
* [miniz](https://github.com/richgel999/miniz) by richgel999, MIT
* [tinyobjloader](https://github.com/syoyo/tinyobjloader) by Syoyo Fujita, MIT

### Fonts

* Nimbus Sans L by URW++, GPL

### Images

- [topExt.png](https://github.com/usagirei/3DS-Theme-Editor/blob/master/ThemeEditor.WPF/Resources/TOPALT_DEFMASK.png) by usagirei, MIT
- [battery.png](https://github.com/exelix11/YATA-PLUS/blob/master/Resources/HudBatBase_01.png) by exelix, ISC

### Meshes

- [folder.obj](https://github.com/usagirei/3DS-Theme-Editor/blob/master/ThemeEditor.WPF/Resources/folder.obj) by usagirei, MIT
- [file.obj](https://github.com/usagirei/3DS-Theme-Editor/blob/master/ThemeEditor.WPF/Resources/file.obj) by usagirei, MIT

All other graphics and other assets were made specifically for this program.

## License

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
