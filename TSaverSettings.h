#include <windows.h>

class TSaverSettings{ 

public:

// Constructors and Destructors
	TSaverSettings();
	//Track(Float_t mass, Float_t energy =0.);
	~TSaverSettings();
	bool  bRandomizeBallSize;  
	bool  bRandomizeBallColor;  
	bool  bShowConfig;     // do we want to show ss info on screen as it runs?
	int	  iSpeed;
	int   iFixedBallSize;
	COLORREF  FixedBallColor;
	void ReadConfigRegistry(char szRegPath[]);
	void WriteConfigRegistry(char szRegPath[]);


};