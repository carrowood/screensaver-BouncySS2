#include <windows.h>
#include <scrnsave.h>
#include <commctrl.h>
#include <stdio.h>
#include "TSaverSettings.h"
#include "Ball.h"

#define szAppName	"Bouncy 0.3"
#define szAuthor	"Written by Chris Arrowood, © 2003-2010"
#define szPreview	"Bouncy Ball"

bool initBalls = false;
int ballCount = 10;
Ball *balls[10];  //hard upper limit, check for nulls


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

void PrintCoordinates(HDC hDC, bool bShowConfigEnabled, Ball *ball){
		char str[50];
		int iPosition = 25;
		if(bShowConfigEnabled) iPosition = 55;
		sprintf_s(str, "%d,%d; Offset X,Y=%d,%-10d", ball->positionX, ball->positionY, ball->deltaX, ball->deltaY); 

		SetBkColor(hDC, RGB(0, 0, 0));
		SetTextColor(hDC, RGB(120, 120, 120));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - iPosition, str, strlen(str));
}

void SetBallSpeed(int iSpeed, Ball *ball){

	ball->deltaValue = (iSpeed+1) * 8;  //making this multiplier too high makes it "skip" and flicker
	ball->deltaX = ball->deltaValue ;
	ball->deltaY = ball->deltaValue ;

	if (fChildPreview){
		ball->deltaValue = ball->deltaValue/5;
		ball->deltaX = ball->deltaValue ;
		ball->deltaY = ball->deltaValue ;
	}
}

void InitBalls(TSaverSettings *ss, RECT rc){
	if(initBalls) return;
	// Seed the random number generator; oly do this once, near the main.
    srand(GetTickCount());

	if(ss->bRandomizeBallCount) {
		ballCount = rand() % 10 + 1;  //1-10
	}else{
		ballCount = ss->iBallCount + 1;  //1-10
	}

	for(int i=0; i<ballCount; i++){
		Ball *ball = new Ball();
		//ball starting color
		if(ss->bRandomizeBallColor) {
			ball->RandomizeColor();
		}else{
			ball->color = ss->FixedBallColor;
		}
		//color morphing
		if(ss->bRandomizeBallColor) {
			ball->colorRDelta = ((rand() % 11) -5) ;  //-5 to 5
			ball->colorGDelta = ((rand() % 11) -5) ;  //-5 to 5
			ball->colorBDelta = ((rand() % 11) -5) ;  //-5 to 5
		}
		if(ss->bRandomizeBallSize) {
			ball->RandomizeSize();
		}else{
			ball->size =  (ss->iFixedBallSize + 1) * 15;  //15-60
		}
		ball->RandomizeStartingPosition(rc);
		balls[i] = ball;
		SetBallSpeed(ss->iSpeed,balls[i]);
	}
	initBalls=true;
}

int CalculateRandomOffSet(int iOrigValue){

	//int i_rand = (rand() % 11-5); //creates a random number tween -5 and 5

	//if ( i_rand > 4 ){  //the higher the number i am comparing the less likely to be random and the more drastic the offset
	//	//if the iOrigValue was negative then the rand value should be; This prevents it from bouncing in the same direction that it came from (unnatural)
	//	if(iOrigValue>1){  //0=never bounce back the way we came
	//		return i_rand * 2;  //i multiply by two to make sure the offset is large; otherwise the ball goes up/down or side/side
	//	}else{
	//		return i_rand * 2 * -1;
	//	}
	//}else{
	//	return iOrigValue;
	//}


	//makes sure that the ss covers the whole screen eventually;
	int i_rand = (rand() % 2); //creates a random number tween 0 and 1
	if(iOrigValue>0){ //if pos return pos; prevents bounceback
		return iOrigValue + (rand() % 20);
	}else{//if neg return neg; prevents bounceback
		return iOrigValue + (rand() % 20) *-1;
	}

}

void UpdateBallColor(Ball *ball) {
	int iRed = GetRValue(ball->color) + ball->colorRDelta;
	int iGreen = GetGValue(ball->color) + ball->colorGDelta;
	int iBlue = GetBValue(ball->color) + ball->colorBDelta;

	if(iRed>255){
		iRed=255;
		ball->colorRDelta = ball->colorRDelta * -1;
	}else if(iRed<0){
		iRed=10; //not 0; bg is black already
		ball->colorRDelta = ball->colorRDelta * -1;
	}

	if(iGreen>255){
		iGreen=255;
		ball->colorGDelta = ball->colorGDelta * -1;
	}else if(iGreen<0){
		iGreen=10; //not 0; bg is black already
		ball->colorGDelta = ball->colorGDelta * -1;
	}

	if(iBlue>255){
		iBlue=255;
		ball->colorBDelta = ball->colorBDelta * -1;
	}else if(iBlue<0){
		iBlue=10; //not 0; bg is black already
		ball->colorBDelta = ball->colorBDelta * -1;
	}

	ball->color = RGB(iRed, iGreen, iBlue);
}


void UpdateBall(RECT rc, Ball *ball) {

	ball->positionX += ball->deltaX;
	ball->positionY += ball->deltaY;

	if (ball->positionX < 0) {
		ball->positionX = 0;
		ball->deltaX = ball->deltaValue;
		ball->deltaY = CalculateRandomOffSet(ball->deltaY);  //adds unpredictability to the balls "bounce"; 
	} else if (ball->positionX + ball->size  > rc.right) {
		ball->positionX = rc.right - ball->size;
		ball->deltaX = -ball->deltaValue;
		ball->deltaY = CalculateRandomOffSet(ball->deltaY);  //adds unpredictability to the balls "bounce"; 
	}

	if (ball->positionY < 0) {
		ball->positionY = 0;
		ball->deltaY = ball->deltaValue;
		ball->deltaX = CalculateRandomOffSet(ball->deltaX);	//see note above re unpredictability
	} else if (ball->positionY + ball->size > rc.bottom) {
		ball->positionY = rc.bottom - ball->size;
		ball->deltaY = -ball->deltaValue;
		ball->deltaX = CalculateRandomOffSet(ball->deltaX);	//see note above re unpredictability
	}
}

// Draw my screensaver to the screen here
void DrawFrame(HDC hDC, TSaverSettings *ss, RECT rc)
{
	InitCommonControls();

    // If we didn't get a DC for the window then bail
    if (!hDC) return;

	if(ss->bShowConfig){
		SetBkColor(hDC, RGB(0, 0, 0));
		SetTextColor(hDC, RGB(120, 120, 120));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 40, szAppName, strlen(szAppName));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 25, szAuthor, strlen(szAuthor));
	}

	if(!initBalls) InitBalls(ss, rc);

	for(int i=0; i<ballCount; i++){
			if (fChildPreview){
				balls[i]->size = 10;
			}
			if(ss->bColorMorphs){
				UpdateBallColor(balls[i]);
			}
			UpdateBall(rc, balls[i]);
			balls[i]->Draw(hDC);
	}

	//if(ss->bShowPosition) PrintCoordinates(hDC,ss->bShowConfig, ball);
	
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
    DeleteObject(hbmOld);
    DeleteDC(hdcMem);
	DeleteDC(hDC);
	DeleteObject(hbrBkGnd);
}

