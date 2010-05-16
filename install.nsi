!include "MUI.nsh"
  
;--------------------------------
;Languages
 
  !insertmacro MUI_LANGUAGE "English"
;--------------------------------

;Configuration
  ;General
  Name "BouncySS" ;Define your own software name here
  OutFile "setup.exe"
  VIProductVersion "0.3.0.0"
  VIAddVersionKey /LANG=${LANG_ENGLISH} "FileVersion" "0.3.0"
  VIAddVersionKey /LANG=${LANG_ENGLISH} "LegalCopyright" "© Chris Arrowood"
  VIAddVersionKey /LANG=${LANG_ENGLISH} "FileDescription" "BouncySS Screen Saver"

  ;Folder selection page
  InstallDir "$PROGRAMFILES\BouncySS"
  
  ;Remember install folder
  InstallDirRegKey HKCU "Software\BouncySS" ""
  
  RequestExecutionLevel admin
  
  Page license
  Page components 
  Page directory
  Page instfiles
  UninstPage uninstConfirm
  UninstPage instfiles
  
;--------------------------------
;Modern UI Configuration

  !define MUI_WELCOMEPAGE
  !define MUI_LICENSEPAGE
  !define MUI_COMPONENTSPAGE
  !define MUI_DIRECTORYPAGE
  !define MUI_FINISHPAGE
  
  !define MUI_ABORTWARNING
  
  !define MUI_UNINSTALLER
  !define MUI_UNCONFIRMPAGE
  
;--------------------------------
;Language Strings

  ;Description
  LangString DESC_SecCopyUI ${LANG_ENGLISH} "Copy the bouncy.scr file to the Windows system folder."
  LangString DESC_SecCopySource ${LANG_ENGLISH} "Copy the zipped source files to the application folder."

;--------------------------------
;Data
  
  LicenseData ".\gpl.txt"
  
;--------------------------------
;Reserve Files

  ;Things that need to be extracted on first (keep these lines before any File command!)
  ;Only useful for BZIP2 compression
  ;!insertmacro MUI_RESERVEFILE_WELCOMEFINISHPAGE

;--------------------------------
;Installer Sections

Section "bouncy.scr" SecCopyUI

  SetOutPath "$SYSDIR"
  File ".\release\BouncySS.scr"

  SetOutPath "$INSTDIR"
  File ".\release\BouncySS.zip"
  File ".\release\BouncySS.scr"
  
  ;Store install folder
  WriteRegStr HKCU "Software\BouncySS" "" $INSTDIR
    
  ;Create uninstaller
  WriteUninstaller "$INSTDIR\Uninstall.exe"

SectionEnd


Section "BouncySS.zip" SecCopySource

  SetOutPath "$INSTDIR"
  File ".\release\BouncySS.zip"

SectionEnd

Section "Start Menu Shortcuts"

  CreateDirectory "$SMPROGRAMS\BouncySS"
  CreateShortCut "$SMPROGRAMS\BouncySS\Uninstall.lnk" "$INSTDIR\uninstall.exe" "" "$INSTDIR\uninstall.exe" 0
  CreateShortCut "$SMPROGRAMS\BouncySS\Run BouncySS.lnk" "$INSTDIR\BouncySS.scr" "" "$INSTDIR\BouncySS.scr" 0
  ;CreateShortCut "$SMPROGRAMS\BouncySS\Configure BouncySS.lnk" "$INSTDIR\BouncySS.scr" "/c" "$INSTDIR\BouncySS.scr" 0
  
SectionEnd

;--------------------------------
;Descriptions

;!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
;!insertmacro MUI_DESCRIPTION_TEXT ${SecCopyUI} $(DESC_SecCopyUI)
;!insertmacro MUI_DESCRIPTION_TEXT ${SecCopySource} $(DESC_SecCopySource)
;!insertmacro MUI_FUNCTION_DESCRIPTION_END


;--------------------------------
;Uninstaller Section

Section "Uninstall"

  Delete "$SYSDIR\BouncySS.scr"
  Delete "$INSTDIR\BouncySS.scr"
  Delete "$INSTDIR\source.zip"
  Delete "$INSTDIR\Uninstall.exe"

  
  ; Remove directories used  
  RMDir "$INSTDIR"
  RMDir "$SMPROGRAMS\BouncySS"
  
  ; Remove shortcuts, if any
  Delete "$SMPROGRAMS\BouncySS\*.*"  
  
  DeleteRegKey /ifempty HKCU "Software\BouncySS"
  ;DeleteRegKey HKCU "Software\GPL\BeforeDark\Bouncy Ball Saver"

SectionEnd

