
#include "TSaverSettings.h"
#include <windows.h>

/****************************************************************************

    CLASS: TSaverSettings()

    PURPOSE:  Reads/Writes/holds ss config vars

****************************************************************************/


TSaverSettings::TSaverSettings() {}

void TSaverSettings::ReadConfigRegistry(char szRegPath[]){ 
	//set some defaults
	bShowPosition=false;
	bShowConfig=TRUE;
	LONG res; HKEY skey; DWORD valtype, valsize, val;
	res=RegOpenKeyEx(HKEY_CURRENT_USER,szRegPath,0,KEY_ALL_ACCESS,&skey);
	if (res!=ERROR_SUCCESS) return;
	valsize=sizeof(val); 

	res=RegQueryValueEx(skey,"Show Position",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowPosition=val;

	res=RegQueryValueEx(skey,"Show Info",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowConfig=val;
	
	res=RegQueryValueEx(skey,"Speed",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) iSpeed=val;
	RegCloseKey(skey);
}  

void TSaverSettings::WriteConfigRegistry(char szRegPath[]){ 
	LONG res; HKEY skey; DWORD val, disp;
	res=RegCreateKeyEx(HKEY_CURRENT_USER,szRegPath,0,NULL,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,&skey,&disp);
	if (res!=ERROR_SUCCESS) return;
	
	val=bShowPosition; RegSetValueEx(skey,"Show Position",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bShowConfig; RegSetValueEx(skey,"Show Info",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=iSpeed; RegSetValueEx(skey,"Speed",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));

	RegCloseKey(skey);
}
