# <img src="https://gitlab.com/uploads/-/system/project/avatar/12292572/logo.png?width=64" width=64> Kame Editor

A 3DS theme editor made in Qt5

This is the frontend for the command line tool, [kame-tools](https://gitlab.com/beelzy/kame-tools). This is still very much a work in progress, but you can at least make themes with all the graphical functionality provided by kame-tools.
Because this project is not yet at v1.0.0, there are currently no releases for it. I plan to make some PKGBUILDS for Archlinux users; Linux users of other distros are welcome to contribute their own builds.
Theoretically, it should be possible to build Kame Editor on other platforms since Qt5 is supposed to be cross-platform, but I don't really have a way of testing such builds.

## Features

* Interactive preview
* Preview can display different icon zoom levels
* Preview supports various top and bottom screen texture scrolling modes
* Animations can be paused to reduce CPU usage
* Editor is organized into flexible dock widgets with collapsible items
* Preview is displayed in a 3DS skin
* Helpful tooltips indicate what each property does, or if they are unused/unknown
* Integrates with kame-tools in the backend to create theme files
* Generates a preview image when themes are deployed
* Supports previewing and managing audio
* Provides a converter for converting wav files to the appropriate format required for themes

## Building

### Dependencies

The following libraries should be installed to a location your compiler can find them in. On Linux, this should be provided by the package manager of your distro. We've added extra search paths for Mac users, so they can also have it in `/usr/local` if they are building from Homebrew.

* [Qt5](https://www.qt.io/download-qt-installer)
* [portaudio](http://www.portaudio.com/download.html)

Please make sure you put these tools somewhere on your PATH or in the same directory as the final kame-editor executable.
* [kame-tools](https://gitlab.com/beelzy/kame-tools) - for actually bundling and making the final theme files
* [vgmstream](https://github.com/losnoco/vgmstream) - for previewing audio
* [rstmcpp](https://gitlab.com/beelzy/rstmcpp) - for converting audio files

To build Kame Editor, clone this project and just run `qmake` and then `make` in the root directory of the project. You can now run the `kame-editor` binary. Please note that you can still run Kame Editor without having the tools in your PATH listed above, but the features provided by them will be missing.

## Packaging Considerations

Kame-Editor is configured to create shared library builds, which means out of the box, it requires libraries and the Qt5 framework to reside in a shared library location. For most Linux users, this is not normally a problem (the dependency requirements are not too complicated). A PKGBUILD is coming soon, so distro maintainers who want to package Kame Editor for their distro can look at it.

For users who want to bundle Kame Editor independently, you can use [macdeployqt](https://doc.qt.io/qt-5.9/osx-deployment.html) or [windeployqt](https://doc.qt.io/qt-5/windows-deployment.html) for non-Linux platforms, so that the Qt5 frameworks and portaudio get bundled with the app. Additionally, you should include the tools listed in the build section above in the same location as the kame-editor executable.

## Attribution

### Qt5

* modified [qAccordion](https://github.com/crapp/qaccordion) by Christian Rapp, GPL 3.0
* ColorDialog from [Qt Color Widgets](https://gitlab.com/mattia.basaglia/Qt-Color-Widgets) by Mattia Basaglia, LGPLv3+

### Other libs

* [portaudio](http://www.portaudio.com) by Ross Bencina and Phil Burk, MIT
* [miniz](https://github.com/richgel999/miniz) by richgel999, MIT

### Fonts

* Nimbus Sans L by URW++, GPL

### Images

- [topExt.png](https://github.com/usagirei/3DS-Theme-Editor/blob/master/ThemeEditor.WPF/Resources/TOPALT_DEFMASK.png) by usagirei, MIT
- [battery.png](https://github.com/exelix11/YATA-PLUS/blob/master/Resources/HudBatBase_01.png) by exelix, ISC

All other graphics and other assets were made specifically for this program.

## Roadmap

* Color Management
* Settings Widget
* Alternate 3DS skins
* Translations
* 3D folder view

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
