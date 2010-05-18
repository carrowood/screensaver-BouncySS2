!include "MUI2.nsh"
;--------------------------------
;Pages

  !insertmacro MUI_PAGE_LICENSE ".\gpl.txt"
  !insertmacro MUI_PAGE_COMPONENTS
  !insertmacro MUI_PAGE_DIRECTORY
  !insertmacro MUI_PAGE_INSTFILES
  
  !insertmacro MUI_UNPAGE_CONFIRM
  !insertmacro MUI_UNPAGE_INSTFILES
;--------------------------------
;Languages
 
  !insertmacro MUI_LANGUAGE "English"
;--------------------------------
;Language Strings

  ;Description
  LangString DESC_SecCopyUI ${LANG_ENGLISH} "Copy the bouncy.scr file to the Windows system folder."
  LangString DESC_SecCopySource ${LANG_ENGLISH} "Copy the zipped source files to the application folder."
  LangString DESC_SecCreateShortCuts ${LANG_ENGLISH} "Create shortcuts in your start menu."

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
  InstallDir "$PROGRAMFILES\Cybertivity\BouncySS"
  
  ;Remember install folder
  InstallDirRegKey HKCU "Software\Cybertivity\BouncySS" ""
  
  RequestExecutionLevel admin
    
  Icon ".\ball.ico"
  UninstallIcon ".\ball.ico"
  ;BGGradient 000000 800000 FFFFFF
  ;InstallColors FF8080 000030
  XPStyle on
  BrandingText "Cybertivity"
  
;--------------------------------
;Data
  
  LicenseData ".\gpl.txt"
  LicenseText "This screensaver is open source under the terms of the GPL.  You must accept it before installing."
  LicenseForceSelection checkbox

;--------------------------------
;Reserve Files

  ;Things that need to be extracted on first (keep these lines before any File command!)
  ;Only useful for BZIP2 compression
  ;!insertmacro MUI_RESERVEFILE_WELCOMEFINISHPAGE

;--------------------------------
;Installer Sections

Section "bouncy.scr" 0

  SetOutPath "$SYSDIR"
  File ".\release\BouncySS.scr"

  SetOutPath "$INSTDIR"
  File ".\release\BouncySS.zip"
  File ".\release\BouncySS.scr"
  
  ;Store install folder
  WriteRegStr HKCU "Software\Cybertivity\BouncySS" "" $INSTDIR
    
  ;Create uninstaller
  WriteUninstaller "$INSTDIR\Uninstall.exe"

SectionEnd


Section "BouncySS.zip" 1

  SetOutPath "$INSTDIR"
  File ".\release\BouncySS.zip"

SectionEnd

Section "Start Menu Shortcuts" 3

  CreateDirectory "$SMPROGRAMS\Cybertivity\BouncySS"
  CreateShortCut "$SMPROGRAMS\Cybertivity\BouncySS\Uninstall.lnk" "$INSTDIR\uninstall.exe" "" "$INSTDIR\uninstall.exe" 0
  CreateShortCut "$SMPROGRAMS\Cybertivity\BouncySS\Run BouncySS.lnk" "$INSTDIR\BouncySS.scr" "" "$INSTDIR\BouncySS.scr" 0
  ;CreateShortCut "$SMPROGRAMS\Cybertivity\BouncySS\Configure BouncySS.lnk" "$INSTDIR\BouncySS.scr" "/c" "$INSTDIR\BouncySS.scr" 0
  
SectionEnd

;--------------------------------
;Descriptions

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
!insertmacro MUI_DESCRIPTION_TEXT 0 $(DESC_SecCopyUI)
!insertmacro MUI_DESCRIPTION_TEXT 1 $(DESC_SecCopySource)
!insertmacro MUI_DESCRIPTION_TEXT 2 $(DESC_SecCreateShortCuts)
!insertmacro MUI_FUNCTION_DESCRIPTION_END


;--------------------------------
;Uninstaller Section

Section "Uninstall"

  Delete "$SYSDIR\BouncySS.scr"
  Delete "$INSTDIR\BouncySS.scr"
  Delete "$INSTDIR\BouncySS.zip"
  Delete "$INSTDIR\Uninstall.exe"
  
  ; Remove shortcuts, if any
  Delete "$SMPROGRAMS\Cybertivity\BouncySS\*.*"  
  
  ; Remove directories used  
  RMDir "$INSTDIR"
  RMDir "$SMPROGRAMS\Cybertivity\BouncySS"
  RMDir "$SMPROGRAMS\Cybertivity\"  ;Without /r, the directory will only be removed if it is completely empty
  
  DeleteRegKey /ifempty HKCU "Software\Cybertivity\BouncySS"
  ;DeleteRegKey HKCU "Software\GPL\BeforeDark\Bouncy Ball Saver"

SectionEnd

Function .onInit
  # set section 'bouncy.scr' as selected and read-only
  IntOp $0 ${SF_SELECTED} | ${SF_RO}
  SectionSetFlags 0 $0  ;index=0
FunctionEnd
