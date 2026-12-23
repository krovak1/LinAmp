Unicode true
Icon "..\src\app\images\ico\qmmp.ico"
Name "LinAmp"
OutFile "..\dist\LinAmp-${VERSION}-x64-Setup.exe"
RequestExecutionLevel user
InstallDir "$LOCALAPPDATA\Programs\LinAmp"
SetCompressor lzma
Page license
LicenseData "..\COPYING"
Page instfiles
UninstPage uninstConfirm
UninstPage instfiles
Section
  SetOutPath "$INSTDIR"
  File /r "..\stage-windows\bin"
  File /r "..\stage-windows\lib"
  File /r "..\stage-windows\share"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateShortcut "$SMPROGRAMS\LinAmp.lnk" "$INSTDIR\bin\linamp.exe"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\LinAmp" "DisplayName" "LinAmp"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\LinAmp" "DisplayVersion" "${VERSION}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\LinAmp" "UninstallString" '"$INSTDIR\Uninstall.exe"'
SectionEnd
Section "Uninstall"
  Delete "$SMPROGRAMS\LinAmp.lnk"
  DeleteRegKey HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\LinAmp"
  !include "..\remove.nsh"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
SectionEnd
