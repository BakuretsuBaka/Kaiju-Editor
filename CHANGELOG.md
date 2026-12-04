# Changelog

## 2.1.5 (Kaiju Editor)

* New optional setting *Settings → Window Layout → Panels (like Kame Editor)* for those who prefer Kame Editor's window. Kaiju's usual layout stays the default; nothing changes unless you pick it. In this layout the window is only the console, without a frame, on a dimmed see-through background, and you move it by dragging the console. About, Theme Info and Audio are docked on its left, Textures and Colors on its right, and Settings opens in a window of its own (Library and Help as well, from the menus). Panels have Kame-style title bars with float and close buttons in your accent color; they can be moved, stacked, tabbed, pulled out into their own windows, resized or closed. The console buttons open and close them, and the D-pad's left button locks them in place, as in Kame Editor. The arrangement is remembered, and View > Reset Panel Layout restores it. Takes effect after a restart

## 2.1.4 (Kaiju Editor)

* Pressing Enter in the Themezer search box only searches: it also clicked Sign In / Log Out, signing you in or out
* The library shows large and small file icons in one "File icons" tab, like closed and open folders share "Folder textures". Icon pairs from resource packs appear once with both pictures and apply both; a single icon goes to the large or small slot by its size
* A Themezer search for sound effects lets you listen to them: picking a theme loads its sounds, and each slot (Cursor, Launch, Folder, Close, Frame 0 to 2, Open Lid) has its own button. Before, that search showed no preview at all

## 2.1.3 (Kaiju Editor)

* Uploading to Themezer works again: Themezer renamed its "AI generated images" field on 2 December 2026 (to `isAIGenerated`), and every upload was refused with an error about `hasAIGeneratedImages`
* The console skin is remembered as soon as it is chosen, like the accent color, instead of only after Save
* When the console preview does not fit in the window but would in a taller one, Kaiju makes its window taller by itself (at start and after choosing another console skin)
* The offer to make the interface smaller also appears after choosing a larger console skin (such as the original 3DS) that does not fit the screen; declining it for one skin does not stop it for others
* Interface Size goes in 5 % steps (60 % to 125 %) instead of jumps of 10 %; Settings now also shows the right size when Kaiju picked one such as 65 % by itself
* Fixed a preview bug inherited from Kame Editor: a top screen image could show up tiled and faded (many small copies) after reopening a theme, because the preview updated its OpenGL data while another context was active. The theme itself was never affected
* Converting audio no longer needs a save location: without one, Kaiju keeps the converted file itself and puts it straight into the theme (music goes to BGM by default). Choosing a location still saves a copy wherever you want it

## 2.1.2 (Kaiju Editor)

* Sharp console preview on Windows and Linux with 125 % to 175 % display scaling: the interface is drawn at the nearest whole scale below (like Kame Editor) instead of stretching the console art, which blurred it and made it too tall for many laptop screens
* One Windows download for every PC: the separate Windows on ARM files are gone, since Windows on ARM runs the x64 version through its built-in emulation (the installer accepts ARM PCs)
* When the console preview does not fit on the screen, Kaiju offers once to make the interface smaller so the whole console shows; *Settings → Interface Size* changes it later
* The readme and the release page explain step by step which download fits which computer and what each startup message means

## 2.1.1 (Kaiju Editor)

* No changes to the editor itself
* Windows packages are built faster and more reliably (the Windows on ARM build of 2.1.0 needed a second try)
* The readme has new screenshots and describes everything that is new in 2.1.0

## 2.1.0 (Kaiju Editor)

* A red accent is the new default look; picking #45a463 brings back the original green
* The preview's first app icon is drawn on a dark backdrop again, like a real 3DS app, in the accent color
* Both Screens, One Picture: the 3DS XL and 2DS can be chosen, and the console shown in the preview is offered first
* WebP pictures can be opened in all builds
* Kaiju no longer leaves files next to your own: cropped copies, color-reduced copies, autosaves and the copy used for building now live in the app's own folders
* Importing a theme (menu, drop, web, Themezer) asks to save unsaved changes first, and never deletes an earlier import; each gets its own folder
* Listen and resource pack installation no longer freeze the window; the archive search waits for a pause in typing
* Damaged or crafted themes from the web are refused cleanly instead of being misread by kame-tools, which is now built with bounds checks and stb_image 2.30
* Titles are limited to the length the 3DS keeps, without cutting an emoji in half
* Palette files with #RRGGBBAA colors are read correctly
* Fixed: updating the resource pack could lose both the old and the new pack, a Themezer search could retry forever, and two open copies of Kaiju could delete each other's temporary files
* Builds are tested automatically before a release is published

