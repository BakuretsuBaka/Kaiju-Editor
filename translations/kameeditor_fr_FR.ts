<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr_FR" sourcelanguage="en_US">
<context>
    <name>AboutWidget</name>
    <message>
        <source>Programming and graphics: %1
Made with Qt5.
Special Thanks:
%2</source>
        <comment>Credits contents</comment>
        <translation type="vanished">Programmierung und Grafiken: %1
Mit Qt5 gemacht.
Danksagung:
%2</translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>Title for Credits accordion in about widget.</comment>
        <translation type="vanished">Mitwirkenden</translation>
    </message>
</context>
<context>
    <name>AccordionWidget</name>
    <message>
        <location filename="../src/dock/accordionwidget.cpp" line="43"/>
        <source>Quick load palette</source>
        <comment>tooltip for accordion quick load palette</comment>
        <translation>Palette Rapide</translation>
    </message>
    <message>
        <location filename="../src/dock/accordionwidget.cpp" line="44"/>
        <source>Save colors to palette</source>
        <comment>tooltip for accordion save palette</comment>
        <translation>Farbe zum Paletd</translation>
    </message>
</context>
<context>
    <name>AudioPicker</name>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="582"/>
        <source>(No file selected)</source>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="34"/>
        <source></source>
        <comment>Used to select audio files (BGM, SFX) in the Audio Dock Widget.</comment>
        <translation></translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="45"/>
        <source>(No file selected)</source>
        <comment>Displayed when no file in the audio picker is selected.</comment>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="117"/>
        <source>Information</source>
        <comment>Title for the audio picker meta data accordion.</comment>
        <translation>Informations</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="162"/>
        <source>Start</source>
        <comment>Loop start text in the audio converter section.</comment>
        <translation>Début</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="163"/>
        <source>End</source>
        <comment>Loop end text in the audio converter section.</comment>
        <translation>Fin</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="312"/>
        <source>vgmstream-cli cannot be found. You will still be able to manage your theme&apos;s audio, but Kame Editor cannot preview them.</source>
        <comment>This warning appears in a tooltip in a ! icon where the play button was if the program cannot find vgmstream-cli.</comment>
        <translation>vgmstream-cli n&apos;a pas été trouvé. Vous pouvez toujours gérer votre theme audio, mais Kame Editor ne peut pas les prévisualiser.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="367"/>
        <source>WARNING: Your selected .bcstm file is over 3.3MB in size. Please optimize your file before including it or else it will not be included during deploy.</source>
        <comment>This warning shows up in a tooltip in a ! icon near the title if users select a bgm file that&apos;s over 3.3MB.</comment>
        <translation>ATTENTION: Vous avez choisi un fichier .bcstm d&apos;une taille de plus de 3Mo. Veuillez optimiser votre fichier avant de l&apos;inclure, ou il ne sera pas intégré lors du déploiement.</translation>
    </message>
    <message>
        <source>Failed to load file</source>
        <comment>Title for the error message</comment>
        <translation type="vanished">Dateiladen Fehlgeschlagen</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="534"/>
        <source>Not a valid WAV file. The file you have chosen is either corrupted or does not contain a WAV header.</source>
        <comment>This message appears when users select an audio file that isn&apos;t really a WAV.</comment>
        <translation>Fichier .WAV non valide. Le fichier choisis est peut-être corrompu ou n&apos;est pas un .WAV.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="534"/>
        <source>Incompatible bits per sample. The file you have chosen needs to have a bits per sample of 8 or 16.</source>
        <comment>This message appears when users select a WAV file that doesn&apos;t have 8 or 16 bits per sample.</comment>
        <translation>Incompatibilitée du bit par sample. Le fichier choisis doit avoir un bit par samble de 8 ou 16.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="536"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Nintendo BCWAV Audio Files (*.bcwav *cwav)</source>
        <translation type="vanished">Nintendo BCWAV Audiodatei (*.bcwav *cwav)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="561"/>
        <source>SFX File Selection</source>
        <comment>Dialog title for selecting SFX files.</comment>
        <translation>Selection du fichier SFX</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="564"/>
        <source>WAV Input File Selection</source>
        <comment>Dialog title for selecting WAV files for conversion.</comment>
        <translation>Sélection du fichier WAV</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="567"/>
        <source>BGM File Selection</source>
        <comment>Dialog title for selecting BGM files.</comment>
        <translation>Selection du fichier BGM</translation>
    </message>
    <message>
        <source>WARNING: Your selected .bcwav file is over 1 second long. The file will still be included in the theme, but may not play correctly on 3DS hardware.</source>
        <comment>Warns users through a tooltip icon near the title if they try to select a WAV file as an SFX that&apos;s too long.</comment>
        <translation type="vanished">HINWEIS: Ihre ausgewählte bcwav Datei ist über 1 Sekunde zu lang. Die Datei wurde noch in das Theme hinzufügt, aber darf nicht richtig auf das 3DS Gerät abspielen.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="563"/>
        <source>WAV Audio Files (*.wav)</source>
        <translation>Fichier audio WAV (*.wav)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="533"/>
        <source>Failed to load file</source>
        <comment>Title for WAV loading error message</comment>
        <translation>Erreur de chargement du fichier</translation>
    </message>
    <message>
        <location filename="../src/dock/audiopicker.cpp" line="533"/>
        <source>Wrong Bits per Sample</source>
        <comment>Title for WAV loading error message</comment>
        <translation>Mauvais Bits par Sample</translation>
    </message>
    <message>
        <source>Nintendo BCSTM Audio Files (*.bcstm *cstm)</source>
        <translation type="vanished">Nintendo BCSTM Audiodatei (*.bcstm *cstm)</translation>
    </message>
</context>
<context>
    <name>AudioWidget</name>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="124"/>
        <source>rstmcpp could not be found. Audio file conversion is not possible without it.</source>
        <comment>This message is in a tooltip in an icon in the convert button if the program can&apos;t find rstmcpp.</comment>
        <translation>rstmcpp peut ne pas être trouvé. La conversion des fichiers audio est impossible sans.</translation>
    </message>
    <message>
        <source>Nintendo BCWAV Audio Files (*.bcwav *cwav)</source>
        <translation type="vanished">Nintendo BCWAV Fichiers Audio (*.bcwav *cwav)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="453"/>
        <source>Select BCSTM/BCWAV Destination</source>
        <comment>Title for the file dialog when selecting the destination path for audio conversion.</comment>
        <translation>Sélectionnez une destination pour les fichiers BCSTM/BCWAV</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="486"/>
        <source>Converting...</source>
        <comment>Indicates in a message box that the audio is being converted.</comment>
        <translation>Conversion...</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="505"/>
        <source>Audio Conversion Results</source>
        <comment>Title for the messagebox displaying the results.</comment>
        <translation>Résultats de la Conversion Audio</translation>
    </message>
    <message>
        <source>%s file successfully converted.</source>
        <comment>Message to display when audio conversion succeeds.</comment>
        <translation type="vanished">%s Datei erfolgreich konvertiert.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="505"/>
        <source>%1 file successfully converted.</source>
        <comment>Message to display when audio conversion succeeds.</comment>
        <translation>%1 fichier convertis avec succès.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="507"/>
        <source>Audio conversion failed.</source>
        <comment>Messagebox gets displayed when audio conversion fails.</comment>
        <translation>Conversion Audio échouée.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="565"/>
        <source>Source File</source>
        <comment>Title for the audio converter input file.</comment>
        <translation>Fichier Source</translation>
    </message>
    <message>
        <source>Source WAV file to convert. Loop values are in samples.</source>
        <comment>Tooltip that appears when hovering over the title icon for the coverter.</comment>
        <translation type="vanished">Quelle WAV Datei zu konvertieren. Loopwerte sind in Samples.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="569"/>
        <source>Destination:</source>
        <comment>Text indicating where the output selection for the audio converter apppears.</comment>
        <translation>Destination:</translation>
    </message>
    <message>
        <source>(No file selected)</source>
        <comment>Tooltip that shows up when no destination has been selected for the audio converter.</comment>
        <translation type="vanished">(Keine Datei ausgewählt)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="587"/>
        <source>Format:</source>
        <comment>Text in the audio converter that indicates where the options for changing the converter format are.</comment>
        <translation>Format:</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="592"/>
        <source>Assign to:</source>
        <comment>Text in the audio converter that indicates where the options for changing the audio assignment start.</comment>
        <translation>Assigner à:</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="595"/>
        <source>Do not assign</source>
        <comment>Initial option in the combobox for assigning the bgm after conversion.</comment>
        <translation>Ne rien assigner</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="598"/>
        <source>Do not assign</source>
        <comment>Initial option in the combobx for assigning the sfx after conversion.</comment>
        <translation>Ne rien assigner</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="603"/>
        <source>Convert</source>
        <comment>Button for starting audio conversion.</comment>
        <translation>Convertis</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="606"/>
        <source>Converter</source>
        <comment>Title for audio converter accordion.</comment>
        <translation>Convertisseur</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="606"/>
        <source>Converts .wav files to .bcstm or .bcwav.</source>
        <comment>Tooltip for audio converter accordion</comment>
        <translation>Convertis les fichiers .wav en .bcstm ou .bcwav.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="630"/>
        <source>Background music track</source>
        <comment>Tooltip describes what the bgm audiopicker is for.</comment>
        <translation>Piste de musique d&apos;arrière-plan</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="633"/>
        <source>Background Music</source>
        <comment>Title for BGM accordion</comment>
        <translation>Musique d&apos;arrière-plan</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="633"/>
        <source>Looping music track that plays in the background. In .bcstm/.cstm format.</source>
        <comment>Tooltip that appears in the Background Music accordion.</comment>
        <translation>Boucle la musique jouée en arrière-plan. Au format .bcstm/.cstm.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="648"/>
        <source>SFX Limit</source>
        <comment>Title for SFX limit section</comment>
        <translation>Limite SFX</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="669"/>
        <source>The total size of all the SFXes in this theme is over the 183KB limit. Your theme may not have sound effects on deploy.</source>
        <comment>Tooltip warning when users have a total SFX size &gt; 183KB.</comment>
        <translation>La taille totale des fichiers SFX dans le thème est au-dessus de la limite de 183Ko. Une fois déployé, votre thème peut ne pas avoir d&apos;effets sonores.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="685"/>
        <source>Triggering Sound Effects</source>
        <comment>Title for sfx detailed help</comment>
        <translation>Effets sonores déclenchés</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="685"/>
        <source>Launch</source>
        <translation>Lancer</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="687"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="688"/>
        <source>Folder (On real devices, the folder SFX can also be played while clicking on certain buttons, not just for creating folders.)</source>
        <translation>Dossier (Sur l&apos;appareil physique, l&apos;effet sonore des dossiers peut aussi être joué en cliquant sur certains boutons, pas juste à la création de dossiers.)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="689"/>
        <source>Frame 0 - 2 (Plays while scrolling/dragging)</source>
        <translation>Image 0 - 2 (Joue quand défilement/glisse)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="684"/>
        <source>SFX Help</source>
        <comment>Window title for SFX detailed help</comment>
        <translation>SFX Aide</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="28"/>
        <source>(No file selected)</source>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="566"/>
        <source>Source WAV file to convert. Loop values are in samples. Please note that WAV files must be in 8 or 16-bit encoding. For best results, use stereo channel WAVs. You can make the necessary conversions in programs like Audacity or ffmpeg.</source>
        <comment>Tooltip that appears when hovering over the title icon for the coverter.</comment>
        <translation>Source.WAV fichier à convertir. Les valeurs de boucles sont en samples. Veuillez noter que les fichiers WAV doivent êtres en encodage 8 ou 16 bits. Pour de meilleurs résultats, utilisez un canal stéréo. Vous pouvez faire la conversion via des logiciels comme Audacity ou ffmpeg.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="692"/>
        <source>Cursor</source>
        <comment>Cursor audio title</comment>
        <translation>Curseur</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="693"/>
        <source>Sound that plays when you move the cursor.</source>
        <comment>Tooltip for the cursor audio picker.</comment>
        <translation>Son joué quand le curseur se déplace.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="699"/>
        <source>Launch</source>
        <comment>Launch audio title</comment>
        <translation>Lancer</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="700"/>
        <source>Sound that plays when opening an application. Click for more details.</source>
        <comment>Tooltip for the launch audio picker.</comment>
        <translation>Son joué quand une application est lancée. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="708"/>
        <source>Sound that plays when creating a folder. Click for more details.</source>
        <comment>Tooltip for the folder audio picker.</comment>
        <translation>Son joué quand un dossier est créé. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="716"/>
        <source>Sound that plays when closing an application. Click for more details.</source>
        <comment>Tooltip for the close sound audio picker.</comment>
        <translation>Son joué quand une application se ferme. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="724"/>
        <location filename="../src/dock/audiowidget.cpp" line="732"/>
        <location filename="../src/dock/audiowidget.cpp" line="740"/>
        <source>Sound that plays when scrolling between bottom screens. Applies to any bottom screen frame type. Click for more details.</source>
        <comment>Tooltip for page scrolling sound audio picker.</comment>
        <translation>Son joué lors du déplacement de l&apos;écran du bas. S&apos;applique a n&apos;importe quel type de fond d&apos;écran. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="748"/>
        <source>Sound that plays when opening the 3DS. In this preview, it will play when Kame Editor receives focus.</source>
        <comment>Tooltip for open lid audio picker.</comment>
        <translation>Son joué à l&apos;ouverture de la 3DS. Dans cette preview, il sera joué quand vous revenez sur Kame Editor en premier plan  (ex: quand vous passer d&apos;une app tiers vers Kame Editor).</translation>
    </message>
    <message>
        <source>Sound that plays when opening an application.</source>
        <comment>Tooltip for the launch audio picker.</comment>
        <translation type="vanished">Schall die abspielt wenn Sie ein Programm starten.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="707"/>
        <source>Folder</source>
        <comment>Folder audio title</comment>
        <translation>Dossier</translation>
    </message>
    <message>
        <source>Sound that plays when creating a folder.</source>
        <comment>Tooltip for the folder audio picker.</comment>
        <translation type="vanished">Schall spielt ab wenn Sie ein neue Verzeichnis erstellen.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="715"/>
        <source>Close</source>
        <comment>Close audio title</comment>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>Sound that plays when closing an application.</source>
        <comment>Tooltip for the close sound audio picker.</comment>
        <translation type="vanished">Schall spielt ab wenn Sie ein Programm beenden.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="723"/>
        <source>Frame 0</source>
        <comment>Frame 0 audio title</comment>
        <translation>Image 0</translation>
    </message>
    <message>
        <source>Sound that plays when scrolling between bottom screens. Applies to any bottom screen frame type.</source>
        <comment>Tooltip for page scrolling sound audio picker.</comment>
        <translation type="vanished">Schall spielt ab wenn Sie zwischen untere Bildschirme scrollen. Gilt für alle Arten von unteres Bildschirm Rahmen.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="731"/>
        <source>Frame 1</source>
        <comment>Frame 1 audio title</comment>
        <translation>Image 1</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="739"/>
        <source>Frame 2</source>
        <comment>Frame 2 audio title</comment>
        <translation>Image 2</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="747"/>
        <source>Open Lid</source>
        <comment>Open lid audio title</comment>
        <translation>Ouverture de l&apos;écran</translation>
    </message>
    <message>
        <source>Sound that plays when opening the 3DS.</source>
        <comment>Tooltip for open lid audio picker.</comment>
        <translation type="vanished">Schall die abspielt als Sie das 3DS aufmacht.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="753"/>
        <source>Sound Effects</source>
        <comment>Title for SFX accordion.</comment>
        <translation>Effets sonores</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="753"/>
        <source>Sound effects for various theme actions. In .bcwav/.cwav format.</source>
        <comment>Tooltip for SFX accordion.</comment>
        <translation>Effets sonores pour différentes actions dans le thème. Au format .bcwav/.cwav.</translation>
    </message>
    <message>
        <location filename="../src/dock/audiowidget.cpp" line="559"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
