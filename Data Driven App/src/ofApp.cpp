#include "ofApp.h"
#include <cstdlib>
#include <curl/curl.h>
// Receive data returned by the API
static size_t WriteCallback(char * contents, size_t size,
	size_t nmemb, void * userp) {
	size_t totalSize = size * nmemb;
	static_cast<std::string *>(userp)->append(contents, totalSize);
	return totalSize;
}

//--------------------------------------------------------------
void ofApp::setup(){

		ofSetWindowTitle("Country Facts");
	// Load fonts for the user interface
		titleFont.load("C:/Windows/Fonts/verdana.ttf", 28);
		subtitleFont.load("C:/Windows/Fonts/verdana.ttf", 14);
		bodyFont.load("C:/Windows/Fonts/verdana.ttf", 16);

		// Initialise country information
		searchInput = "";
		countryName = "";
		capital = "";
		population = "";
		language = "";
		currency = "";
		region = "";

		// Retrieve the API key from Windows
		const char * storedKey = std::getenv("REST_COUNTRIES_API_KEY");

		// Select Live Mode or Demo Mode
		if (storedKey != nullptr && storedKey[0] != '\0') {
			apiKey = storedKey;
			demoMode = false;
			statusMessage = "Live Mode";
		} else {
			apiKey = "rc_live_demo";
			demoMode = true;
			statusMessage = "Demo Mode - Canada, Portugal, UK, Japan or South Korea.";
		}
	}


//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------

void ofApp::draw() {

	// Background colour
	ofBackground(25, 35, 50);

	// Application title
	ofSetColor(255, 255, 255);
	titleFont.drawString("Country Facts", 50, 55);
	subtitleFont.drawString("Explore countries around the world", 50, 85);

	// Search box
	ofSetColor(45, 60, 80);
	ofDrawRectRounded(50, 120, 400, 40, 8);

	// Search input text and placeholder
	if (searchInput.empty()) {
		ofSetColor(150, 170, 190);
		bodyFont.drawString("Enter a country name...", 60, 147);
	} else {
		ofSetColor(255, 255, 255);
		bodyFont.drawString(searchInput, 60, 147);
	}

	// Search button with hover effect
	bool searchHover = ofGetMouseX() >= 470 && ofGetMouseX() <= 570 && ofGetMouseY() >= 120 && ofGetMouseY() <= 160;

	if (searchHover) {
		ofSetColor(80, 140, 255);
	} else {
		ofSetColor(40, 100, 220);
	}

	ofDrawRectRounded(470, 120, 100, 40, 8);

	ofSetColor(255, 255, 255);
	subtitleFont.drawString("Search", 488, 147);
	// Clear button with hover effect
	bool clearHover = ofGetMouseX() >= 590 && ofGetMouseX() <= 690 && ofGetMouseY() >= 120 && ofGetMouseY() <= 160;

	if (clearHover) {
		ofSetColor(100, 120, 145);
	} else {
		ofSetColor(70, 85, 105);
	}

	ofDrawRectRounded(590, 120, 100, 40, 8);

	ofSetColor(255, 255, 255);
	subtitleFont.drawString("Clear", 612, 147);

	// Display the current API mode
	ofSetColor(180, 200, 220);
	subtitleFont.drawString(statusMessage, 50, 200);

	// Display retrieved country information
	if (!countryName.empty()) {

		// Country heading
		ofSetColor(255, 255, 255);
		titleFont.drawString(countryName, 50, 265);
		// Display the country flag
		if (flagLoaded) {
			ofSetColor(255, 255, 255);
			// Maintain the original flag proportions
			float scale = std::min(120.0f / countryFlag.getWidth(),
				60.0f / countryFlag.getHeight());

			float flagWidth = countryFlag.getWidth() * scale;
			float flagHeight = countryFlag.getHeight() * scale;

			countryFlag.draw(570 - flagWidth, 220, flagWidth, flagHeight);
		}

		// Capital city card
		ofSetColor(45, 60, 80);
		ofDrawRectRounded(50, 290, 250, 90, 10);

		ofSetColor(180, 200, 220);
		subtitleFont.drawString("Capital City", 65, 320);

		ofSetColor(255, 255, 255);
		bodyFont.drawString(capital, 65, 355);

		// Population card
		ofSetColor(45, 60, 80);
		ofDrawRectRounded(320, 290, 250, 90, 10);

		ofSetColor(180, 200, 220);
		subtitleFont.drawString("Population", 335, 320);

		ofSetColor(255, 255, 255);
		bodyFont.drawString(population, 335, 355);

		// Region card
		ofSetColor(45, 60, 80);
		ofDrawRectRounded(50, 400, 250, 90, 10);

		ofSetColor(180, 200, 220);
		subtitleFont.drawString("Region", 65, 430);

		ofSetColor(255, 255, 255);
		bodyFont.drawString(region, 65, 465);

		// Language card - dynamic height

		// Wrap longer language lists
		std::string wrappedLanguage = "";
		std::string currentLine = "";
		int lineCount = 1;

		for (const auto & word : ofSplitString(language, " ")) {
			std::string nextLine = currentLine.empty()
				? word
				: currentLine + " " + word;

			if (bodyFont.stringWidth(nextLine) > 340 && !currentLine.empty()) {
				wrappedLanguage += currentLine + "\n";
				currentLine = word;
				lineCount++;
			} else {
				currentLine = nextLine;
			}
		}

		wrappedLanguage += currentLine;

		// Calculate the required card height
		float languageCardHeight = std::max(
			90.0f, 70.0f + (lineCount - 1) * bodyFont.getLineHeight());

		// Draw the language card
		ofSetColor(45, 60, 80);
		ofDrawRectRounded(320, 400, 370, languageCardHeight, 10);

		// Draw the card heading
		ofSetColor(180, 200, 220);
		subtitleFont.drawString("Languages", 335, 430);

		// Display the wrapped languages
		ofSetColor(255, 255, 255);
		bodyFont.drawString(wrappedLanguage, 335, 455);

		// Currency card
		ofSetColor(45, 60, 80);
		ofDrawRectRounded(50, 510, 640, 90, 10);

		ofSetColor(180, 200, 220);
		subtitleFont.drawString("Currency", 65, 540);

		ofSetColor(255, 255, 255);
		bodyFont.drawString(currency, 65, 575);

	}
	// Application footer
	ofSetColor(70, 85, 105);
	ofDrawLine(50, 630, 690, 630);

	ofSetColor(150, 170, 190);
	subtitleFont.drawString("Data provided by REST Countries API", 50, 660);
	subtitleFont.drawString("Developed using C++ and openFrameworks", 50, 685);

    }


