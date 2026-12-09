#define NombreJuego "Helicopter Rescue"
#define ExeJuego "HelicopterRescue.exe"
#define VersionJuego "1.0.0"

[Setup]
AppId={{8C3F1E52-6A4B-4D2E-9B71-3F0A5C9E2D41}
AppName={#NombreJuego}
AppVersion={#VersionJuego}
AppVerName={#NombreJuego} {#VersionJuego}
AppPublisher=Programacion 3
DefaultDirName={autopf}\{#NombreJuego}
DefaultGroupName={#NombreJuego}
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=salida
OutputBaseFilename=Setup_HelicopterRescue
SetupIconFile=..\recursos\icono.ico
UninstallDisplayIcon={app}\{#ExeJuego}
UninstallDisplayName={#NombreJuego}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[Tasks]
Name: "escritorio"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
Source: "deploy\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#NombreJuego}"; Filename: "{app}\{#ExeJuego}"; WorkingDir: "{app}"
Name: "{group}\Desinstalar {#NombreJuego}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#NombreJuego}"; Filename: "{app}\{#ExeJuego}"; WorkingDir: "{app}"; Tasks: escritorio

[Run]
Filename: "{app}\{#ExeJuego}"; Description: "{cm:LaunchProgram,{#NombreJuego}}"; Flags: nowait postinstall skipifsilent
