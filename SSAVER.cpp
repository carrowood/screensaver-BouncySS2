

/****************************************************************************

    PROGRAM: SSAVER.C     

    PURPOSE: A bare bones shell for a Win32 screen saver
 

****************************************************************************/

#include <windows.h>            /* required for all Windows applications */
#include <scrnsave.h>
//#include <stdlib.h>
#include <commctrl.h>

#include "ssaver.h"
#include "doframe.h"
#include "resource.h"

#define REGSTR_PATH_CONFIG  ("Software\\GPL\\BeforeDark\\Bouncy Ball Saver")


UINT wTimer = 0;    // Timer id
HWND hwndSpeed = 0;
class TSaverSettings; TSaverSettings *ss=NULL;




/*
 * RegisterDialogClasses -- Entry point for registering window classes 
 *                          required by configuration dialog box.
 */
BOOL WINAPI RegisterDialogClasses(HANDLE hInst)
{
	return TRUE;
}

/****************************************************************************

    FUNCTION: GetColor(HWND hWnd, COLORREF rgbCurrent)

    PURPOSE:  Displays a color dialog and returns the users selected color

****************************************************************************/
COLORREF  GetColor(HWND hWnd, COLORREF rgbCurrent){

	CHOOSECOLOR cc;                 // common dialog box structure 
	static COLORREF acrCustClr[16]; // array of custom colors 

	// Initialize CHOOSECOLOR 
	ZeroMemory(&cc, sizeof(CHOOSECOLOR));
	cc.lStructSize = sizeof(CHOOSECOLOR);
	cc.hwndOwner = hWnd;
	cc.lpCustColors = (LPDWORD) acrCustClr;
	cc.rgbResult = rgbCurrent;
	cc.Flags = CC_FULLOPEN | CC_RGBINIT;


	if (ChooseColor(&cc)==TRUE) {
		return cc.rgbResult;
	}else{
		return rgbCurrent;
	}


}

/*
 * ScreenSaverConfigureDialog -- Process the screen saver configuration
 *                               messages for the config dialog
 *
 */
