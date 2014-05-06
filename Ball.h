#include <windows.h>

class Ball{

public:
	Ball();
	//~Led();

	COLORREF color;
	int size;
	int positionX;
	int positionY;
	int deltaX;
	int deltaY;
	int deltaValue;
	int colorRDelta;
	int colorGDelta;
	int colorBDelta;
	void Draw(HDC &hDC);
	void RandomizeStartingPosition(RECT rcScreen);
	void RandomizeColor();
	void RandomizeSize();
};