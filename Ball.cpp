#include "Ball.h"

Ball::Ball() {
	positionX = 0;
	positionY = 0;
	size = 30;
	color = RGB(255,0,0);
	deltaValue = 4;
	deltaX = deltaValue ;
	deltaY = deltaValue ;
	colorRDelta = 10;
	colorGDelta = -2;
	colorBDelta = 5;
}

void Ball::Draw(HDC &hDC){
	HBRUSH hbrBallBrush;
	HRGN hrgnBallRegion = CreateEllipticRgn(positionX, positionY, positionX + size, positionY + size);
	hbrBallBrush = CreateSolidBrush(color);
	FillRgn(hDC,hrgnBallRegion, hbrBallBrush);

	DeleteObject(hbrBallBrush);
	DeleteObject(hrgnBallRegion);
}

void Ball::RandomizeSize(){
	size = ((rand() % 21)+(rand() % 21) + 20);  //20-60
}

void Ball::RandomizeColor(){
	int iRed = ((rand() % 24)+1 ) * 10;
	int iBlue = ((rand() % 24)+1 ) * 10;
	int iGreen = ((rand() % 24)+1 ) * 10;
	color = RGB(iRed, iGreen, iBlue);
}

void Ball::RandomizeStartingPosition(RECT rcScreen){
	bool startFromXAxis = true;

	//randomize whether we start on x or y axis
	int i_rand = rand() % 100; //creates a random number tween 0 and 100
	if(i_rand>50)  startFromXAxis = false;

	if(startFromXAxis){
		positionX=rand() % (rcScreen.right-size);
		positionY = (i_rand % 2 == 0) ? 0 : rcScreen.bottom;
	}else{
		positionY=rand() % (rcScreen.bottom-size);
		positionX = (i_rand % 2 == 0) ? 0 : rcScreen.right;
	}

}