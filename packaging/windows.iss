; Per-user installer: no administrator rights, and a newer setup updates in place.
#if Arch == "arm64"
  #define Allowed "arm64"
#else
  #define Allowed "x64compatible"
#endif

[Setup]
AppId={{7B1F4C62-2D0E-4E8B-9C55-3A6C1E9F4D21}
AppName=Kaiju Editor
AppVersion={#Version}
AppPublisher=BakuretsuBaka
AppPublisherURL=https://github.com/BakuretsuBaka/Kaiju-Editor
DefaultDirName={autopf}\Kaiju Editor
DefaultGroupName=Kaiju Editor
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed={#Allowed}
ArchitecturesInstallIn64BitMode={#Allowed}
OutputDir={#Output}
OutputBaseFilename=Kaiju-Editor-{#Version}-windows-{#Arch}-setup
SetupIconFile=..\resources\icons\kaiju-editor.ico
UninstallDisplayIcon={app}\kaiju-editor.exe
LicenseFile=..\LICENSE.txt
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes

[Files]
Source: "{#Source}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Kaiju Editor"; Filename: "{app}\kaiju-editor.exe"
Name: "{autodesktop}\Kaiju Editor"; Filename: "{app}\kaiju-editor.exe"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Flags: unchecked

[Run]
Filename: "{app}\kaiju-editor.exe"; Description: "{cm:LaunchProgram,Kaiju Editor}"; Flags: nowait postinstall
