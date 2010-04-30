#include <windows.h>
#include <scrnsave.h>
#include <commctrl.h>
#include <stdio.h>
#include "TSaverSettings.h"

#define szAppName	"Bouncy 0.3"
#define szAuthor	"Written by Chris Arrowood, © 2003-2010"
#define szPreview	"Bouncy Ball"


HBITMAP hbmBall, hbmMask;
BITMAP bm;

int ballX =0;
int ballY = 0;

int deltaValue = 4;
int deltaX = 4;
int deltaY = 4;
bool bGraphicsLoaded = false;
;

// A simple routine to draw something on the screen
void PrintError(HWND hWnd, char szErrText[])
{
	HDC hDC = GetDC(hWnd); // Get the DC for the window

	SetBkColor(hDC, RGB(0,0,0));
    SetTextColor(hDC, RGB(255,0,0));

	RECT rc;
	GetClientRect(hWnd, &rc);
	COLORREF g_rgbBackground = RGB(255, 255, 255);
	COLORREF g_rgbCustom[16] = {0};
	HFONT hf;
	long lfHeight;		
	lfHeight = -MulDiv(10, GetDeviceCaps(hDC, LOGPIXELSY), 72);
	hf = CreateFont(lfHeight, 0, 0, 0, 0, TRUE, 0, 0, 0, 0, 0, 0, 0, "Times New Roman");
	DrawText(hDC, szErrText, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	DeleteDC(hDC);

}

void PrintCoordinates(HDC hDC, bool bShowConfigEnabled){
		char str[50];
		int iPosition = 25;
		if(bShowConfigEnabled) iPosition = 55;
		sprintf(str, "%d,%d; Offset X,Y=%d,%-10d", ballX, ballY, deltaX, deltaY); 

		SetBkColor(hDC, RGB(0, 0, 0));
		SetTextColor(hDC, RGB(120, 120, 120));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - iPosition, str, strlen(str));
}

bool LoadGraphics(){
	//fChildPreview is defined in scrnsave.h and tells us if we are in preview mode
	//hMainInstance is also declared there
	if(!bGraphicsLoaded){
		if (fChildPreview){
			hbmBall = LoadBitmap(hMainInstance, "SMALLBALLBMP");
			hbmMask = LoadBitmap(hMainInstance, "SMALLMASKBMP");
			bGraphicsLoaded = true;
		}else{
			hbmBall = LoadBitmap(hMainInstance, "BALLBMP");
			hbmMask = LoadBitmap(hMainInstance, "MASKBMP");
			bGraphicsLoaded = true;
		}


		if (!hbmBall || !hbmMask) {
		//if (hbmBall==0 || hbmMask==0) {			
			return false;
		}
	}
	return true;
}

void SetBallSpeed(int iSpeed){

	deltaValue = (iSpeed+1) * 5;  //making this multiplier too high makes it "skip" and flicker

	if (fChildPreview){
		if(deltaValue>1){
			deltaValue = deltaValue/2;
		}
	}
	if(deltaX<0){
		deltaX = deltaValue * (-1);
	}else{
		deltaX = deltaValue;
	}
	if(deltaY<0){
		deltaY = deltaValue * (-1);
	}else{
		deltaY = deltaValue;
	}
}


void DrawBall(HDC hdc) {
	HDC hdcMemory;
	hdcMemory = CreateCompatibleDC(hdc);

	SelectObject(hdcMemory, hbmMask);
	BitBlt(hdc, ballX, ballY, bm.bmWidth, bm.bmHeight, hdcMemory, 0, 0, SRCAND);

	SelectObject(hdcMemory, hbmBall);
	BitBlt(hdc, ballX, ballY, bm.bmWidth, bm.bmHeight, hdcMemory, 0, 0, SRCPAINT);

	DeleteDC(hdcMemory);
}