</context>
<context>
    <name>Close</name>
    <message>
        <source>Close</source>
        <translation type="vanished">Fermer</translation>
    </message>
</context>
<context>
    <name>ColorDialog</name>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="14"/>
        <source>Select Color</source>
        <translation>Sélection des couleurs</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="30"/>
        <source>Recently Used Colors</source>
        <translation>Couleurs utilisées récemment</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="116"/>
        <source>Saturation</source>
        <translation>Saturation</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="123"/>
        <source>Hue</source>
        <translation>Teinte</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="140"/>
        <source>Hex</source>
        <translation>Hex</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="147"/>
        <source>Blue</source>
        <translation>Bleu</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="184"/>
        <source>Value</source>
        <translation>Valeur</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="191"/>
        <source>Green</source>
        <translation>Vert</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="198"/>
        <source>Alpha</source>
        <translation>Alpha</translation>
    </message>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.ui" line="205"/>
        <source>Red</source>
        <translation>Rouge</translation>
    </message>
</context>
<context>
    <name>ColorWidget</name>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="914"/>
        <source>Dark</source>
        <comment>Cursor dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="917"/>
        <source>Main</source>
        <comment>Cursor main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="920"/>
        <source>Light</source>
        <comment>Cursor light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="923"/>
        <source>Glow</source>
        <comment>Cursor glow color title</comment>
        <translation>Luminescence</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="28"/>
        <source>Cursor</source>
        <comment>Title for cursor color accordion.</comment>
        <translation>Curseur</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="926"/>
        <source>Colors for the bottom screen cursor.</source>
        <comment>Tooltip for cursor color accordion.</comment>
        <translation>Couleurs du curseur de l&apos;écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="956"/>
        <source>Dark</source>
        <comment>3D folder dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="959"/>
        <source>Main</source>
        <comment>3D folder main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="962"/>
        <source>Light</source>
        <comment>3D folder light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="965"/>
        <source>Shadow</source>
        <comment>3D folder shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="29"/>
        <source>3D Folder</source>
        <comment>Title for 3D Folder accordion.</comment>
        <translation>Dossier 3D</translation>
    </message>
    <message>
        <source>Colors for the 3D folder in the top screen.</source>
        <comment>Tooltip for 3D folder accordion.</comment>
        <translation type="vanished">Farbe für das 3D Verzeichnis in obere Bildschirm.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1004"/>
        <source>Dark</source>
        <comment>File dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1007"/>
        <source>Main</source>
        <comment>File main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1010"/>
        <source>Light</source>
        <comment>File light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1013"/>
        <source>Shadow</source>
        <comment>File shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="30"/>
        <source>File Frames</source>
        <comment>Title for file frames accordion.</comment>
        <translation>Cadres des fichiers</translation>
    </message>
    <message>
        <source>Colors for the frame around the file icons in the bottom screen.</source>
        <comment>Tooltip for file frames accordion.</comment>
        <translation type="vanished">Farbe für den Rahmen um die Dateiicons in untere Bildschirm.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="969"/>
        <source>Colors for the 3D folder in the top screen. Click for more details.</source>
        <comment>Tooltip for 3D folder accordion.</comment>
        <translation>Couleurs du dossier 3D sur l’écran supérieur. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="978"/>
        <source>3D Folder Colors</source>
        <comment>Title for 3D folder color detailed help</comment>
        <extracomment>3D folder color detailed help</extracomment>
        <translation>Couleurs de dossiers en 3D</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="981"/>
        <source>3D Folder Colors Help</source>
        <comment>Window title for 3D folder colors detailed help</comment>
        <translation>Aide pour les couleurs de dossiers 3D</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1017"/>
        <source>Colors for the frame around the file icons in the bottom screen. Click for more details.</source>
        <comment>Tooltip for file frames accordion.</comment>
        <translation>Couleurs du cadre entourant les icônes de fichiers sur l’écran inférieur. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1026"/>
        <source>File Frames Colors</source>
        <comment>Title for file frames color detailed help</comment>
        <extracomment>File frames color detailed help</extracomment>
        <translation>Couleur des cadres des fichiers</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="979"/>
        <location filename="../src/dock/colorwidget.cpp" line="1026"/>
        <source>Top Screen Preview</source>
        <translation>Aperçu de l&apos;écran supérieur</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="980"/>
        <source>Default Folder Colors (Only visible when folder textures are not used)</source>
        <translation>Couleurs de dossier par défaut (visibles uniquement lorsque les textures de dossier ne sont pas utilisées)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="981"/>
        <source>Opened Folder Colors (Only visible when folder textures are not used)</source>
        <translation>Couleurs des dossiers ouverts (visible uniquement lorsque les textures de dossier ne sont pas utilisées)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1028"/>
        <source>Folder File Colors (Default and Opened)</source>
        <translation>Couleurs des fichiers des dossiers (par défaut et ouvert)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1029"/>
        <source>File Frames Colors Help</source>
        <comment>Window title for file frames colors detailed help</comment>
        <translation>Aide pour les couleurs des cadres des fichiers</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1029"/>
        <source>File Frame Colors (Only visible on zoom levels where the corresponding large or small file textures are not used)</source>
        <translation>Couleurs des cadres de fichiers (visibles uniquement aux niveaux de zoom où les textures de fichiers correspondantes — grandes ou petites — ne sont pas utilisées)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1052"/>
        <source>Dark</source>
        <comment>Arrow button base dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1055"/>
        <source>Main</source>
        <comment>Arrow button base main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1058"/>
        <source>Light</source>
        <comment>Arrow button base light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1061"/>
        <source>Shadow</source>
        <comment>Arrow button base shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="31"/>
        <source>Arrow Buttons (Base)</source>
        <comment>Title for Arrow Buttons (Base) accordion.</comment>
        <translation>Boutons fléchés (base)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1066"/>
        <source>Background colors for the arrow buttons in the bottom screen.</source>
        <comment>Tooltip for Arrow Buttons (Base) accordion.</comment>
        <translation>Couleurs d’arrière-plan des boutons fléchés sur l’écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1096"/>
        <source>Border</source>
        <comment>Border color title</comment>
        <translation>Bords</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1099"/>
        <source>Unpressed</source>
        <comment>Unpressed color title</comment>
        <translation>Non pressé</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1102"/>
        <source>Pressed</source>
        <comment>Pressed color title</comment>
        <translation>Pressé</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="32"/>
        <source>Arrow Buttons (Arrow)</source>
        <comment>Title for Arrow Buttons (Arrow) accordion.</comment>
        <translation>Boutons fléchés (Flèche)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="416"/>
        <source>Failed to load palette</source>
        <comment>Title for loading palette error message</comment>
        <translation>Échec du chargement de la palette</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="417"/>
        <source>Not a valid palette. The file you have chosen is either corrupted or does not contain valid palette data.</source>
        <translation>Palette non valide. Le fichier que vous avez choisi est soit corrompu, soit ne contient pas de données de palette valides.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="419"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="439"/>
        <location filename="../src/dock/colorwidget.cpp" line="875"/>
        <source>(No file selected)</source>
        <comment>Palette file path text.</comment>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="459"/>
        <source>(Not applicable for this palette)</source>
        <comment>Combo box warning that the selected palette does not apply to any color sets.</comment>
        <translation>(Non applicable pour cette palette)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="411"/>
        <source>Load Palette File...</source>
        <comment>Dialog title when choosing to load a color palette.</comment>
        <translation>Charger un fichier de palette...</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="508"/>
        <source>Save Palette...</source>
        <comment>Dialog title when saving palette colors.</comment>
        <translation>Enregistrer la palette...</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="871"/>
        <source>Palette Files (*.pal)</source>
        <translation>Fichiers de palette (*.pal)</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="890"/>
        <source>Assign to:</source>
        <comment>Assign to palette text.</comment>
        <translation>Attribuer à :</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="897"/>
        <source>Apply</source>
        <comment>palette accordion apply button text</comment>
        <translation>Appliquer</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="900"/>
        <source>Palette Management</source>
        <comment>Title for palette accordion.</comment>
        <translation>Gestion des palettes</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="900"/>
        <source>Color palette management.</source>
        <comment>Tooltip for palette accordion.</comment>
        <translation>Gestion de la palette de couleurs.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1105"/>
        <source>Colors for the icon on the arrow buttons in the bottom screen.</source>
        <comment>Tooltip for Arrow Buttons (Arrow) accordion.</comment>
        <translation>Couleurs de l’icône figurant sur les boutons fléchés de l’écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1132"/>
        <source>Open Button</source>
        <comment>Title for Open button.</comment>
        <translation>Bouton Ouvrir</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1136"/>
        <source>Text Shadow Position</source>
        <comment>Text shadow position title for open button.</comment>
        <translation>Position de l&apos;ombre du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1142"/>
        <source>Dark</source>
        <comment>Open button dark color title.</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1145"/>
        <source>Main</source>
        <comment>Open button main color title.</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1148"/>
        <source>Light</source>
        <comment>Open button light color title.</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1151"/>
        <source>Shadow</source>
        <comment>Open button shadow color title.</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1156"/>
        <source>Glow</source>
        <comment>Open button glow color title.</comment>
        <translation>Luminescence</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1160"/>
        <source>Text Shadow</source>
        <comment>Open button text shadow color title.</comment>
        <translation>Ombre portée du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1163"/>
        <source>Text Main</source>
        <comment>Open button text main color title.</comment>
        <translation>Texte Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1166"/>
        <source>Text Selected</source>
        <comment>Open button text selected color title.</comment>
        <translation>Texte Sélectionné</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1169"/>
        <source>Close Button</source>
        <comment>Title for Close Button</comment>
        <translation>Bouton Fermer</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1173"/>
        <source>Text Shadow Position</source>
        <comment>Text shadow position title for close button.</comment>
        <translation>Position de l&apos;ombre du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1179"/>
        <source>Dark</source>
        <comment>Close button dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1182"/>
        <source>Main</source>
        <comment>Close button main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1185"/>
        <source>Light</source>
        <comment>Close button light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1188"/>
        <source>Shadow</source>
        <comment>Close button shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1193"/>
        <source>Glow</source>
        <comment>Close button glow color title</comment>
        <translation>Luminescence</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1197"/>
        <source>Text Shadow</source>
        <comment>Close button text shadow color title</comment>
        <translation>Ombre portée du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1200"/>
        <source>Text Main</source>
        <comment>Close button text main color title</comment>
        <translation>Texte Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1203"/>
        <source>Text Selected</source>
        <comment>Close button text selected color title</comment>
        <translation>Texte Sélectionné</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="33"/>
        <source>Open/Close Buttons</source>
        <comment>Title for Open/Close Buttons accordion</comment>
        <translation>Boutons Ouvrir/Fermer</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1206"/>
        <source>Colors for the bottom buttons in the bottom screen.</source>
        <comment>Tooltip for Open/Close Buttons accordion</comment>
        <translation>Couleurs des boutons situés sur l’écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1288"/>
        <source>Main</source>
        <comment>Game text main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1291"/>
        <source>Light</source>
        <comment>Game text light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1295"/>
        <source>Shadow</source>
        <comment>Game text shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1300"/>
        <source>Text</source>
        <comment>Game text text color title</comment>
        <translation>Texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="34"/>
        <source>Game Text</source>
        <comment>Title for game text accordion</comment>
        <translation>Texte de jeu</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1303"/>
        <source>Colors for the tooltip that appears above bottom screen icons on the highest zoom level. Click for more details.</source>
        <comment>Tooltip for game text accordion</comment>
        <translation>Couleurs de l’info-bulle qui s’affiche au-dessus des icônes de l’écran inférieur au niveau de zoom maximal. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1312"/>
        <source>Game Text Colors</source>
        <comment>Title for game text color detailed help</comment>
        <extracomment>Game text colors detailed help</extracomment>
        <translation>Couleurs du texte de jeu</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1313"/>
        <source>Game Text</source>
        <translation>Texte de jeu</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1361"/>
        <location filename="../src/dock/colorwidget.cpp" line="1432"/>
        <source>Select any folder.</source>
        <translation>Sélectionnez n’importe quel dossier.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1491"/>
        <source>Top Corner Buttons</source>
        <translation>Boutons des coins supérieurs</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1594"/>
        <source>Demo Text</source>
        <translation>Texte de démonstration</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1595"/>
        <source>Only appears when certain items are selected. In this preview, any file icon will have a demo text, but not every app on a real device has a demo text.</source>
        <translation>N’apparaît que lorsque certains éléments sont sélectionnés. Dans cet aperçu, chaque icône de fichier s’accompagne d’un texte de démonstration ; toutefois, sur un appareil réel, ce texte n’est pas présent pour toutes les applications.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1314"/>
        <source>Game Text Colors Help</source>
        <comment>Window title for game text colors detailed help</comment>
        <translation>Aide pour les couleurs du texte de jeux</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1314"/>
        <source>Only visible on the largest zoom level. Click to change it.</source>
        <translation>Visible uniquement au niveau de zoom maximal. Cliquez pour le modifier.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1352"/>
        <source>Colors for the bottom screen when you open a folder. Click for more details.</source>
        <comment>Tooltip for folder view accordion.</comment>
        <translation>Couleurs de l’écran inférieur lors de l’ouverture d’un dossier. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1361"/>
        <location filename="../src/dock/colorwidget.cpp" line="1432"/>
        <source>Displaying Folder View and Back Button Colors</source>
        <comment>Title for folder view and back button colors detailed help</comment>
        <extracomment>Folder view and back button colors detailed help</extracomment>
        <translation>Affichage des couleurs de la vue Dossier et du bouton Retour</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1362"/>
        <location filename="../src/dock/colorwidget.cpp" line="1433"/>
        <source>Folder View and Back Button Colors Help</source>
        <comment>Window title for folder view and back button colors detailed help</comment>
        <translation>Aide pour les couleurs de l’affichage dans les dossiers et du bouton Retour</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1362"/>
        <location filename="../src/dock/colorwidget.cpp" line="1433"/>
        <source>Click on the open button.</source>
        <translation>Cliquez sur le bouton Ouvrir.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1419"/>
        <source>Colors for the folder view back button. Click for more details.</source>
        <comment>Tooltip for folder back button accordion.</comment>
        <translation>Couleurs du bouton retour dans la vue des dossiers. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1481"/>
        <source>Colors for the corner buttons in the top screen. Click for more details.</source>
        <comment>Tooltip for top corner buttons accordion</comment>
        <translation>Couleurs des boutons situés dans les coins de l’écran supérieur. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1490"/>
        <source>Top Corner Button Colors</source>
        <comment>Title for top corner button colors detailed help</comment>
        <extracomment>Top corner button colors detailed help</extracomment>
        <translation>Couleur des boutons des coins supérieurs</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1492"/>
        <source>Top Corner Button Colors Help</source>
        <comment>Window title for top corner button colors detailed help</comment>
        <translation>Aide pour les boutons des coins supérieurs</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1492"/>
        <source>In this preview, select any folder or empty slot to see them.</source>
        <translation>Dans cet aperçu, sélectionnez n’importe quel dossier ou emplacement vide pour les afficher.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1586"/>
        <source>Colors for the text that appears at the bottom of the top screen when certain apps in the bottom screen are selected. Click for more details.</source>
        <comment>Tooltip for demo text accordion.</comment>
        <translation>Couleurs du texte qui s&apos;affiche en bas de l&apos;écran supérieur lorsque certaines applications sont sélectionnées sur l&apos;écran inférieur. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1593"/>
        <source>Demo Text Colors</source>
        <comment>Title for demo text color detailed help</comment>
        <extracomment>Demo text colors detailed help</extracomment>
        <translation>Couleurs de texte de démonstration</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1595"/>
        <source>Demo Text Colors Help</source>
        <comment>Window title for demo text colors detailed help</comment>
        <translation>Aide pour les couleurs du texte de démonstration</translation>
    </message>
    <message>
        <source>Colors for the tooltip that appears above bottom screen icons on the highest zoom level.</source>
        <comment>Tooltip for game text accordion</comment>
        <translation type="vanished">Farbe für den Tooltip der über den untere Bildschirmicons auf höchste Dateiskalierung erscheint.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1339"/>
        <source>Dark</source>
        <comment>Folder view dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1342"/>
        <source>Main</source>
        <comment>Folder view main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1345"/>
        <source>Light</source>
        <comment>Folder view light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1348"/>
        <source>Shadow</source>
        <comment>Folder view shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="35"/>
        <source>Folder View</source>
        <comment>Title for folder view accordion.</comment>
        <translation>Vue du Dossier</translation>
    </message>
    <message>
        <source>Colors for the bottom screen when you open a folder.</source>
        <comment>Tooltip for folder view accordion.</comment>
        <translation type="vanished">Farbe für untere Bildschirm als Sie ein Verzeichnis öffnen.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1386"/>
        <source>Text Shadow Position</source>
        <comment>Text shadow position for folder back button.</comment>
        <translation>Position de l&apos;ombre du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1392"/>
        <source>Dark</source>
        <comment>Folder back button dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1395"/>
        <source>Main</source>
        <comment>Folder back button main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1398"/>
        <source>Light</source>
        <comment>Folder back button light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1401"/>
        <source>Shadow</source>
        <comment>Folder back button shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1406"/>
        <source>Glow</source>
        <comment>Folder back button glow color title</comment>
        <translation>Luminescence</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1410"/>
        <source>Text Shadow</source>
        <comment>Folder back button text shadow color title</comment>
        <translation>Ombre portée du texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1413"/>
        <source>Text Main</source>
        <comment>Folder back button text main color title</comment>
        <translation>Texte Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1416"/>
        <source>Text Selected</source>
        <comment>Folder back button text selected color title</comment>
        <translation>Texte Sélectionné</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="36"/>
        <source>Folder Back Button</source>
        <comment>Title for folder back button accordion.</comment>
        <translation>Bouton Retour de dossier</translation>
    </message>
    <message>
        <source>Colors for the folder view back button.</source>
        <comment>Tooltip for folder back button accordion.</comment>
        <translation type="vanished">Farbe für den Verzeichnisansicht Zurückknopf.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1468"/>
        <source>Main</source>
        <comment>Top corner button main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1471"/>
        <source>Light</source>
        <comment>Top corner button light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1475"/>
        <source>Shadow</source>
        <comment>Top corner button shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1478"/>
        <source>Text</source>
        <comment>Top corner button text color title</comment>
        <translation>Texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="37"/>
        <source>Top Corner Buttons</source>
        <comment>Title for top corner buttons accordion</comment>
        <translation>Boutons des coins supérieurs</translation>
    </message>
    <message>
        <source>Colors for the corner buttons in the top screen.</source>
        <comment>Tooltip for top corner buttons accordion</comment>
        <translation type="vanished">Farbe für Eckeknöpfe in obere Bildschirm.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1516"/>
        <source>Dark</source>
        <comment>Bottom corner button dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1519"/>
        <source>Main</source>
        <comment>Bottom corner button main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1522"/>
        <source>Light</source>
        <comment>Bottom corner button light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1525"/>
        <source>Shadow</source>
        <comment>Bottom corner button shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1529"/>
        <source>Icon Main</source>
        <comment>Bottom corner button icon main color title</comment>
        <translation>Icône Principale</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1532"/>
        <source>Icon Light</source>
        <comment>Bottom corner button icon light color title</comment>
        <translation>Icône Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1535"/>
        <source>Icon Text Main</source>
        <comment>Bottom corner button icon text main color title</comment>
        <translation>Icône Texte Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="38"/>
        <source>Bottom Corner Buttons</source>
        <comment>Title for bottom corner buttons accordion.</comment>
        <translation>Boutons des coins inférieurs</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1539"/>
        <source>Colors for the corner buttons on the bottom screen.</source>
        <comment>Tooltip for bottom corner buttons accordion.</comment>
        <translation>Couleurs des boutons situés dans les coins de l’écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1580"/>
        <source>Main</source>
        <comment>Demo text main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="1583"/>
        <source>Text</source>
        <comment>Demo text text color title</comment>
        <translation>Texte</translation>
    </message>
    <message>
        <location filename="../src/dock/colorwidget.cpp" line="39"/>
        <source>Demo Text</source>
        <comment>Title for demo text accordion.</comment>
        <translation>Texte de démonstration</translation>
    </message>
    <message>
        <source>Colors for the text that appears at the bottom of the top screen when certain apps in the bottom screen are selected.</source>
        <comment>Tooltip for demo text accordion.</comment>
        <translation type="vanished">Farbe für den Text der erscheint auf der untere Seite von der obere Bildschirm wenn manche Programme in untere Bildschirm ausgewählt sind.</translation>
    </message>
