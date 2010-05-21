
#include "TSaverSettings.h"
#include <windows.h>

/****************************************************************************

    CLASS: TSaverSettings()

    PURPOSE:  Reads/Writes/holds ss config vars

****************************************************************************/


TSaverSettings::TSaverSettings() {}

void TSaverSettings::ReadConfigRegistry(char szRegPath[]){ 
	//set some defaults
	bRandomizeBallColor=TRUE;
	bRandomizeBallSize=TRUE;
	bRandomizeBallCount=TRUE;
	bShowConfig=TRUE;
	bColorMorphs=TRUE;
	FixedBallColor=RGB(255,0,0);
	iSpeed = 2;
	iFixedBallSize = 2;
	iBallCount = 5;

	LONG res; HKEY skey; DWORD valtype, valsize, val;
	res=RegOpenKeyEx(HKEY_CURRENT_USER,szRegPath,0,KEY_ALL_ACCESS,&skey);
	if (res!=ERROR_SUCCESS) return;
	valsize=sizeof(val); 
	
	res=RegQueryValueEx(skey,"RandomizeBallSize",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bRandomizeBallSize=val;

	res=RegQueryValueEx(skey,"RandomizeBallColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bRandomizeBallColor=val;

	res=RegQueryValueEx(skey,"RandomizeBallCount",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bRandomizeBallCount=val;

	res=RegQueryValueEx(skey,"Show Info",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowConfig=val;

	res=RegQueryValueEx(skey,"Color Morphs",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bColorMorphs=val;
	
	res=RegQueryValueEx(skey,"Speed",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) iSpeed=val;
	
	res=RegQueryValueEx(skey,"BallCount",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) iBallCount=val;
	
	res=RegQueryValueEx(skey,"FixedBallSize",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) iFixedBallSize=val;

	res=RegQueryValueEx(skey,"FixedBallColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) FixedBallColor=val;

	RegCloseKey(skey);
}  

void TSaverSettings::WriteConfigRegistry(char szRegPath[]){ 
	LONG res; HKEY skey; DWORD val, disp;
	res=RegCreateKeyEx(HKEY_CURRENT_USER,szRegPath,0,NULL,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,&skey,&disp);
	if (res!=ERROR_SUCCESS) return;
	
	val=bRandomizeBallSize; RegSetValueEx(skey,"RandomizeBallSize",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bRandomizeBallColor; RegSetValueEx(skey,"RandomizeBallColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bRandomizeBallCount; RegSetValueEx(skey,"RandomizeBallCount",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bShowConfig; RegSetValueEx(skey,"Show Info",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bColorMorphs; RegSetValueEx(skey,"Color Morphs",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=iSpeed; RegSetValueEx(skey,"Speed",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=iBallCount; RegSetValueEx(skey,"BallCount",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=iFixedBallSize; RegSetValueEx(skey,"FixedBallSize",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=FixedBallColor; RegSetValueEx(skey,"FixedBallColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));

	RegCloseKey(skey);
}