int CalculateRandomOffSet(int iOrigValue){
	// Seed the random number generator
    srand(GetTickCount());

	int i_rand = (rand() % 49-24); //creates a random number tween -25 and 25

	//only occasionally return a random, not every time; this lessens the unpredictability
	//but still makes sure that the ss covers the whole screen eventaully
	if ( i_rand > 10 ){  //the higher the number i am comparing the less likely to be random and the more drastic the offset
		//if the iOrigValue was negative then the rand value should be; This prevents it from bouncing in the same direction that it came from (unnatural)
		if(iOrigValue>0){
			return i_rand;
		}else{
			return i_rand * -1;
		}
	}else{
		return iOrigValue;
	}
}

void UpdateBall(RECT rc) {

	ballX += deltaX;
	ballY += deltaY;

	if (ballX < 0) {
		ballX = 0;
		deltaX = deltaValue;
		deltaY = CalculateRandomOffSet(deltaY);  //adds unpredictability to the balls "bounce"; 
	} else if (ballX + bm.bmWidth > rc.right) {
		ballX = rc.right - bm.bmWidth;
		deltaX = -deltaValue;
		deltaY = CalculateRandomOffSet(deltaY);  //adds unpredictability to the balls "bounce"; 
	}

	if (ballY < 0) {
		ballY = 0;
		deltaY = deltaValue;
		deltaX = CalculateRandomOffSet(deltaX);	//see note above re unpredictability
	} else if (ballY + bm.bmHeight > rc.bottom) {
		ballY = rc.bottom - bm.bmHeight;
		deltaY = -deltaValue;
		deltaX = CalculateRandomOffSet(deltaX);	//see note above re unpredictability
	}
}

// Draw my screensaver to the screen here
void DrawFrame(HDC hDC, TSaverSettings *ss, RECT rc)
{
	InitCommonControls();

    // If we didn't get a DC for the window then bail
    if (!hDC) return;

	if(!LoadGraphics()){ 
		//PrintError(hWnd, "Error in DrawFrame: Load of resources failed."); 
		return;
	}

	GetObject(hbmBall, sizeof(bm), &bm);

	if(ss->bShowConfig){
		SetBkColor(hDC, RGB(0, 0, 0));
		SetTextColor(hDC, RGB(120, 120, 120));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 40, szAppName, strlen(szAppName));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 25, szAuthor, strlen(szAuthor));
	}

	if(ss->bShowPosition) PrintCoordinates(hDC,ss->bShowConfig);

	if (hbmBall && hbmMask) {
		UpdateBall(rc);
		DrawBall(hDC);
	}
}     

void DrawFrameNoFlicker(HWND hWnd, TSaverSettings *ss){
	RECT rc;
    HDC hdcMem;
    HBITMAP hbmMem;
	HBITMAP hbmOld;
    HBRUSH hbrBkGnd;


	HDC hDC = GetDC(hWnd); // Get the DC for the window

    // Get the size of the client rectangle.
    GetClientRect(hWnd, &rc);

    // Create a compatible DC.
    hdcMem = CreateCompatibleDC(hDC);

    // Create a bitmap big enough for our client rectangle.
    hbmMem = CreateCompatibleBitmap(hDC, rc.right-rc.left, rc.bottom-rc.top);

    // Select the bitmap into the off-screen DC.
    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmMem);
	//SelectObject(hdcMem, hbmMem);

    // Erase the background.
    hbrBkGnd = CreateSolidBrush(BLACK_BRUSH);
    FillRect(hdcMem, &rc, hbrBkGnd);
    DeleteObject(hbrBkGnd);

///////////  <my code>
	DrawFrame(hdcMem,ss, rc);
///////////   </my code>

	 //
    // Blt the changes to the screen DC.
    //v

    BitBlt(hDC,
           rc.left, rc.top,
           rc.right-rc.left, rc.bottom-rc.top,
           hdcMem,
           0, 0,
           SRCCOPY);

    //
    // Done with off-screen bitmap and DC.
    //

    SelectObject(hdcMem, hbmOld);
    DeleteObject(hbmMem);
    DeleteDC(hdcMem);
	DeleteDC(hDC);
}