</context>
<context>
    <name>ConsoleMenu</name>
    <message>
        <source>Load Theme Archive (Not Implemented)</source>
        <translation type="vanished">Themenarchiv laden (Nicht entwickelt)</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="388"/>
        <source>Deploy</source>
        <translation>Déployer</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="37"/>
        <source></source>
        <comment>The three buttons at the bottom of the console. They change when you click on the middle source button. There are three modes: Source 1 - contains options for creating a new theme or loading a theme source file Source 2 - contains options for saving theme source files Deploy - contains options for deploying theme files</comment>
        <translatorcomment>Les trois boutons situés en bas de la console. Ils changent lorsque vous cliquez sur le bouton central, « Source ». Il existe trois modes : « Source 1 » – propose des options pour créer un nouveau thème ou charger un fichier source de thème ; « Source 2 » – propose des options pour enregistrer des fichiers sources de thème ; « Déployer » – propose des options pour déployer des fichiers de thème.</translatorcomment>
        <translation></translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="298"/>
        <location filename="../src/consolemenu.cpp" line="431"/>
        <location filename="../src/consolemenu.cpp" line="500"/>
        <location filename="../src/consolemenu.cpp" line="539"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Deploy Theme Archive</source>
        <translation type="vanished">Themenarchiv deployen</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="67"/>
        <source>Theme has unsaved changes</source>
        <comment>Title for the dialog</comment>
        <translation>Le thème a des changements non sauvegardés</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="206"/>
        <source>Create New Theme</source>
        <comment>Display a tooltip when hovering over the New button.</comment>
        <translation>Créer un nouveau thème</translation>
    </message>
    <message>
        <source>Source</source>
        <comment>Display a tooltip when hovering over the Source button.</comment>
        <translation type="vanished">Quelle</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="208"/>
        <source>Load Theme Source</source>
        <comment>Display a tooltip when hovering over the Load button.</comment>
        <translation>Charger source de Thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="68"/>
        <source>The current theme has unsaved changes. Would you like to save them before loading or starting a new one?</source>
        <comment>Asks the user whether or not they want to save the current theme before creating a new theme.</comment>
        <translation>Le thème actuel comporte des modifications non enregistrées. Souhaitez-vous les enregistrer avant d’en charger un autre ou d’en créer un nouveau ?</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="320"/>
        <source>Save Source File</source>
        <comment>Display a tooltip when hovering over the save button</comment>
        <translation>Enregistrer le fichier source</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="321"/>
        <source>Save Source File As...</source>
        <comment>Display a tooltip when hovering over the save as button</comment>
        <translation>Enregistrer le fichier source sous…</translation>
    </message>
    <message>
        <source>Load Theme Archive (Not Implemented)</source>
        <comment>Display a tooltip when hovering over the load button (deploy)</comment>
        <translation type="vanished">Themenarchiv laden (Nicht entwickelt)</translation>
    </message>
    <message>
        <source>Deploy</source>
        <comment>Display a tooltip when hovering over the middle button for toggling sections</comment>
        <translation type="vanished">Deployen</translation>
    </message>
    <message>
        <source>The current theme has unsaved changes. Would you like to save them before loading or starting a new one?</source>
        <comment>Asks the user whether or not they want to save the current theme before loading a theme source file.</comment>
        <translation type="vanished">Das jetzige Theme hat ungespeicherte Veränderungen. Möchten Sie sie speichern vor Sie neue Theme erstellen oder laden?</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="287"/>
        <location filename="../src/consolemenu.cpp" line="420"/>
        <source>Kame Editor</source>
        <comment>Titlebar for deploying progress dialog.</comment>
        <translation>Kame Editor</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="421"/>
        <source>Deploying...</source>
        <comment>Click on the deploy button. Indicates the theme is being deployed in a progress dialog.</comment>
        <translation>Déploiement...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="430"/>
        <source>Theme Required Fields Missing</source>
        <comment>Displays a warning message when trying to click on the deploy button and some required fields are missing.</comment>
        <translation>Champs obligatoires manquants dans le thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="297"/>
        <location filename="../src/consolemenu.cpp" line="430"/>
        <source>kame-tools Missing</source>
        <comment>In the same warning message as the previous item. Displayed if kame-tools is not found in the PATH variable.</comment>
        <translation>kame-tools manquant</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="207"/>
        <source>Source Menu: Manage source files used by Kame Editor. - Click here to toggle more menus.</source>
        <comment>Display a tooltip when hovering over the Source button.</comment>
        <translation>Menu Sources : Gérer les fichiers sources utilisés par Kame Editor. – Cliquez ici pour afficher ou masquer d’autres menus.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="267"/>
        <source>Import Theme from Folder...</source>
        <comment>Dialog when choosing theme folder for import.</comment>
        <translation>Importer un thème depuis dossier...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="288"/>
        <source>Importing...</source>
        <comment>Click on the load (import) button. Indicates the theme is being imported in a progress dialog.</comment>
        <translation>Importation...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="297"/>
        <source>kame-tools Version</source>
        <comment>Displays a warning message when trying to click on the load button and kame-tools is &lt; v1.3.1.</comment>
        <translation>Version de kame-tools</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="334"/>
        <source>Deploy Menu: Manage theme files used on an actual 3DS. - Click here to toggle more menus.</source>
        <comment>Display a tooltip when hovering over the middle button for toggling sections</comment>
        <translation>Menu Déploiement: Gérez les fichiers de thème utilisés sur une véritable console 3DS. - Cliquez ici pour afficher ou masquer d&apos;autres menus.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="379"/>
        <source>Deploy Theme Folder...</source>
        <comment>Dialogue title when choosing to deploy a theme to a folder.</comment>
        <translation>Déployer le dossier du thème...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="387"/>
        <source>Theme Files Already Exist</source>
        <comment>Title for message box warning users deploy folder already contains theme files</comment>
        <translation>Fichiers du thème déjà existants</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="387"/>
        <source>The folder you have chosen for theme deploy already contains theme files. These files will be overwritten if you deploy your current theme. Continue with theme deploy anyways?</source>
        <translation>Le dossier que vous avez choisi pour le déploiement du thème contient déjà des fichiers de thème. Ces fichiers seront écrasés si vous procédez au déploiement de votre thème actuel. Souhaitez-vous tout de même poursuivre le déploiement du thème ?</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="389"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="447"/>
        <source>Theme has an autosave file</source>
        <comment>Title for the autosave detected dialog</comment>
        <translation>Le thème a un fichier de sauvegarde automatique</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="448"/>
        <source>The current theme has an autosave file. Would you like to load it? If you load it, the original file will still be intact, but the autosave file will disappear if you close it without saving it. The autosave file will be deleted if you choose not to open it.</source>
        <comment>Asks the user whether or not they want to load the autosaved theme.</comment>
        <translation>Le thème actuel dispose d’un fichier de sauvegarde automatique. Souhaitez-vous le charger? Si vous le chargez, le fichier original restera intact, mais le fichier de sauvegarde automatique disparaîtra si vous le fermez sans l’enregistrer. Le fichier de sauvegarde automatique sera supprimé si vous choisissez de ne pas l’ouvrir.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="470"/>
        <source>Theme Import Results</source>
        <comment>Title of the message that appears after a theme finished importing</comment>
        <translation>Résultats de l’importation du thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="470"/>
        <source>Theme imported.</source>
        <comment>Message that appears when a theme finishes importing</comment>
        <translation>Thème importé.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="506"/>
        <source>Theme Deploy Results</source>
        <comment>Title of the message that appears after a theme finished deploying</comment>
        <translation>Résultats du déploiement du thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="506"/>
        <source>Theme deployed.</source>
        <comment>Message that appears when a theme finishes deploying</comment>
        <translation>Thème déployé.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="589"/>
        <source>kame-tools v%1.%2.%3 currently installed. Importing theme archives requires kame-tools v%4 or later. Please upgrade kame-tools to use this functionality.</source>
        <comment>Warn users about the required version of kame-tools for importing theme archives.</comment>
        <translation>La version %1.%2.%3 de kame-tools est actuellement installée. L&apos;importation d&apos;archives de thèmes nécessite kame-tools en version %4 ou ultérieure. Veuillez mettre à jour kame-tools pour utiliser cette fonctionnalité.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="593"/>
        <source>kame-tools v%1.%2.%3 currently installed. Subsequent importing and deploying of themes will cause lossy behavior in texture images. Please upgrade kame-tools to at least v%4 to prevent this from happening.</source>
        <comment>Warn users about newer version of kame-tools which prevents images from being saved in a lossy manner when using deploy options.</comment>
        <translation>La version %1.%2.%3 de kame-tools est actuellement installée. L&apos;importation et le déploiement ultérieurs de thèmes entraîneront une dégradation de la qualité des images de texture. Veuillez mettre à jour kame-tools vers la version %4 (au minimum) afin d&apos;éviter ce problème.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="598"/>
        <source>kame-tools could not be found. You can still save theme source files, but you won&apos;t be able to deploy them and use them on actual 3DS hardware.</source>
        <comment>Warn users when kame-tools is not available.</comment>
        <translation>kame-tools est introuvable. Vous pouvez toujours enregistrer les fichiers sources du thème, mais vous ne serez pas en mesure de les déployer ni de les utiliser sur une véritable console 3DS.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="599"/>
        <source>kame-tools could not be found. You can still load theme source files, but you won&apos;t be able to import theme archives.</source>
        <comment>Warn users when kame-tools is not available.</comment>
        <translation>kame-tools est introuvable. Vous pouvez toujours charger des fichiers sources de thème, mais vous ne serez pas en mesure d’importer des archives de thème.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="633"/>
        <source>Theme Icon</source>
        <comment>Title for missing theme icon resource</comment>
        <translation>Icône du Thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="634"/>
        <source>Small Theme Icon</source>
        <comment>Title for missing small theme icon resource</comment>
        <translation>Petit Icône de Thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="639"/>
        <source>Top Screen Texture</source>
        <comment>Title for missing top screen texture</comment>
        <translation>Texture de l&apos;écran supérieur</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="640"/>
        <source>Bottom Screen Texture</source>
        <comment>Title for missing bottom screen texture</comment>
        <translation>Texture de l&apos;écran inférieur</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="648"/>
        <source>Closed Folder Texture</source>
        <comment>Title for missing closed folder texture</comment>
        <translation>Texture de dossier fermé</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="649"/>
        <source>Opened Folder Texture</source>
        <comment>Title for missing opened folder texture</comment>
        <translation>Texture de dossier ouvert</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="651"/>
        <source>Large File Texture</source>
        <comment>Title for missing large file texture</comment>
        <translation>Grand fichier de texture</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="652"/>
        <source>Small File Texture</source>
        <comment>Title for missing small file texture</comment>
        <translation>Petit fichier de texture</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="657"/>
        <source>Background Music</source>
        <comment>Title for missing BGM</comment>
        <translation>Musique d&apos;arrière plan</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="668"/>
        <source>Cursor SFX</source>
        <comment>Title for missing cursor SFX</comment>
        <translation>Effets sonores du curseur</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="669"/>
        <source>Launch SFX</source>
        <comment>Title for missing launch SFX</comment>
        <translation>Effets sonores de lancement</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="670"/>
        <source>Folder SFX</source>
        <comment>Title for missing folder SFX</comment>
        <translation>Dossier SFX</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="671"/>
        <source>Close SFX</source>
        <comment>Title for missing close SFX</comment>
        <translation>Effets sonores de fermeture</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="672"/>
        <source>Frame 0 SFX</source>
        <comment>Title for missing frame0 SFX</comment>
        <translation>Image 0 SFX</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="673"/>
        <source>Frame 1 SFX</source>
        <comment>Title for missing frame1 SFX</comment>
        <translation>Image 1 SFX</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="674"/>
        <source>Frame 2 SFX</source>
        <comment>Title for missing frame2 SFX</comment>
        <translation>Image 2 SFX</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="675"/>
        <source>Open Lid SFX</source>
        <comment>Title for missing open lid SFX</comment>
        <translation>Effet sonore d&apos;ouverture d&apos;écran</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1441"/>
        <source>Deploy Theme Archive</source>
        <comment>Display a tooltip for the deploy theme button</comment>
        <translation>Déployer l’archive du thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1462"/>
        <source>Import Theme Archive</source>
        <comment>Display a tooltip for the import theme button</comment>
        <translation>Importer une archive de thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1505"/>
        <source>The following properties are missing and required to deploy this theme:</source>
        <comment>Displays a validation message in the deploy button tooltip</comment>
        <translation>Les propriétés suivantes sont manquantes et sont nécessaires au déploiement de ce thème :</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1507"/>
        <source>Short Title</source>
        <comment>Name of the short title SMDH field</comment>
        <translation>Titre court</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1508"/>
        <source>Long Title</source>
        <comment>Name of the long title SMDH field</comment>
        <translation>Titre Long</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1509"/>
        <source>Publisher</source>
        <comment>Name of the publisher SMDH field</comment>
        <translation>Publieur</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1510"/>
        <source>Theme Icon</source>
        <comment>Name of the SMDH image </comment>
        <translation>Icône du Thème</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1511"/>
        <source>Top Screen Color Texture/Texture Type Image</source>
        <comment>Indicates one of the top screen variables is not valid</comment>
        <translation>Image de la texture couleur/du type de texture de l&apos;écran supérieur</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1512"/>
        <source>Bottom Screen Texture Type Image</source>
        <comment>Indicates one of the bottom screen variables is not valid</comment>
        <translation>Type d&apos;image de texture de l&apos;écran du bas</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1514"/>
        <source>Kame Editor will fill in the required missing fields with sensible defaults, but it&apos;s recommended to fill in those fields yourself.</source>
        <comment>Validation message note at the bottom</comment>
        <translation>Kame Editor renseignera les champs manquants nécessaires avec des valeurs par défaut pertinentes, mais il est recommandé de remplir ces champs vous-même.</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1592"/>
        <source>Save Source File...</source>
        <comment>Dialogue title when choosing to save the theme source file.</comment>
        <translation>Enregistrer le fichier source...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1601"/>
        <source>Load Source File...</source>
        <comment>Dialogue title when choosing to load a theme source file.</comment>
        <translation>Charger fichier source...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1610"/>
        <source>Deploy Theme File...</source>
        <comment>Dialogue title when choosing to deploy a theme.</comment>
        <translation>Déployer le fichier de thème...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1621"/>
        <source>Import Theme File...</source>
        <comment>Dialogue title when choosing to import a theme zip.</comment>
        <translation>Importer un fichier de thème...</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1594"/>
        <source>Source Files (*.rc)</source>
        <translation>Fichiers Source (*.rc)</translation>
    </message>
    <message>
        <location filename="../src/consolemenu.cpp" line="1623"/>
        <source>Zip Archives (*.zip)</source>
        <translation>Zip Archives (*.zip)</translation>
    </message>