//--------------------------------------------------------------

void ofApp::keyPressed(int key) {

	// Delete the last character
	if (key == OF_KEY_BACKSPACE) {
		if (!searchInput.empty()) {
			searchInput.pop_back();
		}
	}

	// Search when the Enter key is pressed
	else if (key == OF_KEY_RETURN) {
		searchCountry();
	}

	// Allow letters and spaces
	else if ((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z') || key == ' ') {

		if (searchInput.length() < 40) {
			searchInput += static_cast<char>(key);
		}
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

	// Check if the Search button was clicked
	if (x >= 470 && x <= 570 && y >= 120 && y <= 160) {
		searchCountry();
	}

	// Check if the Clear button was clicked
	else if (x >= 590 && x <= 690 && y >= 120 && y <= 160) {

		// Clear search input
		searchInput = "";

		// Clear country information
		countryName = "";
		capital = "";
		population = "";
		language = "";
		currency = "";
		region = "";

		// Clear country flag
		countryFlag.clear();
		flagUrl = "";
		flagLoaded = false;

		// Reset status message
		if (demoMode) {
			statusMessage = "Demo Mode - Canada sample data";
		} else {
			statusMessage = "Live Mode";
		}
	}
}



//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
//--------------------------------------------------------------
void ofApp::searchCountry() {
	// Clear previous country information
	countryName = "";
	capital = "";
	population = "";
	language = "";
	currency = "";
	region = "";
	// Clear previous country flag
	countryFlag.clear();
	flagUrl = "";
	flagLoaded = false;
	// Check whether a country name has been entered
	if (searchInput.empty()) {
		statusMessage = "Please enter a country name.";
		return;
	}
	// Demo Mode - local country sample data
	if (demoMode) {
		std::string query = ofToLower(searchInput);

		if (query == "canada") {
			countryName = "Canada";
			capital = "Ottawa";
			population = "41,859,936";
			region = "Americas";
			language = "English, French";
			currency = "Canadian dollar";
			flagUrl = "flags/canada.png";
		} else if (query == "portugal") {
			countryName = "Portugal";
			capital = "Lisbon";
			population = "10,600,000";
			region = "Europe";
			language = "Portuguese";
			currency = "Euro";
			flagUrl = "flags/portugal.png";
		} else if (query == "united kingdom" || query == "uk") {
			countryName = "United Kingdom";
			capital = "London";
			population = "69,000,000";
			region = "Europe";
			language = "English";
			currency = "Pound sterling";
			flagUrl = "flags/uk.png";
		} else if (query == "japan") {
			countryName = "Japan";
			capital = "Tokyo";
			population = "124,000,000";
			region = "Asia";
			language = "Japanese";
			currency = "Japanese yen";
			flagUrl = "flags/japan.png";
		} else if (query == "south korea") {
			countryName = "South Korea";
			capital = "Seoul";
			population = "51,700,000";
			region = "Asia";
			language = "Korean";
			currency = "South Korean won";
			flagUrl = "flags/south_korea.png";
		} else {
			statusMessage = "Demo Mode: Canada, Portugal, UK, Japan or South Korea.";
			return;
		}

		flagLoaded = countryFlag.load(flagUrl);
		statusMessage = "Demo Mode - Country sample data displayed.";
		return;
	}
	statusMessage = "Searching for " + searchInput + "...";

	// Initialise the HTTP connection
	CURL * curl = curl_easy_init();

	if (!curl) {
		statusMessage = "Failed to initialise connection.";
		return;
	}

	// Prepare the API request
	std::string response;
	char * encoded = curl_easy_escape(curl, searchInput.c_str(), 0);

	if (!encoded) {
		curl_easy_cleanup(curl);
		statusMessage = "Invalid search input.";
		return;
	}

	std::string url = "https://api.restcountries.com/countries/v5?q=";

	url += encoded;
	curl_free(encoded);

	// Add the API authorisation header
	std::string authHeader = "Authorization: Bearer " + apiKey;

	struct curl_slist * headers = nullptr;
	headers = curl_slist_append(headers, authHeader.c_str());

	// Configure the HTTP request
	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

	// Send the request
	CURLcode result = curl_easy_perform(curl);

	long httpCode = 0;
	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

	// Release resources
	curl_slist_free_all(headers);
	curl_easy_cleanup(curl);

	// Check the response
	if (result == CURLE_OK && httpCode == 200) {
		statusMessage = "API connection successful!";

		// Extract country information from JSON
		try {
			ofJson json = ofJson::parse(response);

			if (json["data"]["objects"].empty()) {
				statusMessage = "Country not found.";
				return;
			}

			// Find an exact country name match
			auto country = json["data"]["objects"][0];

			for (const auto & item : json["data"]["objects"]) {
				std::string name = item["names"]["common"].get<std::string>();

				if (ofToLower(name) == ofToLower(searchInput)) {
					country = item;
					break;
				}
			}

			countryName = country["names"]["common"].get<std::string>();
			population = std::to_string(country["population"].get<long long>());
			// Format population with commas
			for (int i = static_cast<int>(population.length()) - 3; i > 0; i -= 3) {
				population.insert(i, ",");
			}
			region = country["region"].get<std::string>();
			// Extract capital city
			capital = "N/A";
			if (!country["capitals"].empty()) {
				capital = country["capitals"][0]["name"].get<std::string>();
			}

			// Extract all languages
			language = "N/A";

			if (!country["languages"].empty()) {
				language = "";

				for (const auto & lang : country["languages"]) {
					if (!language.empty()) {
						language += ", ";
					}

					language += lang["name"].get<std::string>();
				}
			}

			// Extract currency
			currency = "N/A";
			if (!country["currencies"].empty()) {
				currency = country["currencies"][0]["name"].get<std::string>();
			}
			// Retrieve and load the country flag
			if (country.contains("flag") && country["flag"].contains("url_png") && country["flag"]["url_png"].is_string()) {

				flagUrl = country["flag"]["url_png"].get<std::string>();
				flagLoaded = countryFlag.load(flagUrl);
			}
			

			statusMessage = "Country information retrieved successfully!";
		} catch (const std::exception &) {
			statusMessage = "Unable to process country information.";
		}
	} else {
		statusMessage = "API request failed.";
	}
}
