

!define MUI_PRODUCT "BouncySS" ;Define your own software name here
!define MUI_VERSION "0.1" ;Define your own software version here

!include "MUI.nsh"
  
;--------------------------------
;Configuration

  ;General
  OutFile "setup.exe"

  ;Folder selection page
  InstallDir "$PROGRAMFILES\${MUI_PRODUCT}"
  
  ;Remember install folder
  InstallDirRegKey HKCU "Software\${MUI_PRODUCT}" ""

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
;Languages
 
  !insertmacro MUI_LANGUAGE "English"
  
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
  !insertmacro MUI_RESERVEFILE_WELCOMEFINISHPAGE

;--------------------------------
;Installer Sections

Section "bouncy.scr" SecCopyUI

  SetOutPath "$SYSDIR"
  File ".\release\BouncySS.scr"

  SetOutPath "$INSTDIR"
  File ".\BouncySS.zip"
  
  ;Store install folder
  WriteRegStr HKCU "Software\${MUI_PRODUCT}" "" $INSTDIR
    
  ;Create uninstaller
  WriteUninstaller "$INSTDIR\Uninstall.exe"

SectionEnd


Section "BouncySS.zip" SecCopySource

  SetOutPath "$INSTDIR"
  File ".\BouncySS.zip"

SectionEnd


;--------------------------------
;Descriptions

!insertmacro MUI_FUNCTIONS_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${SecCopyUI} $(DESC_SecCopyUI)
  !insertmacro MUI_DESCRIPTION_TEXT ${SecCopySource} $(DESC_SecCopySource)
!insertmacro MUI_FUNCTIONS_DESCRIPTION_END


;--------------------------------
;Uninstaller Section

Section "Uninstall"

  ;Add your stuff here

  Delete "$SYSDIR\BouncySS.scr"
  Delete "$INSTDIR\source.zip"
  Delete "$INSTDIR\Uninstall.exe"

  RMDir "$INSTDIR"

  DeleteRegKey /ifempty HKCU "Software\${MUI_PRODUCT}"

  !insertmacro MUI_UNFINISHHEADER

SectionEnd