</context>
<context>
    <name>ConsolePad</name>
    <message>
        <location filename="../src/consolepad.cpp" line="31"/>
        <source>About Kame Editor</source>
        <comment>Tooltip for D-Pad up on the left side of the console.</comment>
        <translation>A Propos de Kame Editor</translation>
    </message>
    <message>
        <location filename="../src/consolepad.cpp" line="36"/>
        <source>Settings</source>
        <comment>Tooltip for D-Pad down on the left side of the console</comment>
        <translation>Paramètres</translation>
    </message>
    <message>
        <location filename="../src/consolepad.cpp" line="41"/>
        <source>Toggle Widget Lock</source>
        <comment>Tooltip for D-Pad left on the left side of the console</comment>
        <translation>Activation du verouillage des Widget</translation>
    </message>
    <message>
        <location filename="../src/consolepad.cpp" line="46"/>
        <source>Help</source>
        <comment>Tooltip for displaying help overlay</comment>
        <translation>Aide</translation>
    </message>
</context>
<context>
    <name>ConsoleWidget</name>
    <message>
        <location filename="../src/consolewidget.cpp" line="29"/>
        <source></source>
        <comment>Console Button - The four buttons on the right side of the console. Hover your cursor over them to see the tooltips. Power Button - Bottom button on the right side of the console. Used to quit the program. Console Joystick - Joystick on the left side of the console. Hover your cursor over it to see its tooltip.</comment>
        <translation></translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="44"/>
        <source>Show/Hide Theme Info Widget</source>
        <comment>Console Button</comment>
        <translation>Montrer/Cacher la fenêtre des infos du Thème</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="48"/>
        <source>Show/Hide Colors Widget</source>
        <comment>Console Button</comment>
        <translation>Montrer/Cacher la fenêtre des couleurs</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="52"/>
        <source>Show/Hide Textures and Screen Appearance Widget</source>
        <comment>Console Button</comment>
        <translation>Montrer/Cacher la fenêtre des textures et des visuels</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="56"/>
        <source>Show/Hide Audio Widget</source>
        <comment>Console Button</comment>
        <translation>Montrer/Cacher la fenêtre de l&apos;audio</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="63"/>
        <source>Quit</source>
        <comment>Power Button</comment>
        <translation>Quitter</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="67"/>
        <source>Play/Pause Animations</source>
        <comment>Console Joystick</comment>
        <translation>Play/Pause des animations</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="359"/>
        <source>Theme has unsaved changes</source>
        <comment>Title for the dialog</comment>
        <translation>Le thème a des changements non enregistrés</translation>
    </message>
    <message>
        <location filename="../src/consolewidget.cpp" line="360"/>
        <source>The current theme has unsaved changes. Would you like to save them before loading or starting a new one?</source>
        <comment>Asks the user whether or not they want to save the current theme before quitting.</comment>
        <translation>Le thème actuel a des changements non enregistrés. Voulez-vous le sauvegarder avant de charger ou d&apos;en commencer un autre?</translation>
    </message>
</context>
<context>
    <name>Cursor</name>
    <message>
        <source>Cursor</source>
        <translation type="vanished">Curseur</translation>
    </message>
</context>
<context>
    <name>File Types</name>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="27"/>
        <source>Source Files (*.rc)</source>
        <translation>Fichier Source (*.rc)</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="28"/>
        <source>Zip Archives (*.zip)</source>
        <translation>Archives Zip (*.zip)</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="29"/>
        <source>Image Files (*.png *.jpg *.jpeg *.gif *.bmp)</source>
        <translation>Fichiers d&apos;image (*.png *.jpg *.gif *.bmp)</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="30"/>
        <source>Nintendo BCWAV Audio Files (*.bcwav *cwav)</source>
        <translation>Nintendo BCWAV Fichiers Audio (*.bcwav *cwav)</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="31"/>
        <source>Nintendo BCSTM Audio Files (*.bcstm *cstm)</source>
        <translation>Nintendo BCSTM Fichers Audio (*.bcstm *cstm)</translation>
    </message>
</context>
<context>
    <name>Folder</name>
    <message>
        <source>Folder</source>
        <translation type="vanished">Dossier</translation>
    </message>
</context>
<context>
    <name>Frame0</name>
    <message>
        <source>Frame0</source>
        <translation type="vanished">Image0</translation>
    </message>
</context>
<context>
    <name>Frame1</name>
    <message>
        <source>Frame1</source>
        <translation type="vanished">Image1</translation>
    </message>
</context>
<context>
    <name>Frame2</name>
    <message>
        <source>Frame2</source>
        <translation type="vanished">Image2</translation>
    </message>
</context>
<context>
    <name>GameTextWidget</name>
    <message>
        <location filename="../src/preview/gametextwidget.cpp" line="90"/>
        <source>(New)</source>
        <comment>Appears in the game text tooltip when the grid zoom level is at its highest and a folder is selected.</comment>
        <translation>(Nouveau)</translation>
    </message>
</context>
<context>
    <name>GridWidget</name>
    <message>
        <location filename="../src/preview/gridwidget.cpp" line="68"/>
        <source>Try interacting with this preview. Use the mouse to click and drag on various elements.</source>
        <comment>Demo text that appears in the top screen when the first item in the bottom screen is selected.</comment>
        <translation>Essayez d&apos;intéragir avec cette prévislualisation. Utilisez votre souris pour cliquer et déplacer des éléments variés.</translation>
    </message>
    <message>
        <location filename="../src/preview/gridwidget.cpp" line="97"/>
        <source>Turtle Game</source>
        <comment>Title of the second item in the bottom screen</comment>
        <translation>Turtle Game</translation>
    </message>
    <message>
        <location filename="../src/preview/gridwidget.cpp" line="99"/>
        <source>Some buttons in this preview don&apos;t do anything, but you can still click on them to see their pressed states.</source>
        <comment>Demo text that belongs to the Turtle Game item.</comment>
        <translation>Plusieurs boutons dans cette preview ne font rien, mais vous pouvez toujours cliquer sur eux pour voir leur état pressé.</translation>
    </message>
    <message>
        <location filename="../src/preview/gridwidget.cpp" line="101"/>
        <source>Warning</source>
        <comment>Title of the third item in the bottom screen.</comment>
        <translation>Attention</translation>
    </message>
    <message>
        <location filename="../src/preview/gridwidget.cpp" line="102"/>
        <source>This preview may not be 100% accurate. Sorry for any disappointment this may cause.</source>
        <comment>Demo text that belongs to the Warning item.</comment>
        <translation>Cette preview peut ne pas être fidèle à 100%. Désolé pour les éventuels désagréments que cela peut entrainer.</translation>
    </message>
