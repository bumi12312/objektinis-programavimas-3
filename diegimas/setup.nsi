; ============================================================================
;  Studentu pazymiu programa v3.0 - diegimo paketas (NSIS)
;
;  Setup.exe sukurimas (repozicijos aplanke "diegimas"):
;      makensis setup.nsi
;  Pries tai turi buti sukompiliuota programa (Release) ir failai
;  studentai.exe bei skaiciavimai.dll padeti i aplanka "diegimas\failai"
;  (arba nurodyti kita kataloga: makensis /DFAILAI=kelias setup.nsi).
; ============================================================================

Unicode true

!define PROGRAMA      "Studentu pazymiu programa"
!define VERSIJA       "3.0"
!define LEIDEJAS      "VU"
!define AUTORIUS      "Vytautas-Paluckas"
!define EXE           "studentai.exe"
!define UNINST_RAKTAS "Software\Microsoft\Windows\CurrentVersion\Uninstall\VU-${AUTORIUS}"
!define RUNASADMIN_RAKTAS "Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Layers"

!ifndef FAILAI
  !define FAILAI "failai"
!endif

!include "MUI2.nsh"
!include "x64.nsh"

Name "${PROGRAMA} ${VERSIJA}"
OutFile "Setup.exe"
InstallDir "$PROGRAMFILES64\${LEIDEJAS}\${AUTORIUS}"   ; C:\Program Files\VU\Vytautas-Paluckas
RequestExecutionLevel admin                            ; Setup.exe paleidziamas administratoriaus teisemis
SetCompressor /SOLID lzma
ShowInstDetails show
ShowUninstDetails show

VIProductVersion "${VERSIJA}.0.0"
VIAddVersionKey "ProductName"     "${PROGRAMA}"
VIAddVersionKey "CompanyName"     "${LEIDEJAS}"
VIAddVersionKey "LegalCopyright"  "${AUTORIUS}"
VIAddVersionKey "FileDescription" "${PROGRAMA} diegimo programa"
VIAddVersionKey "FileVersion"     "${VERSIJA}"
VIAddVersionKey "ProductVersion"  "${VERSIJA}"

; ---------------------------------------------------------------- Puslapiai
!define MUI_ABORTWARNING
!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_TEXT "Paleisti programa"
!define MUI_FINISHPAGE_RUN_FUNCTION PaleistiPrograma
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\Naudojimosi instrukcija.txt"
!define MUI_FINISHPAGE_SHOWREADME_TEXT "Atidaryti naudojimosi instrukcija"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "..\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "Lithuanian"

; ------------------------------------------------- Pagalbinis makrokomandas
; Nuorodoje (.lnk) ijungia "Run as administrator" (0x20 bitas 0x15 baite).
!macro NuorodaAdministratoriui LNK
  Push $0
  Push $1
  FileOpen $0 "${LNK}" a
  FileSeek $0 0x15 SET
  FileReadByte $0 $1
  IntOp $1 $1 | 0x20
  FileSeek $0 0x15 SET
  FileWriteByte $0 $1
  FileClose $0
  Pop $1
  Pop $0
!macroend

Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP "Programa skirta tik 64 bitu Windows sistemai."
    Abort
  ${EndIf}
  SetRegView 64
FunctionEnd

Function un.onInit
  SetRegView 64
FunctionEnd

Function PaleistiPrograma
  SetOutPath "$INSTDIR\duomenys"
  Exec '"$INSTDIR\${EXE}"'
FunctionEnd

; ------------------------------------------------------------------ Diegimas
Section "Programa" SecPrograma
  SectionIn RO
  SetShellVarContext all            ; nuorodos visiems vartotojams

  ; Programos failai
  SetOutPath "$INSTDIR"
  File "${FAILAI}\${EXE}"
  File "${FAILAI}\skaiciavimai.dll"
  File "Naudojimosi instrukcija.txt"
  File /oname=LICENSE.txt "..\LICENSE"

  ; Darbo aplankas (cia programa kuria studentai*.txt ir kt. failus)
  CreateDirectory "$INSTDIR\duomenys"

  ; Programa visada paleidziama administratoriaus teisemis
  WriteRegStr HKLM "${RUNASADMIN_RAKTAS}" "$INSTDIR\${EXE}" "~ RUNASADMIN"

  ; Nuorodos: Start meniu (VU -> Vytautas-Paluckas) ir darbalaukis.
  ; SetOutPath nustato nuorodos darbo aplanka ("Start in").
  SetOutPath "$INSTDIR\duomenys"
  CreateDirectory "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}"
  CreateShortCut "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}\${PROGRAMA}.lnk" "$INSTDIR\${EXE}" "" "$INSTDIR\${EXE}" 0
  !insertmacro NuorodaAdministratoriui "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}\${PROGRAMA}.lnk"
  CreateShortCut "$DESKTOP\${PROGRAMA}.lnk" "$INSTDIR\${EXE}" "" "$INSTDIR\${EXE}" 0
  !insertmacro NuorodaAdministratoriui "$DESKTOP\${PROGRAMA}.lnk"
  CreateShortCut "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}\Naudojimosi instrukcija.lnk" "$INSTDIR\Naudojimosi instrukcija.txt"
  CreateShortCut "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}\Duomenu aplankas.lnk" "$INSTDIR\duomenys"
  CreateShortCut "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}\Isdiegti.lnk" "$INSTDIR\Isdiegti.exe"

  ; Isdiegimo programa ir irasas "Programos ir funkcijos" sarase
  SetOutPath "$INSTDIR"
  WriteUninstaller "$INSTDIR\Isdiegti.exe"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "DisplayName"     "${PROGRAMA} (${AUTORIUS})"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "DisplayVersion"  "${VERSIJA}"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "Publisher"       "${LEIDEJAS} - ${AUTORIUS}"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "DisplayIcon"     "$INSTDIR\${EXE}"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "InstallLocation" "$INSTDIR"
  WriteRegStr   HKLM "${UNINST_RAKTAS}" "UninstallString" '"$INSTDIR\Isdiegti.exe"'
  WriteRegDWORD HKLM "${UNINST_RAKTAS}" "NoModify" 1
  WriteRegDWORD HKLM "${UNINST_RAKTAS}" "NoRepair" 1
  WriteRegDWORD HKLM "${UNINST_RAKTAS}" "EstimatedSize" 4096
SectionEnd

; ---------------------------------------------------------------- Isdiegimas
Section "Uninstall"
  SetShellVarContext all

  Delete "$DESKTOP\${PROGRAMA}.lnk"
  RMDir /r "$SMPROGRAMS\${LEIDEJAS}\${AUTORIUS}"
  RMDir "$SMPROGRAMS\${LEIDEJAS}"          ; istrinamas tik jei tuscias

  Delete "$INSTDIR\${EXE}"
  Delete "$INSTDIR\skaiciavimai.dll"
  Delete "$INSTDIR\Naudojimosi instrukcija.txt"
  Delete "$INSTDIR\LICENSE.txt"
  RMDir /r "$INSTDIR\duomenys"
  Delete "$INSTDIR\Isdiegti.exe"
  RMDir "$INSTDIR"
  RMDir "$PROGRAMFILES64\${LEIDEJAS}"      ; istrinamas tik jei tuscias

  DeleteRegValue HKLM "${RUNASADMIN_RAKTAS}" "$INSTDIR\${EXE}"
  DeleteRegKey HKLM "${UNINST_RAKTAS}"
SectionEnd
