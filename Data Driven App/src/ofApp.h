#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		// Country Facts variables
		std::string searchInput;
		std::string countryName;
		std::string capital;
		std::string population;
		std::string language;
		std::string currency;
		std::string region;

		// API configuration
		std::string apiKey;
		bool demoMode;
		std::string statusMessage;

		// API search function
		void searchCountry();
		// Fonts for the user interface
		ofTrueTypeFont titleFont;
		ofTrueTypeFont subtitleFont;
		ofTrueTypeFont bodyFont;
		// Country flag
		ofImage countryFlag;
		std::string flagUrl;
		bool flagLoaded = false;
};