## 2.0.6 (Kaiju Editor)

* Themezer search: Apply to Theme puts found music, folder textures, file icons or sound effects straight into the open theme
* Settings: light, dark or automatic appearance (following the device), and an accent color picked with the color wheel, both applied right away; the dark green look stays the default
* Themezer: choosing something else in the search dropdown searches again right away, so the list always matches it

## 2.0.5 (Kaiju Editor)

* Groups on the editor pages slide open and shut smoothly instead of stuttering; the animated preview pauses for that moment

## 2.0.4 (Kaiju Editor)

* Windows builds stop and retry packaging that hangs
* macOS: after an update the new version opens only when the old one has quit, to avoid a second Dock icon
* The Library has a button for every place an item can be used, and sound effect sets list each sound with Listen and Use
* Listen turns into Stop while music or a sound is playing, and leaving the Library stops it
* The selection highlight no longer tints texture previews in the Library
* Scroll bar handles stay large enough to grab in long lists

## 2.0.3 (Kaiju Editor)

* Auto Colors was rebuilt after Umami's method: it uses only the pictures that are shown, stays close to neutral for gray pictures, keeps text readable and previews each style's colors

## 2.0.2 (Kaiju Editor)

* Fixed reports filed against Kame Editor that also affected Kaiju:
  * A looping song could click where it repeats
  * Palettes from other programs could not be loaded (JASC and Microsoft .pal, GIMP .gpl, hex lists)
  * Possible crash at start on Linux under Wayland
  * Windows: building a theme could fail with "can't fopen" for paths with unusual characters
* Sounds are converted to the sound card's sample rate before playing, which avoids crackling at low rates
* Listen in Themezer plays the music from the theme itself instead of the distorted preview
* Themezer search shows pictures of themes, folder textures and file icons; Listen only appears for music searches
* The Library uses the whole window, with categories and counts, large previews, colour variation thumbnails and Import / Export menus
* Drop targets above the console preview, and animation, folder, sound and music controls below it
* Colors are shown three to a row, each with a screen eyedropper
* Removed the duplicate Auto Colors toolbar button and the separate Both Screens button

## 2.0.1 (Kaiju Editor)

* Fixed dropdown lists cutting off long entries
* Fixed narrow fields in the Themezer upload form, loop point boxes and the region list
* Long file paths are shortened in the middle and no longer widen the Audio page
* The German text uses Nintendo's word "Design" for themes
* German and French cover the whole interface, including the standard dialog buttons, and the older wording was corrected
* Fixed the About page and palette tooltips never being translated
* Fixed the Library page being cut off with longer labels

## 2.0.0 (Kaiju Editor)

* Forked from Kame Editor 1.4.2 and renamed
* Single-window interface
* Undo/redo, drag and drop, image fitting, Auto Colors, color tools, resource library
* Open from the Web, Export Theme ZIP, Send to 3DS (CHMM2)
* Built-in audio decoding, encoding and playback; vgmstream and rstmcpp are no longer needed
* Themezer search, upload and QR install
* Resource pack download and .umamipack files
* Update check and self-update on macOS
* Fixed a crash on exit when the OpenGL context was destroyed, and when quitting during image conversion
* Builds with macOS SDKs that no longer ship AGL
* Fixed bugs inherited from Kame Editor:
  * Cancelling Save on an imported or restored theme wrote to the autosave and then deleted it
  * Deploying could delete the theme source file, or build from a stale temporary copy
  * Importing could erase an existing folder with the same name in a custom import path
  * Only four of the nine age ratings were saved, and the Autoboot flag was ignored
  * Colors with very low opacity and the hidden back button's shadow position were saved wrongly
  * A save that failed was reported as done
  * Playback produced noise at the loop point and ignored the loop end
  * The editor hung or crashed when kame-tools could not start, or without a sound system
* New icon: a red version of the Kame Editor shell

## 1.4.2

* Minor improvements and bug fixes to new sfx limit bar feature
* Updated translations
* Added new French translation

## 1.4.1

* New sfx limit bar feature

## 1.4.0

* Update to Qt6
* Fix bug where fallback icon is not loaded correctly when not provided
* Various build improvements and updates to vgmstream
* Better audio file error handling
* Audio is optional after you add it the first time
* New widget locking feature
* Display audio file size in description

