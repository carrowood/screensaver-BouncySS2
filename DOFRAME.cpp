#include <windows.h>
#include <stdlib.h>
#include <scrnsave.h>

#include "C:\temp\VSS\Home\screensavers\BeforeDark\BouncySS\resource.h"

HBITMAP hbmBall, hbmMask;
BITMAP bm;

int ballX =0;
int ballY = 0;

int deltaValue = 4;
int deltaX = 4;
int deltaY = 4;

void EraseBall(HWND hwnd, HDC hdc) {
	RECT rc;
	rc.left = ballX;
	rc.top = ballY;
	rc.right = ballX + bm.bmWidth;
	rc.bottom = ballY + bm.bmHeight;
	//   GetClientRect(hwnd, &rc);
	FillRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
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

void UpdateBall(HWND hwnd) {
	RECT rc;
	GetClientRect(hwnd, &rc);

	ballX += deltaX;
	ballY += deltaY;

	if (ballX < 0) {
		ballX = 0;
		deltaX = deltaValue;
	} else if (ballX + bm.bmWidth > rc.right) {
		ballX = rc.right - bm.bmWidth;
		deltaX = -deltaValue;
	}

	if (ballY < 0) {
		ballY = 0;
		deltaY = deltaValue;
	} else if (ballY + bm.bmHeight > rc.bottom) {
		ballY = rc.bottom - bm.bmHeight;
		deltaY = -deltaValue;
	}
}

// A simple routine to draw something on the screen
void PrintError(HWND hWnd, char szErrText[])
{
	HDC hDC = GetDC(hWnd); // Get the DC for the window

	SetBkColor(hDC, RGB(0,0,0));
    SetTextColor(hDC, RGB(255,0,0));

	RECT rc;
	GetClientRect(hWnd, &rc);
	PostMessage(hWnd,WM_ERASEBKGND,0,0);
	COLORREF g_rgbBackground = RGB(255, 255, 255);
	COLORREF g_rgbCustom[16] = {0};
	HFONT hf;
	long lfHeight;
	char szTitle[] = "These are the dimensions of your client area:";		
	lfHeight = -MulDiv(10, GetDeviceCaps(hDC, LOGPIXELSY), 72);
	hf = CreateFont(lfHeight, 0, 0, 0, 0, TRUE, 0, 0, 0, 0, 0, 0, 0, "Times New Roman");
	DrawText(hDC, szErrText, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

}

// Draw my screensaver to the screen here
void DrawFrame(HWND hWnd)
{
	HDC hDC = GetDC(hWnd); // Get the DC for the window

	//fChildPreview is defined in scrnsave.h and tells us if we are in preview mode
	//hMainInstance is also declared there
	if (fChildPreview){
		deltaValue = deltaValue/4;
		hbmBall = LoadBitmap(hMainInstance, "SMALLBALLBMP");
		hbmMask = LoadBitmap(hMainInstance, "SMALLMASKBMP");
	}else{
		hbmBall = LoadBitmap(hMainInstance, "BALLBMP");
		hbmMask = LoadBitmap(hMainInstance, "MASKBMP");

	}


	if (!hbmBall || !hbmMask) {
	//if (hbmBall==0 || hbmMask==0) {
		PrintError(hWnd, "Error in DrawFrame: Load of resources failed.");
		return;
	}

	GetObject(hbmBall, sizeof(bm), &bm);

	
    // If we didn't get a DC for the window then bail
    if (!hDC)
        return;
     
	if (hbmBall && hbmMask) {

		EraseBall(hWnd, hDC);
		UpdateBall(hWnd);
		DrawBall(hDC);

		ReleaseDC(hWnd, hDC);
	}
	
    ReleaseDC(hWnd, hDC);
}     