BOOL WINAPI ScreenSaverConfigureDialog(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	HWND hwndControl;

    switch(Msg)
    {
		case WM_INITDIALOG :
		InitSS();

		 //how many positions (counting from 0)
		  SendDlgItemMessage(hWnd, IDC_SPEED, TBM_SETRANGE,(WPARAM) TRUE,(LPARAM) MAKELONG(0, 4));
		  SendDlgItemMessage(hWnd, IDC_FIXEDBALLSIZE, TBM_SETRANGE,(WPARAM) TRUE,(LPARAM) MAKELONG(0, 4));
		  SendDlgItemMessage(hWnd, IDC_BALLCOUNT, TBM_SETRANGE,(WPARAM) TRUE,(LPARAM) MAKELONG(0, 9));

		  //Sets the initial slider position
		  SendDlgItemMessage(hWnd, IDC_SPEED, TBM_SETPOS,(WPARAM) TRUE, (LPARAM) ss->iSpeed);
		  SendDlgItemMessage(hWnd, IDC_FIXEDBALLSIZE, TBM_SETPOS,(WPARAM) TRUE, (LPARAM) ss->iFixedBallSize);
		  SendDlgItemMessage(hWnd, IDC_BALLCOUNT, TBM_SETPOS,(WPARAM) TRUE, (LPARAM) ss->iBallCount);

		  //Set the initial state (checked or not)
		  CheckDlgButton ( hWnd, IDC_RANDOMBALLCOLOR, ss->bRandomizeBallColor ? BST_CHECKED : BST_UNCHECKED );
		  CheckDlgButton ( hWnd, IDC_RANDOMBALLCOUNT, ss->bRandomizeBallCount ? BST_CHECKED : BST_UNCHECKED );
		  CheckDlgButton ( hWnd, IDC_RANDOMBALLSIZE, ss->bRandomizeBallSize ? BST_CHECKED : BST_UNCHECKED );

		  CheckDlgButton ( hWnd, IDC_SHOWINFO, ss->bShowConfig ? BST_CHECKED : BST_UNCHECKED );
		  CheckDlgButton ( hWnd, IDC_COLORMORPHS, ss->bColorMorphs ? BST_CHECKED : BST_UNCHECKED );

		  //disable the Ball Color Selection button if the Random btn is checked
		hwndControl = GetDlgItem(hWnd, IDC_FIXEDBALLCOLOR );  //get the button
		EnableWindow (hwndControl, !ss->bRandomizeBallColor);

		  //disable the Ball Count Selection button if the Random btn is checked
		hwndControl = GetDlgItem(hWnd, IDC_BALLCOUNT );  //get the button
		EnableWindow (hwndControl, !ss->bRandomizeBallCount);

		  //disable the Ball Size slider if the Random btn is checked
		hwndControl = GetDlgItem(hWnd, IDC_FIXEDBALLSIZE );  //get the button
		EnableWindow (hwndControl, !ss->bRandomizeBallSize);

		  return FALSE;

        case WM_COMMAND:
			switch(LOWORD(wParam))
            {
                case IDOK:  // Save and exit the dialog
					ss->iSpeed = SendDlgItemMessage ( hWnd, IDC_SPEED, TBM_GETPOS, 0, 0 );
					ss->iBallCount = SendDlgItemMessage ( hWnd, IDC_BALLCOUNT, TBM_GETPOS, 0, 0 );
					ss->iFixedBallSize = SendDlgItemMessage ( hWnd, IDC_FIXEDBALLSIZE, TBM_GETPOS, 0, 0 );
					ss->bRandomizeBallColor = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLCOLOR ));
					ss->bRandomizeBallCount = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLCOUNT ));
					ss->bRandomizeBallSize = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLSIZE ));
					ss->bShowConfig = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_SHOWINFO ));
					ss->bColorMorphs = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_COLORMORPHS ));
					ss->WriteConfigRegistry(REGSTR_PATH_CONFIG);
				case IDCANCEL:  // Exit the dialog
					EndDialog(hWnd, 42);
					break;
				case IDC_FIXEDBALLCOLOR:
					ss->FixedBallColor = GetColor(hWnd, ss->FixedBallColor);
					break;
				case IDC_RANDOMBALLCOUNT:
					hwndControl = GetDlgItem(hWnd, IDC_BALLCOUNT );
					EnableWindow (hwndControl, BST_CHECKED != IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLCOUNT));
					break;
				case IDC_RANDOMBALLCOLOR:
					hwndControl = GetDlgItem(hWnd, IDC_FIXEDBALLCOLOR );
					EnableWindow (hwndControl, BST_CHECKED != IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLCOLOR));
					break;
				case IDC_RANDOMBALLSIZE:
					hwndControl = GetDlgItem(hWnd, IDC_FIXEDBALLSIZE );
					EnableWindow (hwndControl, BST_CHECKED != IsDlgButtonChecked ( hWnd, IDC_RANDOMBALLSIZE));
					break;
                case IDC_EXIT:
					EndDialog(hWnd, 42);
					break;
            }
        break;

        default:
		    return FALSE;
        break;
    }
    return TRUE;
}


				       
/****************************************************************************

    FUNCTION: ScreenSaverProc(HWND, UINT, WPARAM, LPARAM)

    PURPOSE:  Processes screen saver messages

****************************************************************************/

LRESULT CALLBACK ScreenSaverProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{   
	switch (msg) {

	case WM_CREATE:
		InitSS();

	case WM_TIMER:
        // Show a frame of our animation
		DrawFrameNoFlicker(hWnd, ss);
		return 0;
	
    case WM_ERASEBKGND:        

		// Tell windows to send us timer messages
        wTimer = SetTimer(hWnd, 0, 110-((ss->iSpeed +1)*20), NULL);  
		break;       

    case WM_DESTROY:            /* message: window being destroyed */
		if (wTimer) // Stop our timer if it was created
			KillTimer(hWnd, wTimer); 
		break;              
    }  
    
    return DefScreenSaverProc(hWnd, msg, wParam, lParam); 
}

void InitSS(){
		if(ss==NULL){
			ss=new TSaverSettings();
			ss->ReadConfigRegistry(REGSTR_PATH_CONFIG);
		}
}