</context>
<context>
    <name>HelpWidget</name>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="28"/>
        <source>Help</source>
        <comment>Title for help overlay</comment>
        <translation>Aide</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="33"/>
        <source>All interactive elements on the console frame have help tooltips.</source>
        <comment>Console tooltip hint in help overlay.</comment>
        <translation>Touts les éléments interactifs sur l&apos;écran de la console disposent d’infobulles d’aide.</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="36"/>
        <source>1) Menu Options</source>
        <comment>Help overlay description</comment>
        <translation>1) Menu Options</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="37"/>
        <source>2) Change Menu Options</source>
        <comment>Help overlay description</comment>
        <translation>2) Options de Changement du Menu</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="38"/>
        <source>3) 3DS Top Screen Preview</source>
        <comment>Help overlay description</comment>
        <translation>3) Preview de l&apos;écran du haut</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="39"/>
        <source>4) 3DS Bottom Screen Preview</source>
        <comment>Help overlay description</comment>
        <translation>4) Preview de l&apos;écran du bas</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="40"/>
        <source>5) Show/Hide Theme Info Dock Widget</source>
        <comment>Help overlay description</comment>
        <translation>5) Montrer/Cacher la fenêtre des infos de l&apos;ancrage des Thèmes</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="41"/>
        <source>6) Show/Hide Colors Dock Widget</source>
        <comment>Help overlay description</comment>
        <translation>6) Montrer/Cacher la fenêtre des couleurs</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="42"/>
        <source>7) Show/Hide Textures and Screen Appearance Dock Widget</source>
        <comment>Help overlay description</comment>
        <translation>7) Montrer/Cacher la fenêtre des textures et des éléments visuels ancrés</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="43"/>
        <source>8) Show/Hide Audio Dock Widget</source>
        <comment>Help overlay description</comment>
        <translation>8) Montrer/Cacher la fenêtre de l&apos;audio</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="44"/>
        <source>9) Quit Application</source>
        <comment>Help overlay description</comment>
        <translation>9) Quitter l&apos;Application</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="45"/>
        <source>10) Show/Hide Application Information</source>
        <comment>Help overlay description</comment>
        <translation>10) Montrer/Cacher les infromations d&apos;application</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="46"/>
        <source>11) Show/Hide This Help Overlay</source>
        <comment>Help overlay description</comment>
        <translation>11) Montrer/Cacher cette interface d&apos;aide</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="47"/>
        <source>12) Show/Hide Settings Widget</source>
        <comment>Help overlay description</comment>
        <translation>12) Montrer/Cacher la fenêtre des paramètres</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="48"/>
        <source>13) Play/Pause Preview Animations</source>
        <comment>Help overlay description</comment>
        <translation>13) Play/Pause de la preview des animations</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="49"/>
        <source>14) Dock Widgets can be docked or tabbed</source>
        <comment>Help overlay description</comment>
        <translation>14) Les widgets ancrables peuvent être ancrés ou organisés sous forme d’onglets</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="50"/>
        <source>15) Dockable regions indicated with a dotted line</source>
        <comment>Help overlay description</comment>
        <translation>15) Zones ancrées indiquées par une ligne en pointillés</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="51"/>
        <source>16) Hover over (i) icons for help tooltips</source>
        <comment>Help overlay description</comment>
        <translation>16) Survolez les icônes (i) pour afficher les bulles d’aide</translation>
    </message>
    <message>
        <location filename="../src/dock/helpwidget.cpp" line="52"/>
        <source>17) Show Custom/Default Styles</source>
        <comment>Help overlay description</comment>
        <translation>17) Montrer les styles Custom/ParDéfaut</translation>
    </message>
    <message>
        <source>Close</source>
        <comment>Close button in help overlay</comment>
        <translation type="vanished">Schließen</translation>
    </message>
</context>
<context>
    <name>ImagePicker</name>
    <message>
        <source>Image Files (*.png *.jpg *.gif *.bmp)</source>
        <translation type="vanished">Bilderdatei (*.png *.jpg *.gif *.bmp)</translation>
    </message>
    <message>
        <source>This image appears to already be in RGB565 color mode, so it has been loaded without being dithered. If you want to dither it, change the file extension to exclude .rgb565 and load it again.</source>
        <comment>Warn users that they&apos;re using an image that may already have been dithered, so Kame Editor does not dither it.</comment>
        <translation type="vanished">Dieses Bild ist bereits im RGB565 Modus, und war ohne Dithering geladen. Wollen Sie das Dithering, bitte &quot;.rgb565&quot; von Ende des Dateiname entfernen und laden Sie es erneut.</translation>
    </message>
    <message>
        <location filename="../src/dock/imagepicker.cpp" line="30"/>
        <source>This image appears to already be in RGB565 color mode, so it has been loaded without being dithered. If you want to dither it, change the file extension to exclude &quot;.rgb565&quot; and load it again.</source>
        <comment>Warn users that they&apos;re using an image that may already have been dithered, so Kame Editor does not dither it.</comment>
        <translation>Cette image semble déjà être en mode colorimétrique RGB565 ; elle a donc été chargée sans application de tramage. Si vous souhaitez lui appliquer un tramage, modifiez l&apos;extension du fichier de manière à supprimer « .rgb565 », puis rechargez-le.</translation>
    </message>
    <message>
        <source>Image Files (*.png *.jpg *.jpeg *.gif *.bmp)</source>
        <translation type="vanished">Bilderdatei (*.png *.jpg *.gif *.bmp)</translation>
    </message>
    <message>
        <location filename="../src/dock/imagepicker.cpp" line="154"/>
        <source>Texture Image Selection</source>
        <comment>Title for image selection dialog</comment>
        <translation>Sélection des images-textures</translation>
    </message>
    <message>
        <location filename="../src/dock/imagepicker.cpp" line="66"/>
        <source>(No file selected)</source>
        <comment>Displayed near the file selection icon when no file is selected.</comment>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/imagepicker.cpp" line="141"/>
        <location filename="../src/dock/imagepicker.cpp" line="274"/>
        <source>(No file selected)</source>
        <translation>(Aucun fichier sélectionné)</translation>
    </message>
    <message>
        <source>The loaded image appears to have come from an earlier version of Kame Editor. To ensure the images are dithered properly for the preview and deploy, please click on the &quot;Dither Images&quot; button in the settings menu.</source>
        <comment>Warn users that they have images from earlier versions of Kame Editor that may not be dithered in the final deployed theme.</comment>
        <translation type="vanished">Das ausgewähltes Bild stammt möglicherweise aus ein altere Version von Kame Editor. Um zu sichern daß die Bilder für die Vorschau und Deploy richtig aussieht, bitte auf &quot;Bilder dithern&quot; im Einstellungensmenü klicken.</translation>
    </message>
</context>
<context>
    <name>ImportDialog</name>
    <message>
        <source>Import Theme Archive</source>
        <comment>Import dialog title</comment>
        <translation type="vanished">Themenarchiv importieren</translation>
    </message>
    <message>
        <source>Archive file:</source>
        <comment>Label for selecting zip archive.</comment>
        <translation type="vanished">Archivdatei:</translation>
    </message>
    <message>
        <source>.zip file of the theme archive.</source>
        <comment>Tooltip for theme zip archive selection.</comment>
        <translation type="vanished">.zip Datei von Themenarchiv.</translation>
    </message>
    <message>
        <source>Resources folder:</source>
        <comment>Label for selecting resources path.</comment>
        <translation type="vanished">Ressourcenverzeichnis:</translation>
    </message>
    <message>
        <source>Folder where theme resources like sound effects and images should be stored.</source>
        <comment>Tooltip for resources folder selection.</comment>
        <translation type="vanished">Verzeichnis worin Themenressourcen wie Soundeffekte und Bilder gespeichern sind.</translation>
    </message>
    <message>
        <source>.rc output path:</source>
        <comment>Label for selecting where the rc file should go.</comment>
        <translation type="vanished">.rc Ausgabenpfad:</translation>
    </message>
    <message>
        <source>Path for the resulting configuration file.</source>
        <comment>Tooltip for rc file output path.</comment>
        <translation type="vanished">Pfad zum endgültiges RC Quelledatei.</translation>
    </message>
    <message>
        <source>Import from folder</source>
        <comment>Text for checkbox for toggling between archive zip and folder input.</comment>
        <translation type="vanished">von Verzeichnis importieren</translation>
    </message>
    <message>
        <source>Cancel</source>
        <comment>cancel button</comment>
        <translation type="vanished">Abbrechen</translation>
    </message>
    <message>
        <source>Import</source>
        <comment>import button</comment>
        <translation type="vanished">Importieren</translation>
    </message>
    <message>
        <source>Archive folder:</source>
        <comment>Label for selecting folder archive.</comment>
        <translation type="vanished">Archivverzeichnis:</translation>
    </message>
    <message>
        <source>Folder where theme archive files are.</source>
        <comment>Tooltip for theme folder archive selection.</comment>
        <translation type="vanished">Verzeichnis das Themenarchivdateien enthalt.</translation>
    </message>
    <message>
        <source>Theme Archive Folder...</source>
        <comment>Dialog when choosing the theme folder to import.</comment>
        <translation type="vanished">Themenarchivverzeichnis...</translation>
    </message>
    <message>
        <source>Theme Archive File...</source>
        <comment>Dialog when choosing the theme zip file to import.</comment>
        <translation type="vanished">Themenarchivdatei...</translation>
    </message>
    <message>
        <source>Zip Archives (*.zip)</source>
        <translation type="vanished">Ziparchive (*.zip)</translation>
    </message>
    <message>
        <source>.rc Output File...</source>
        <comment>Dialog when choosing the rc output path to import.</comment>
        <translation type="vanished">.rc Ausgabendatei...</translation>
    </message>
    <message>
        <source>Source Files (*.rc)</source>
        <translation type="vanished">Quelledatei (*.rc)</translation>
    </message>
    <message>
        <source>Resources Folder...</source>
        <comment>Dialog when choosing the resources folder to import into.</comment>
        <translation type="vanished">Ressourcenverzeichnis...</translation>
    </message>
</context>
<context>
    <name>InfoDialog</name>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="29"/>
        <source>Texture Templates</source>
        <translation>Modèles de textures</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="35"/>
        <source>Close</source>
        <comment>Close button in info dialogs</comment>
        <translation>Fermer</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="38"/>
        <source>Documentation</source>
        <comment>Documentation button in info dialogs</comment>
        <translation>Documentation</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="100"/>
        <source>Download Texture Templates...</source>
        <comment>Dialogue title when choosing to download templates</comment>
        <translation>Télécharger les modèles de textures...</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="108"/>
        <source>File Write Error</source>
        <comment>Dialog title when attempting to open texture templates file for download failed</comment>
        <translation>Erreur d&apos;écriture de fichier</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="108"/>
        <source>Unable to write to destination file for texture templates download: %1</source>
        <translation>Impossible d&apos;écrire vers le fichier de destination pour les modèles de texture: %1</translation>
    </message>
    <message>
        <location filename="../src/dock/infodialog.cpp" line="109"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Downloading...</source>
        <comment>Texture Templates button downloading text</comment>
        <translation type="vanished">herunterladen...</translation>
    </message>
    <message>
        <source>Kame Editor</source>
        <comment>Titlebar for downloading texture templates</comment>
        <translation type="vanished">Kame Editor</translation>
    </message>
    <message>
        <source>Downloading Texture Templates...</source>
        <comment>Main text in the progress dialog for downloading texture templates</comment>
        <translation type="vanished">Texturvorlagen herunterladen...</translation>
    </message>
    <message>
        <source>Download Textures Template Failed</source>
        <comment>Dialog title when downloading textures templates failed</comment>
        <translation type="vanished">herunterladen von Texturvorlagen fehlgeschlagen</translation>
    </message>
    <message>
        <source>Downloading texture templates failed: %1</source>
        <translation type="vanished">Herunterladen von Texturvorlagen ist fehlgeschlagen: %1</translation>
    </message>
</context>
<context>
    <name>KameWidget</name>
    <message>
        <location filename="../src/kamewidget.cpp" line="57"/>
        <source>OpenGL Version Not Supported</source>
        <comment>Title for message box warning users about not having adequate OpenGL support</comment>
        <translation>Version de OpenGL non supportée</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="57"/>
        <source>Your system is currently using OpenGL %1. Kame Editor requires OpenGL 3.0+ to work. Now closing.</source>
        <translation>Votre système utilise OpenGL %1. OpenGL 3.0 ou une version supérieure est nécessaire pour Kame Editor. Fermeture du logiciel.</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="58"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="68"/>
        <source>Kame Editor</source>
        <comment>Application title</comment>
        <translation>Kame Editor</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="146"/>
        <source>About</source>
        <comment>About Dock Widget title</comment>
        <translation>A propos</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="151"/>
        <source>Settings</source>
        <comment>Kame Editor configuration</comment>
        <translation>Paramètres</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="157"/>
        <source>Theme Info</source>
        <comment>Theme Info Dock Widget title</comment>
        <translation>Informations du Thème</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="165"/>
        <source>Audio</source>
        <comment>Audio Dock Widget title</comment>
        <translation>Audio</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="173"/>
        <source>Textures and Screen Appearance</source>
        <comment>Textures and Screen Appearance Dock Widget title</comment>
        <translation>Textures et Apparence de l&apos;écran</translation>
    </message>
    <message>
        <location filename="../src/kamewidget.cpp" line="180"/>
        <source>Colors</source>
        <comment>Colors Dock Widget title</comment>
        <translation>Couleurs</translation>
    </message>
</context>
<context>
    <name>Launch</name>
    <message>
        <source>Launch</source>
        <translation type="vanished">Lancer</translation>
    </message>
</context>
<context>
    <name>Open Lid</name>
    <message>
        <source>Open Lid</source>
        <translation type="vanished">Ouverture de l&apos;écran</translation>
    </message>
</context>
<context>
    <name>OpenCloseWidget</name>
    <message>
        <location filename="../src/preview/openclosewidget.cpp" line="34"/>
        <source>Close</source>
        <comment>Bottom screen close button</comment>
        <translation>Fermer</translation>
    </message>
    <message>
        <location filename="../src/preview/openclosewidget.cpp" line="61"/>
        <source>Open</source>
        <comment>Bottom screen open button (when a folder is selected)</comment>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <location filename="../src/preview/openclosewidget.cpp" line="64"/>
        <source>Settings</source>
        <comment>Bottom screen open button (on the left when a folder is selected)</comment>
        <translation>Paramètres</translation>
    </message>
    <message>
        <location filename="../src/preview/openclosewidget.cpp" line="74"/>
        <source>Start</source>
        <comment>Bottom screen open button</comment>
        <translation>Start</translation>
    </message>
    <message>
        <location filename="../src/preview/openclosewidget.cpp" line="84"/>
        <source>Interactive Preview</source>
        <comment>Bottom screen open/close button (when nothing is selected)</comment>
        <translation>Prévisualisation interactive</translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <source>Credits</source>
        <translation type="obsolete">Mitwirkenden</translation>
    </message>
    <message>
        <source>About</source>
        <translation type="obsolete">Über</translation>
    </message>
    <message>
        <source>Programming and graphics: %1
Made with Qt5.
Special Thanks:
%2</source>
        <comment>Credits contents</comment>
        <translation type="vanished">Programmierung und Grafiken: %1
Mit Qt5 gemacht.
Danksagung:
%2</translation>
    </message>
    <message>
        <location filename="../src/dock/aboutwidget.cpp" line="81"/>
        <source>Programming and graphics: %1