## 1.3.1

* Update file colors in folder view when editing theme colors
* Optional folder and file images can be cleared
* Disable empty dialogs when info icons have no dialog contents
* More accurate audio file size limits
* Provide more detailed explanation in tooltips for menu modes
* Share color dialog instance between swatch widgets in the same dock widget
* Double clicking no longer eats up single click events in accordion title
* Ensure vgmstream process is not prematurely terminated

## 1.3.0

* Resume playing bgm on application focus when openlid sfx is not defined
* Handle loaded images differently by generating dithered rgb565.png versions
* Upgrade to kame-tools v1.3.8
* No longer ask users for import target paths, and provide a configurable one automatically
* Add tooltips to filepaths in image and audio pickers
* Detect missing resources on loading themes and display a resolver
* Provide extra buttons for documentation and downloading texture templates in help dialogs
* Improve styling consistency
* Automatically fill missing required SMDH fields on deploy
* Use pixel sizes for fonts in preview. Hopefully, this will fix font size issues on other OSes.
* Automatically reload updated resources when app receives focus
* Add actual restart button to settings widget
* Change only modified color when selecting a swatch in the color dialog
* Fix QtColorWidget valgrind errors

## 1.2.8

* Fix deploy path when switching between zip and folder deploy
* Clear audio converter output path once conversion finishes
* Force preview images to be RGBA so Anemone can see them properly
* Improve preview appearance
* Top screen is only 400px wide
* Add missing includes so that it builds on more systems
* Correctly play BGM after openlid SFX plays
* Display SFX total limit instead of limiting per file
* Make menu items on certain skins more readable
* Provide help key visuals for other skins
* Correctly read WAV headers when multiple chunks are included
* Warn users with insufficient OpenGL versions

## 1.2.7

* Add extra setting to hide folder letter
* Implement extra folder deploy option
* Warn users if selected deploy folder already contains theme files
* Implement extra import from folder option
* Add option to include branding to preview screenshots
* Fix small icon path bug
* Accept jpeg files for textures

## 1.2.6

* Add autosave feature
* Make open/close and folder back button visibility icons update correctly on theme load
* Use ceilf instead of ceil when making certain operations with floats
* Don't save smallicon path if it doesn't exist
* Use correct position when capturing bottom screen preview
* Save color picker position after dragging it
* Persist animations pause/play when application closes
* Fix folder animation bug when icon selection changes

## 1.2.5

* Make import dialog file/folder select buttons green
* Add recently used color swatches to color picker
* Add core qt5 translations for standard buttons
* Fix audio looping bug so that seek doesn't land in the middle of a sample byte
* Display tooltips for selected files/folders in the import dialog
* Make dialog folder selection work properly on Windows

## 1.2.4

* Enable theme archive importing with kame-tools v1.3.2+
* Fix bugs related to hiding game text when disabled

## 1.2.3

* Implement color palette management
* Add missing hidden game text option
* Add optional small icon to SMDH optional section

## 1.2.2

* Add tooltip hints
* Disable SMDH region info editing
* Update translations

## 1.2.1

* Don't use reserved NOERROR enums
* Update translations
* Fix New 2DS XL frame

## 1.2.0

* Update credits
* Add BGM autoplay settings option
* Improve console menu functionality
* Fix long SFX warning duration
* Add warning about unsupported WAV bps (16 and 8 bit only because rstmcpp does not have encoding for anything else)
* Add skins for other 3DS consoles

## 1.1.0

* Add 3D folder to top screen
* Add settings widget
* Save hidden color values
* Add a configurable deploy path
* Save dock widget and window state

## 1.0.3

* Make code compatible with MinGW
* Add unit tests
* Color dialog no longer covers the preview window when it opens
* Use more QStylesheet colors
* Prevent loading another wav in the audio converter if a wav is already loading

## 1.0.2

* Certain textures are previewed with a black background if they contain transparency (this is what the 3DS does anyways; the image will still appear as is without any background in the image picker thumbnail).
* Pressed states of certain elements in the preview are displayed while you are picking a color.
* Added a German translation. Other translations are welcomed.
* Added a CircleCI container stub for building .deb packages.

## 1.0.1

* Code cleanup

## 1.0.0

* Add flag to disable top screen MSAA for certain graphics configurations
* Added a CircleCI script to make Mac builds
* Use vgmstream-cli canonical name instead of vgmstream_cli
* Add scripts for packaging Linux hicolor icons
