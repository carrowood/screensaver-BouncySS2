
class TSaverSettings{ 

public:

// Constructors and Destructors
	TSaverSettings();
	//Track(Float_t mass, Float_t energy =0.);
	~TSaverSettings();
	bool  bShowPosition;  
	bool  bShowConfig;     // do we want to show ss info on screen as it runs?
	int	  iSpeed;
	void ReadConfigRegistry(char szRegPath[]);
	void WriteConfigRegistry(char szRegPath[]);


};