Made with Qt5 and PortAudio.
Other frameworks and libraries:
%2
Special Thanks:
%3</source>
        <comment>Credits contents</comment>
        <translation>Programation et graphismes: %1
Fait avec Qt5 PortAudio.
Autres Frameworks et librairies:
%2
remerciements spéciaux:
%3</translation>
    </message>
    <message>
        <location filename="../src/dock/aboutwidget.cpp" line="93"/>
        <source>Credits</source>
        <comment>Title for Credits accordion in about widget.</comment>
        <translation>Crédits</translation>
    </message>
</context>
<context>
    <name>ResourcesDialog</name>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="35"/>
        <source>Missing Theme Resources</source>
        <comment>title for missing theme resources dialog</comment>
        <translation>Ressources de Theme Manquants</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="38"/>
        <source>Kame Editor cannot find some resources used in this theme. Please correct the paths to the missing resources before continuing.</source>
        <translation>Kame Editor ne trouve pas certaines ressources utilisées dans ce theme. Veuillez corriger le chemin d&apos;accès des fichiers ressource manquants avant de continuer.</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="50"/>
        <source>Resource</source>
        <comment>Missing resource list header title</comment>
        <translation>Ressource</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="51"/>
        <source>Old Path</source>
        <comment>Missing resource list header title</comment>
        <translation>Ancienne Destination</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="52"/>
        <source>New Path</source>
        <comment>Missing resource list header title</comment>
        <translation>Nouvelle Destination</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="53"/>
        <source>Select...</source>
        <comment>Missing resource list header title</comment>
        <translation>Selection...</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="60"/>
        <source>Resolve</source>
        <comment>resolve button</comment>
        <translation>Résoudre</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="61"/>
        <source>Cancel</source>
        <comment>cancel button</comment>
        <translation>Annuler</translation>
    </message>
    <message>
        <location filename="../src/resourcesdialog.cpp" line="152"/>
        <source>Load Missing Resource...</source>
        <comment>Dialogue title when choosing to load a missing resource file.</comment>
        <translation>Recherche des ressources manquantes...</translation>
    </message>
</context>
<context>
    <name>SFX bar Close</name>
    <message>
        <source>Close</source>
        <translation type="vanished">Fermer</translation>
    </message>
</context>
<context>
    <name>SFX bar Cursor</name>
    <message>
        <source>Cursor</source>
        <translation type="vanished">Curseur</translation>
    </message>
</context>
<context>
    <name>SFX bar Folder</name>
    <message>
        <source>Folder</source>
        <translation type="vanished">Dossier</translation>
    </message>
</context>
<context>
    <name>SFX bar Frame0</name>
    <message>
        <source>Frame0</source>
        <translation type="vanished">Image0</translation>
    </message>
</context>
<context>
    <name>SFX bar Frame1</name>
    <message>
        <source>Frame1</source>
        <translation type="vanished">Image1</translation>
    </message>
</context>
<context>
    <name>SFX bar Frame2</name>
    <message>
        <source>Frame2</source>
        <translation type="vanished">Image2</translation>
    </message>
</context>
<context>
    <name>SFX bar Launch</name>
    <message>
        <source>Launch</source>
        <translation type="vanished">Lancer</translation>
    </message>
</context>
<context>
    <name>SFX bar Open Lid</name>
    <message>
        <source>Open Lid</source>
        <translation type="vanished">Ouverture de l&apos;écran</translation>
    </message>
</context>
<context>
    <name>SMDHWidget</name>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="298"/>
        <source>Default</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Par Défaut</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="299"/>
        <source>Japanese</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Japonais</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="300"/>
        <source>English</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Anglais</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="301"/>
        <source>French</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Français</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="302"/>
        <source>German</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Allemand</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="303"/>
        <source>Italian</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Italien</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="304"/>
        <source>Spanish</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Espagnol</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="305"/>
        <source>Simplified Chinese</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Chinois Simplifié</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="306"/>
        <source>Korean</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Coréen</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="307"/>
        <source>Dutch</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Néerlandais</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="308"/>
        <source>Portuguese</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Portugais</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="309"/>
        <source>Russian</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Russe</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="310"/>
        <source>Traditional Chinese</source>
        <comment>Language selection for SMDH titles/publisher</comment>
        <translation>Chinois Traditionnel</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="342"/>
        <source>Icon</source>
        <comment>Title for SMDH icon image selection.</comment>
        <translation>Icône</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="343"/>
        <source>Icon used for the entry displayed in Anemone 3DS.</source>
        <comment>Tooltip for SMDH icon image selection.</comment>
        <translation>Icône utilisée affichée dans Anemone 3DS.</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="346"/>
        <source>Short Title</source>
        <comment>Title for SMDH short title.</comment>
        <translation>Titre abrégé</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="348"/>
        <source>Long Title</source>
        <comment>Title for SMDH long title.</comment>
        <translation>Titre Complet</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="350"/>
        <source>Publisher</source>
        <comment>Title for SMDH publisher.</comment>
        <translation>Publieur</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="353"/>
        <source>Required Fields</source>
        <comment>Title for Theme Info widget required fields accordion.</comment>
        <translation>Champs obligatoires</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="353"/>
        <source>Required information metadata.</source>
        <comment>Tooltip for Theme Info widget required fields accordion.</comment>
        <translation>Informations metadata requis.</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="374"/>
        <source>Small Icon</source>
        <comment>Title for SMDH small icon image selection.</comment>
        <translation>Petite Icône</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="375"/>
        <source>Small icon used for the entry displayed in Anemone 3DS.</source>
        <comment>Tooltip for SMDH small icon image selection.</comment>
        <translation>Petite icône utilisée pour l&apos;affichage dans Anemone 3DS.</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="379"/>
        <source>Optional Fields</source>
        <comment>Title for Theme Info widget optional fields accordion.</comment>
        <translation>Champs Optionnels</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="379"/>
        <source>Optional information metadata.</source>
        <comment>Tooltip for Theme Info widget optional fields accordion.</comment>
        <translation>Informations metadata optionnels.</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="387"/>
        <source>Japan</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Japon</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="388"/>
        <source>USA</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>USA</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="389"/>
        <source>Germany</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Allemagne</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="390"/>
        <source>Europe</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Europe</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="391"/>
        <source>Portugal</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Portugal</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="392"/>
        <source>UK</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>R-U</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="393"/>
        <source>Australia</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Australie</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="394"/>
        <source>South Korea</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Coréen du Sud</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="395"/>
        <source>Taiwan</source>
        <comment>Name of the country/region for which the SMDH rating field belongs to.</comment>
        <translation>Taiwan</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="401"/>
        <source>Age Limit</source>
        <comment>Title for age limit in SMDH rating.</comment>
        <translation>Limite d&apos;âge</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="402"/>
        <source>years</source>
        <comment>Units for the age limit in SMDH rating.</comment>
        <translation>années</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="408"/>
        <source>Active</source>
        <comment>Option for SMDH rating.</comment>
        <translation>Actif</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="409"/>
        <source>Rating Pending</source>
        <comment>Option for SMDH rating.</comment>
        <translation>Classement en attente</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="410"/>
        <source>No Age Restriction</source>
        <comment>Option for SMDH rating.</comment>
        <translation>Pas de restrictions d&apos;âge</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="417"/>
        <source>Region</source>
        <comment>Title for SMDH region.</comment>
        <translation>Région</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="419"/>
        <source>Region Free</source>
        <comment>Option for SMDH region free.</comment>
        <translation>Sans Région</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="422"/>
        <source>Japan</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Japon</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="423"/>
        <source>North America</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Amérique du Nord</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="424"/>
        <source>Europe</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Europe</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="425"/>
        <source>Australia</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Australie</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="426"/>
        <source>China</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Chine</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="427"/>
        <source>Korea</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Corée</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="428"/>
        <source>Taiwan</source>
        <comment>Region selection for SMDH.</comment>
        <translation>Taiwan</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="435"/>
        <source>Match Maker ID</source>
        <translation>Match Maker ID</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="439"/>
        <source>Match Maker BIT ID</source>
        <translation>Match Maker BIT ID</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="443"/>
        <source>EULA Version</source>
        <comment>Label for EULA version in SMDH.</comment>
        <translation>Version EULA</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="452"/>
        <source>Flags</source>
        <comment>Title for flag options in SMDH.</comment>
        <translation>Drapeaux</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="454"/>
        <source>Visible</source>
        <comment>SMDH flag option</comment>
        <translation>Visible</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="455"/>
        <source>Autoboot</source>
        <comment>SMDH flag option</comment>
        <translation>Démarrage automatique</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="456"/>
        <source>Allow 3D</source>
        <comment>SMDH flag option</comment>
        <translation>Autoriser la 3D</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="457"/>
        <source>Require EULA</source>
        <comment>SMDH flag option</comment>
        <translation>EULA requis</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="458"/>
        <source>Autosave</source>
        <comment>SMDH flag option</comment>
        <translation>Sauvegarde Automatique</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="459"/>
        <source>Extended Banner</source>
        <comment>SMDH flag option</comment>
        <translation>Bannière étendue</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="460"/>
        <source>Rating Required</source>
        <comment>SMDH flag option</comment>
        <translation>Évaluation requise</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="461"/>
        <source>Save Data</source>
        <comment>SMDH flag option</comment>
        <translation>Enregistrer les données</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="462"/>
        <source>Record Usage</source>
        <comment>SMDH flag option</comment>
        <translation>Enregistrer l&apos;utilisation</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="463"/>
        <source>No Save Backups</source>
        <comment>SMDH flag option</comment>
        <translation>Pas de sauvegarde de Backup</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="464"/>
        <source>New 3DS</source>
        <comment>SMDH flag option</comment>
        <translation>New 3DS</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="479"/>
        <source>Optimal Animation Default Frame (for BNR)</source>
        <comment>Title for SMDH option.</comment>
        <translation>Image par défaut d&apos;animation optimale (pour BNR)</translation>
    </message>
    <message>
        <location filename="../src/dock/smdhwidget.cpp" line="484"/>
        <source>CEC (StreetPass) ID</source>
        <comment>Title for SMDH option.</comment>
        <translation>CEC (StreetPass) ID</translation>
    </message>
</context>
<context>
    <name>SettingsWidget</name>
    <message>
        <source>Language: </source>
        <translation type="vanished">Sprache: </translation>
    </message>
    <message>
        <source>English</source>
        <translation type="vanished">Englisch</translation>
    </message>
    <message>
        <source>German</source>
        <translation type="vanished">Deutsch</translation>
    </message>
    <message>
        <source>Console Skin: </source>
        <translation type="vanished">Konsolenstil: </translation>
    </message>
    <message>
        <source>3DS</source>
        <translation type="vanished">3DS</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="37"/>
        <source>Language: </source>
        <comment>Language selection title</comment>
        <translation>Langage: </translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="41"/>
        <source>English</source>
        <comment>Language option</comment>
        <translation>Anglais</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="41"/>
        <source>German</source>
        <comment>Language option</comment>
        <translation>Allemand</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="41"/>
        <source>French</source>
        <comment>Language option</comment>
        <translation>Français</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="51"/>
        <source>Console Skin: </source>
        <comment>Title for selecting console appearance.</comment>
        <translation>Apparence de la console: </translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="53"/>
        <source>3DS</source>
        <comment>Console skin option</comment>
        <translation>3DS</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="53"/>
        <source>2DS</source>
        <comment>Console skin option</comment>
        <translation>2DS</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="53"/>
        <source>3DS XL</source>
        <comment>Console skin option</comment>
        <translation>3DS XL</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="53"/>
        <source>New 3DS XL</source>
        <comment>Console skin option</comment>
        <translation>New 3DS XL</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="53"/>
        <source>New 2DS XL</source>
        <comment>Console skin option</comment>
        <translation>New 2DS XL</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="61"/>
        <source>Autoplay BGM</source>
        <comment>Settings option for enabling autoplaying BGMs</comment>
        <translation>Lecture automatique du BGM</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="65"/>
        <source>Show folder letter</source>
        <comment>Settings option for displaying first letter on bottom screen folders.</comment>
        <translation>Afficher la lettre du dossier</translation>
    </message>
    <message>
        <source>Generates dithered images in RGB565 format. You generally shouldn&apos;t need this, but if your theme was made with an earlier version of Kame Editor &lt; 1.3.0, then click on the button below to ensure top and bottom textures are dithered properly when the theme is deployed.</source>
        <comment>Explain what the dither images button is for</comment>
        <translation type="vanished">Generiert geditherte Bilder in RGB565 Format. Es ist normalerweise nicht gebraucht, aber wenn Ihre Theme mit ein altere Version von Kame Editor &lt; 1.3.0 erstellt war, dann klicken Sie auf das Knopf unten um zu sichern daß die obere und untere Texturen bei deployen richtig aussieht.</translation>
    </message>
    <message>
        <source>Dither Images</source>
        <comment>Button for dithering all RGB565 images</comment>
        <translation type="vanished">Bilder dithern</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="77"/>
        <source>Custom Import Path: </source>
        <comment>Title for import path</comment>
        <translation>Chemin d&apos;importation personnalisé: </translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="79"/>
        <source>Custom location to save source files for imported themes. If it&apos;s disabled, the editor picks a temporary location for these, and will be removed when the app closes. Enable this if you want to keep the source files.</source>
        <comment>Tooltip to explain to users the point of having a custom import path.</comment>
        <translation>Emplacement personnalisé pour enregistrer les fichiers sources des thèmes importés. Si cette option est désactivée, l&apos;éditeur choisit un emplacement temporaire, ces fichiers seront supprimés à la fermeture de l&apos;application. Activez cette option si vous souhaitez conserver les fichiers sources.</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="80"/>
        <source>Import from Folder</source>
        <comment>Title for whether to import from folder or zip</comment>
        <translation>Importer du dossier</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="81"/>
        <source>Import themes from a folder instead of from a zip file.</source>
        <comment>Tooltip for import from folder option</comment>
        <translation>Importer les thèmes depuis un dossier plutôt qu&apos;un fichier zip.</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="108"/>
        <source>Deploy Path: </source>
        <comment>Title for deploy path</comment>
        <translation>Chemin de déploiement: </translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="109"/>
        <source>Deploy Target to Folder</source>
        <comment>Title for deploy target</comment>
        <translation>Deployer la cible vers le fichier</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="126"/>
        <source>Autosave</source>
        <comment>autosave label in settings widget</comment>
        <translation>Sauvegarde Automatique</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="127"/>
        <source>Autosave interval:</source>
        <comment>Autosave interval text in settings widget</comment>
        <translation>Intervale de sauvegarde automatique:</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="128"/>
        <source>min(s)</source>
        <comment>autosave interval in minutes</comment>
        <translation>min</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="138"/>
        <source>Untitled Autosave Files</source>
        <comment>Title for list of untitled autosave files</comment>
        <translation>Fichiers de sauvegarde automatique sans nom</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="147"/>
        <source>Restore</source>
        <comment>button for restoring autosave files</comment>
        <translation>Restaurer</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="148"/>
        <source>Delete</source>
        <comment>button for deleting autosave files</comment>
        <translation>Supprimer</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="153"/>
        <source>Untitled Autosave Files Pending</source>
        <comment>Title for message box warning users about existing autosave files</comment>
        <translation>Fichiers sans nom enregistrés automatiquement en attente</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="153"/>
        <source>Autosave files from previously unsaved rc files have been cached. Please look in the settings widget to resolve them.</source>
        <translation>Des fichiers de sauvegarde automatique, issus de fichiers « rc » qui n’avaient pas été enregistrés auparavant, ont été mis en cache. Veuillez consulter la fenêtre des paramètres pour les traiter.</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="154"/>
        <location filename="../src/dock/settingswidget.cpp" line="396"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="169"/>
        <location filename="../src/dock/settingswidget.cpp" line="275"/>
        <source>Save</source>
        <translation>Sauvegardé</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="173"/>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="177"/>
        <source>Restart</source>
        <translation>Redémarer</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="180"/>
        <source>Branded Preview</source>
        <comment>Option to add branding to preview screenshots</comment>
        <translation>Aperçu avec branding</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="181"/>
        <source>Preview screenshot contains additional &quot;Made with Kame Editor&quot; text.</source>
        <comment>Tooltip for branded preview option</comment>
        <translation>La capture d’écran de prévisualisation comporte une mention : « Made with Kame Editor ».</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="267"/>
        <source>Requires restart to take effect.</source>
        <translation>Requière un redémarrage du logiciel pour prendre effet.</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="308"/>
        <source>Saved</source>
        <translation>Sauvegardé</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="357"/>
        <source>(No folder selected)</source>
        <comment>Tooltip that shows up when no destination has been selected for the deploy folder.</comment>
        <translation>(aucun dossier sélectionné)</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="381"/>
        <source>Select import location</source>
        <comment>Title for file dialog to select import folder</comment>
        <translation>Sélection d&apos;une destination d&apos;importation</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="390"/>
        <source>Select deploy folder</source>
        <comment>Title for file dialog to select deploy folder</comment>
        <translation>Sélection du dossier de déploiement</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="395"/>
        <source>Theme Files Already Exist</source>
        <comment>Title for message box warning users deploy folder already contains theme files</comment>
        <translation>Fichiers de Thème déjà existants</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="395"/>
        <source>The folder you have chosen for theme deploy already contains theme files. Please note that these files will be overwritten. If this is not what you want to happen, please pick a different deploy folder.</source>
        <translation>Le dossier que vous avez choisi pour le déploiement du thème contient déjà des fichiers de thème. Veuillez noter que ces fichiers seront écrasés. Si vous ne souhaitez pas que cela se produise, veuillez choisir un autre dossier de déploiement.</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="404"/>
        <source>Zip archive (*.zip)</source>
        <translation>Zip archive (*.zip)</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="405"/>
        <source>Select deploy path</source>
        <comment>Title for file dialog to select deploy path</comment>
        <translation>Sélection du chemin de déploiement</translation>
    </message>
    <message>
        <source>Select deploy path</source>
        <translation type="vanished">Deploypfad auswählen</translation>
    </message>
    <message>
        <location filename="../src/dock/settingswidget.cpp" line="357"/>
        <source>(No file selected)</source>
        <comment>Tooltip that shows up when no destination has been selected for the deploy path.</comment>
        <translation>(aucun fichier sélectionné)</translation>
    </message>
</context>
<context>
    <name>SfxBar</name>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="35"/>
        <source>Cursor</source>
        <translation>Curseur</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="36"/>
        <source>Launch</source>
        <translation>Lancer</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="37"/>
        <source>Folder</source>
        <translation>Dossier</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="38"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="39"/>
        <source>Frame0</source>
        <translation>Image 0</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="40"/>
        <source>Frame1</source>
        <translation>Image 1</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="41"/>
        <source>Frame2</source>
        <translation>Image 2</translation>
    </message>
    <message>
        <location filename="../src/dock/sfxbar.cpp" line="42"/>
        <source>Open Lid</source>
        <translation>Ouverture de l&apos;écran</translation>
    </message>
    <message>
        <source>static</source>
        <translation type="vanished">statik</translation>
    </message>
</context>
<context>
    <name>SwatchWidget</name>
    <message>
        <location filename="../src/dock/swatchwidget.cpp" line="21"/>
        <source></source>
        <comment>Unused Color - Tooltip that appears next to a ! icon in a color swatch. Unknown Color - Tooltip that appears next to a (?) icon in a color swatch.</comment>
        <translation></translation>
    </message>
    <message>
        <location filename="../src/dock/swatchwidget.cpp" line="28"/>
        <source>This color appears to be unused. You can modify it, and it will be saved into your theme, but it will not appear in the preview and may not show up on your 3DS.</source>
        <translation>Cette couleur semble être inutilisée. Vous pouvez la modifier, et cela sera sauvegarder dans votre thème, mais cela n&apos;apparaitra pas dans la preview et peut ne pas s&apos;afficher sur votre 3DS.</translation>
    </message>
    <message>
        <location filename="../src/dock/swatchwidget.cpp" line="29"/>
        <source>It is unknown what this color does exactly, so it will not show up in the preview. It may show up on your 3DS or in other editors.</source>
        <translation>Cette couleur a un effet qui semble inconnu, donc il n&apos;y aura pas de différence dans la preview. Cela pourrait changer le visuel sur votre 3DS ou dans un autre éditeur de thème.</translation>
    </message>
</context>
<context>
    <name>TextureWidget</name>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="533"/>
        <source>Draw Type</source>
        <comment>Top screen draw type selection</comment>
        <translation>Type de dessin</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="534"/>
        <source>Frame Type</source>
        <comment>Top screen frame type selection</comment>
        <translation>Type de cadre</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="538"/>
        <source>None</source>
        <comment>Top screen draw type selection option</comment>
        <translation>Aucun</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="539"/>
        <source>Color</source>
        <comment>Top screen draw type selection option</comment>
        <translation>Couleur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="540"/>
        <source>Color Texture</source>
        <comment>Top screen draw type selection option</comment>
        <translation>Texture couleur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="541"/>
        <source>Texture</source>
        <comment>Top screen draw type selection option</comment>
        <translation>Texture</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="546"/>
        <source>Image</source>
        <comment>Title for top screen images. Used by top screen frame types TEXTURE and COLOR TEXTURE (main texture).</comment>
        <translation>Image</translation>
    </message>
    <message>
        <source>Image file for the top screen background, or the moving tiles pattern for the color texture draw type.</source>
        <comment>Tooltip for top screen main texture selection.</comment>
        <translation type="vanished">Bilddatei für das obere Bildschirm, oder die bewegende Tafelmuster für Farbtexturmodus.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="556"/>
        <source>Image file for the top screen background, or the moving tiles pattern for the color texture draw type. Click for more details.</source>
        <comment>Tooltip for top screen main texture selection.</comment>
        <translation>Fichier image pour l’arrière-plan de l’écran supérieur, ou motif de tuiles animées pour le mode d’affichage basé sur une texture colorée. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="547"/>
        <source>Top Screen with Texture Draw Type</source>
        <comment>Title caption for detailed top texture help</comment>
        <translation>Écran supérieur avec mode de rendu texturé</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="547"/>
        <location filename="../src/dock/texturewidget.cpp" line="691"/>
        <source>Frame Type Single</source>
        <translation>Type de cadre : simple</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="548"/>
        <location filename="../src/dock/texturewidget.cpp" line="692"/>
        <source>Frame Type Fast Scroll or Slow Scroll</source>
        <translation>Type de défilement de trame : rapide ou lent</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="549"/>
        <location filename="../src/dock/texturewidget.cpp" line="694"/>
        <source>Single Frame Image Dimensions</source>
        <translation>Dimensions de l’image d’une seule image</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="550"/>
        <location filename="../src/dock/texturewidget.cpp" line="695"/>
        <source>Single Frame Visible Region (green = visible, gray = not visible)</source>
        <translation>Zone visible d’une image individuelle (vert = visible, gris = non visible)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="551"/>
        <source>3D Holographic region bleed</source>
        <translation>Débordement de zone holographique 3D</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="552"/>
        <source>Scrolling Frames Image Dimensions</source>
        <translation>Dimensions des images dans les cadres à défilement</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="553"/>
        <source>Top Screen with Color Texture Draw Type</source>
        <comment>Title caption for detailed top texture help</comment>
        <translation>Écran supérieur avec mode d&apos;affichage de texture colorée</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="553"/>
        <source>Scrolling Frames Visible Region (green = visible, gray = not visible)</source>
        <translation>Zone visible des cadres à défilement (vert = visible, gris = non visible)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="554"/>
        <source>Tiling images are grayscale images where white is used to represent opaque pixels, and black is used for transparent pixels. For best results, do not use images with transparent pixels.</source>
        <comment>Detailed information about top color textures.</comment>
        <translation>Les images de pavage sont des images en niveaux de gris dans lesquelles le blanc représente les pixels opaques, tandis que le noir représente les pixels transparents. Pour obtenir un résultat optimal, évitez d’utiliser des images comportant des pixels transparents.</translation>
    </message>
    <message>
        <source>Top Texture Help</source>
        <comment>Title for detailed top texture help</comment>
        <translation type="vanished">Obere Bildschirm Texture Hilfe</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="555"/>
        <source>Top Screen Texture Help</source>
        <comment>Title for detailed top texture help</comment>
        <translation>Aide pour les textures de l&apos;écran supérieur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="563"/>
        <source>Image Extra</source>
        <comment>Title for top screen ext image. Only used in top screen frame type COLOR TEXTURE.</comment>
        <translation>Image supplémentaire</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="564"/>
        <source>Image file for the static tiles.</source>
        <comment>Tooltip for top screen ext texture selection.</comment>
        <translation>Fichier image pour les tuiles statiques.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="573"/>
        <source>Single</source>
        <comment>Top screen frame type selection option</comment>
        <translation>Seul</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="574"/>
        <source>Fast Scroll</source>
        <comment>Top screen frame type selection option</comment>
        <translation>Défilement rapide</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="575"/>
        <source>Slow Scroll</source>
        <comment>Top screen frame type selection option</comment>
        <translation>Défilement lent</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="600"/>
        <source>Top Screen</source>
        <comment>Title for top screen accordion.</comment>
        <translation>Écran supérieur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="600"/>
        <source>Textures for the top screen.</source>
        <comment>Tooltip for top screen accordion.</comment>
        <translation>Textures pour l&apos;écran supérieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="630"/>
        <source>Background Color</source>
        <comment>Top screen background color text in frame types COLOR and COLOR TEXTURE.</comment>
        <translation>Couleur d’arrière-plan</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="636"/>
        <source>Gradient</source>
        <comment>Top screen gradient text in frame types COLOR and COLOR TEXTURE.</comment>
        <translation>dégradé</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="641"/>
        <source>Opacity</source>
        <comment>Top screen opacity text in frame types COLOR and COLOR TEXTURE.</comment>
        <translation>Opacité</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="647"/>
        <source>Static Texture Opacity</source>
        <comment>Top screen static texture opacity in frame types COLOR and COLOR TEXTURE.</comment>
        <translation>Opacité de la texture statique</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="653"/>
        <source>Gradient Brightness</source>
        <comment>Top screen gradient brightness in frame types COLOR and COLOR TEXTURE.</comment>
        <translation>Dégradé de lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="674"/>
        <source>Draw Type</source>
        <comment>Bottom screen draw type selection</comment>
        <translation>Type de dessin</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="675"/>
        <source>Frame Type</source>
        <comment>Bottom screen frame type selection</comment>
        <translation>Type de cadre</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="679"/>
        <source>None</source>
        <comment>Bottom screen draw type selection option</comment>
        <translation>Aucun</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="680"/>
        <source>Color</source>
        <comment>Bottom screen draw type selection option</comment>
        <translation>Couleur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="681"/>
        <source>Texture</source>
        <comment>Bottom screen draw type selection option</comment>
        <translation>Texture</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="688"/>
        <source>Image</source>
        <comment>Title for bottom screen images. Used by bottom screen frame type TEXTURE.</comment>
        <translation>Image</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="689"/>
        <source>Image file for the bottom screen background. Click for more details.</source>
        <comment>Tooltip for bottom screen texture selection.</comment>
        <translation>Fichier image pour l’arrière-plan de l’écran inférieur. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="691"/>
        <source>Bottom Screen with Texture Draw Type</source>
        <comment>Title caption for detailed bottom texture help</comment>
        <extracomment>Bottom screen texture detailed help</extracomment>
        <translation>Écran inférieur avec mode de rendu par texture</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="851"/>
        <source>Exact templates can be found at %1.</source>
        <comment>Default folder texture detailed help note</comment>
        <translation>Des modèles précis sont disponibles à l’adresse %1.</translation>
    </message>
    <message>
        <source>Frame Type Fast Scroll, Slow Scroll, Page Scroll or Bounce Scroll</source>
        <translation type="vanished">Schnellscrollen, Langsamscrollen, Seitenscrollen oder Spiegelscrollen Rahmenmodus</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="699"/>
        <source>Page or Bounce Scroll Frame 0 (within the dotted lines)</source>
        <translation>Zone de défilement Page ou Rebond 0 (à l’intérieur des pointillés)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="700"/>
        <source>Page or Bounce Scroll Frame 1 (within the dotted lines)</source>
        <translation>Zone de défilement Page ou Rebond 1 (à l’intérieur des pointillés)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="701"/>
        <source>Page or Bounce Scroll Frame 2 (within the dotted lines)</source>
        <translation>Zone de défilement Page ou Rebond 2 (à l’intérieur des lignes en pointillés)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="703"/>
        <source>Bottom Screen Texture Help</source>
        <comment>Title for detailed bottom texture help</comment>
        <translation>Aide pour les textures de l&apos;écran inférieur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="583"/>
        <location filename="../src/dock/texturewidget.cpp" line="720"/>
        <source>Single - Display texture as is</source>
        <extracomment>Top frame type tooltip explanation
----------
Bottom frame type explanation</extracomment>
        <translation>Seul - Afficher la texture telle quelle</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="584"/>
        <location filename="../src/dock/texturewidget.cpp" line="721"/>
        <source>Fast Scroll - A longer texture scrolls over the screen</source>
        <translation>Défilement rapide – Une texture plus longue défile à l’écran</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="585"/>
        <location filename="../src/dock/texturewidget.cpp" line="722"/>
        <source>Slow Scroll - Same as fast scroll, but scrolling speed is reduced to 0.8x</source>
        <translation>Défilement lent – ​​Identique au défilement rapide, mais avec une vitesse réduite à 0,8x</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="702"/>
        <source>Page or Bounce Scroll Frames Image Dimensions</source>
        <translation>Dimensions des images des pages pour les rebonds et les cadres de défilement</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="703"/>
        <source>Page or Bounce Scroll Frames Visible Region (green = visible, gray = not visible)</source>
        <translation>Défilement ou rebonds de page – Zone visible (vert = visible, gris = non visible)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="723"/>
        <source>Page Scroll - Scrolling/dragging through the bottom screen causes a frame animation to play. The order of the frames is 0, 1, 2, 0, 1, 2...</source>
        <translation>Défilement de page - Le fait de faire défiler ou de glisser sur l&apos;écran inférieur déclenche une animation composée de plusieurs images. L&apos;ordre des images est : 0, 1, 2, 0, 1, 2...</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="724"/>
        <source>Bounce Scroll - Same as Page Scroll, but the order of the frames is 0, 1, 2, 1, 0...</source>
        <translation>Défilement en va-et-vient (Bounce Scroll) – Identique au défilement par page (Page Scroll), mais l’ordre des images est : 0, 1, 2, 1, 0...</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="839"/>
        <location filename="../src/dock/texturewidget.cpp" line="850"/>
        <source>Folder Foreground Texture (green)</source>
        <translation>Texture de premier plan pour dossier (vert)</translation>
    </message>
    <message>
        <source>Exact templates can be found at %1</source>
        <comment>Opened folder texture detailed help note</comment>
        <translation type="vanished">Genauer Vorlagen finden Sie am %1</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="874"/>
        <location filename="../src/dock/texturewidget.cpp" line="885"/>
        <source>Icon Frame Region (gray)</source>
        <translation>Zone du cadre de l’icône (gris)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="875"/>
        <location filename="../src/dock/texturewidget.cpp" line="886"/>
        <source>Icon Region (green)</source>
        <translation>Zone de l’icône (verte)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="836"/>
        <source>Image for the folder icon when it is opened. Click for more details.</source>
        <comment>Tooltip for open folder image selection.</comment>
        <translation>Image pour l’icône de dossier lorsqu’il est ouvert. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="693"/>
        <source>Frame Type Page Scroll or Bounce Scroll</source>
        <translation>Type de défilement de page: défilement classique ou défilement avec rebond</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="696"/>
        <source>Fast or Slow Scroll Frame Image Dimensions</source>
        <translation>Dimensions des images pour les séquences à défilement rapide ou lent</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="697"/>
        <source>Fast or Slow Scroll Frame Visible Region (green = visible, gray = not visible)</source>
        <translation>Zone visible du cadre lors d’un défilement rapide ou lent (vert = visible, gris = non visible)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="698"/>
        <source>Offset image left 45 pixels to align with top screen (must also have the same frame type)</source>
        <translation>Décaler l&apos;image de 45 pixels vers la gauche pour l&apos;aligner avec le haut de l&apos;écran (doit également être du même type de cadre)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="838"/>
        <source>Folder Texture: Opened</source>
        <comment>Title caption for detailed folder texture help.</comment>
        <extracomment>Open folder texture detailed help</extracomment>
        <translation>Texture de dossier : Ouvert</translation>
    </message>
    <message>
        <source>Exact templates can be found at https://gitlab.io/beelzy/kame-editor.</source>
        <comment>Opened folder texture detailed help note</comment>
        <translation type="vanished">Genauer Vorlagen finden Sie am https://gitlab.io/beelzy/kame-editor.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="840"/>
        <location filename="../src/dock/texturewidget.cpp" line="851"/>
        <source>Folder Texture Help</source>
        <comment>Window title for folder texture detailed help</comment>
        <translation>Aide pour les textures de dossiers</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="840"/>
        <location filename="../src/dock/texturewidget.cpp" line="851"/>
        <source>Folder Background Texture (gray)</source>
        <translation>Texture d’arrière-plan de dossier (gris)</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="840"/>
        <source>Exact templates can be found at %1.</source>
        <comment>Opened folder texture detailed help note</comment>
        <translation>Des modèles précis sont disponibles à l’adresse %1.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="847"/>
        <source>Image for the folder icon when it is closed. Click for more details.</source>
        <comment>Tooltip for closed folder image selection.</comment>
        <translation>Image pour l’icône de dossier lorsqu’il est fermé. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="849"/>
        <source>Folder Texture: Default</source>
        <comment>Title caption for detailed folder texture help.</comment>
        <extracomment>Default folder texture detailed help</extracomment>
        <translation>Texture du dossier : Par défaut</translation>
    </message>
    <message>
        <source>Exact templates can be found at https://gitlab.io/beelzy/kame-editor.</source>
        <comment>Default folder texture detailed help note</comment>
        <translation type="vanished">Genauer Vorlagen finden Sie am https://gitlab.io/beelzy/kame-editor.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="871"/>
        <source>Image for the file icon when bottom screen grid zoom is large enough. Click for more details.</source>
        <comment>Tooltip for large file frame image selection.</comment>
        <translation>Image correspondant à l’icône de fichier lorsque le zoom de la grille sur l’écran inférieur est suffisamment important. Cliquez pour plus de détails.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="873"/>
        <source>Large File Icon</source>
        <comment>Title caption for large file icon detailed help.</comment>
        <extracomment>Large file icon detailed help</extracomment>
        <translation>Icône large de fichiers</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="875"/>
        <source>The 3DS renders icon frames with rounded corners, so some portion of the corners will not be visible. The icon is mirrored horizontally, so the image contains only the right half of the icon. The icon may also be scaled to fit in different zoom levels.</source>
        <comment>Large file icon detailed help note</comment>
        <translation>La 3DS affiche les cadres des icônes avec des coins arrondis ; une partie des coins n’est donc pas visible. L’icône est inversée horizontalement, de sorte que l’image ne contient que la moitié droite de celle-ci. L’icône peut également être redimensionnée pour s’adapter à différents niveaux de zoom.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="875"/>
        <source>Large File Icon Help</source>
        <comment>Window title for large file icon detailed help</comment>
        <translation>Aide pour l’icône large de fichiers</translation>
    </message>
    <message>
        <source>Image file for the bottom screen background.</source>
        <comment>Tooltip for bottom screen texture selection.</comment>
        <translation type="vanished">Bilddatei für unterem Bildschirmhintergrund.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="708"/>
        <source>Single</source>
        <comment>Bottom screen frame type selection option</comment>
        <translation>Seul</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="709"/>
        <source>Fast Scroll</source>
        <comment>Bottom screen frame type selection option</comment>
        <translation>Défilement rapide</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="710"/>
        <source>Slow Scroll</source>
        <comment>Bottom screen frame type selection option</comment>
        <translation>Défilement lent</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="711"/>
        <source>Page Scroll</source>
        <comment>Bottom screen frame type selection option</comment>
        <translation>Défilement de pages</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="712"/>
        <source>Bounce Scroll</source>
        <comment>Bottom screen frame type selection option</comment>
        <translation>Défilement avec rebond</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="736"/>
        <source>Bottom Screen</source>
        <comment>Title for bottom screen accordion.</comment>
        <translation>Écran inférieur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="736"/>
        <source>Textures for the bottom screen.</source>
        <comment>Tooltip for bottom screen accordion.</comment>
        <translation>Textures pour l&apos;écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="757"/>
        <source>Inner Frame</source>
        <comment>Title for inner frame colors in the bottom screen with frame type COLOR.</comment>
        <translation>Cadre intérieur</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="761"/>
        <source>Dark</source>
        <comment>Bottom screen inner frame dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="764"/>
        <source>Main</source>
        <comment>Bottom screen inner frame main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="767"/>
        <source>Light</source>
        <comment>Bottom screen inner frame light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="770"/>
        <source>Shadow</source>
        <comment>Bottom screen inner frame shadow color title</comment>
        <translation>Ombre</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="774"/>
        <source>Background</source>
        <comment>Title for background colors in the bottom screen with frame type COLOR.</comment>
        <translation>Arrière-plan</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="778"/>
        <source>Dark</source>
        <comment>Bottom screen background dark color title</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="781"/>
        <source>Main</source>
        <comment>Bottom screen background main color title</comment>
        <translation>Principal</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="784"/>
        <source>Light</source>
        <comment>Bottom screen background light color title</comment>
        <translation>Lumière</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="834"/>
        <source>Open</source>
        <comment>Title for open folder image selection.</comment>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <source>Image for the folder icon when it is opened.</source>
        <comment>Tooltip for open folder image selection.</comment>
        <translation type="vanished">Bild für Verzeichnisicon wenn es öffnet sich.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="845"/>
        <source>Default</source>
        <comment>Title for closed folder image selection.</comment>
        <translation>Défaut</translation>
    </message>
    <message>
        <source>Image for the folder icon when it is closed.</source>
        <comment>Tooltip for closed folder image selection.</comment>
        <translation type="vanished">Bild für Verzeichnisicon wenn es geschlossen ist.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="854"/>
        <source>Folder Icons</source>
        <comment>Title for folder icons accordion.</comment>
        <translation>Icônes de dossier</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="854"/>
        <source>Textures for the folder icons in the bottom screen.</source>
        <comment>Tooltip for folder icons accordion.</comment>
        <translation>Textures pour les icônes de dossier sur l’écran inférieur.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="869"/>
        <source>Large</source>
        <comment>Title for large file frame image selection.</comment>
        <translation>Large</translation>
    </message>
    <message>
        <source>Image for the file icon when bottom screen grid zoom is large enough.</source>
        <comment>Tooltip for large file frame image selection.</comment>
        <translation type="vanished">Bild für das Dateiicon wenn die untere Bildschirm Dateiskalierung groß genug ist.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="880"/>
        <source>Small</source>
        <comment>Title for small file frame image selection.</comment>
        <translation>Petit</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="882"/>
        <source>Image for the file icon when bottom screen grid zoom is small enough.</source>
        <comment>Tooltip for small file frame image selection.</comment>
        <translation>Image correspondant à l’icône de fichier lorsque le zoom de la grille sur l’écran inférieur est suffisamment réduit (3 fichiers de hauteur).</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="884"/>
        <source>Small File Icon</source>
        <comment>Title caption for small file icon detailed help.</comment>
        <extracomment>Small file icon detailed help</extracomment>
        <translation>Icône de petit fichier</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="886"/>
        <source>The 3DS renders icon frames with rounded corners, so some portion of the corners will not be visible. The icon is mirrored horizontally, so the image contains only the right half of the icon. The icon may also be scaled to fit in different zoom levels.</source>
        <comment>Small file icon detailed help note</comment>
        <translation>La 3DS affiche les cadres des icônes avec des coins arrondis ; une partie des coins n’est donc pas visible. L’icône est inversée horizontalement, de sorte que l’image ne contient que la moitié droite de celle-ci. L’icône peut également être redimensionnée pour s’adapter à différents niveaux de zoom.</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="886"/>
        <source>Small File Icon Help</source>
        <comment>Window title for small file icon detailed help</comment>
        <translation>Aide pour l’icône de petit fichier</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="889"/>
        <source>File Icons</source>
        <comment>Title for file icons accordion.</comment>
        <translation>Icônes de fichiers</translation>
    </message>
    <message>
        <location filename="../src/dock/texturewidget.cpp" line="889"/>
        <source>Textures for the file icons in the bottom screen.</source>
        <comment>Tooltip for file icons accordion.</comment>
        <translation>Textures pour les icônes de fichiers sur l’écran inférieur.</translation>
    </message>
</context>
<context>
    <name>ThumbnailWidget</name>
    <message>
        <source>Incorrect Texture Image Size</source>
        <translation type="vanished">Falsche Texturbildgroße</translation>
    </message>
    <message>
        <location filename="../src/dock/thumbnailwidget.cpp" line="46"/>
        <source>Incorrect Texture Image Size</source>
        <comment>Title for error message.</comment>
        <translation>Image Texture de taille incorrecte</translation>
    </message>
    <message>
        <location filename="../src/dock/thumbnailwidget.cpp" line="46"/>
        <source>The image you have selected is the wrong dimensions. Please use an image with a resolution of %1 x %2.</source>
        <comment>This message shows up when you try to select an image in the texture widget that&apos;s not the correct dimensions.</comment>
        <translation>L&apos;image que vous avez choisis est dans de mauvaises dimensions. Veuillez utiliser une image avec une résolution de %1 x %2.</translation>
    </message>
    <message>
        <location filename="../src/dock/thumbnailwidget.cpp" line="47"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
</context>
<context>
    <name>TopView</name>
    <message>
        <source>Internet</source>
        <translation type="vanished">Internet</translation>
    </message>
    <message>
        <location filename="../src/preview/topview.cpp" line="800"/>
        <source>Internet</source>
        <comment>Internet status text in the top screen.</comment>
        <translation>Internet</translation>
    </message>
    <message>
        <location filename="../src/preview/topview.cpp" line="935"/>
        <source>(New)</source>
        <comment>Appears in the folder tooltip in the top screen when a folder is selected.</comment>
        <translation>(Nouveau)</translation>
    </message>
</context>
<context>
    <name>color_widgets::ColorDialog</name>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_dialog.cpp" line="65"/>
        <source>Pick</source>
        <translatorcomment>Pipette de sélection des couleurs</translatorcomment>
        <translation>Pipette</translation>
    </message>
</context>
<context>
    <name>color_widgets::ColorPalette</name>
    <message>
        <location filename="../src/dock/QtColorWidgets/color_palette.cpp" line="428"/>
        <source>Unnamed</source>
        <translation>Unnamed</translation>
    </message>
</context>
<context>
    <name>color_widgets::Swatch</name>
    <message>
        <location filename="../src/dock/QtColorWidgets/swatch.cpp" line="761"/>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
</context>
<context>
    <name>global</name>
    <message>
        <source>Image Files (*.png *.jpg *.jpeg *.gif *.bmp)</source>
        <translation type="obsolete">Bilderdatei (*.png *.jpg *.gif *.bmp)</translation>
    </message>
    <message>
        <source>Nintendo BCWAV Audio Files (*.bcwav *cwav)</source>
        <translation type="obsolete">Nintendo BCWAV Audiodatei (*.bcwav *cwav)</translation>
    </message>
    <message>
        <source>Nintendo BCSTM Audio Files (*.bcstm *cstm)</source>
        <translation type="obsolete">Nintendo BCSTM Audiodatei (*.bcstm *cstm)</translation>
    </message>
</context>
</TS>
