
# Country Facts

## Project Overview

Country Facts is an interactive desktop application developed using C++ and openFrameworks for the Code Lab II Data Driven Application assessment.

The application uses the REST Countries API to retrieve and display information about countries around the world through a simple and user-friendly graphical interface.

## Developer

- Name: Nelson Duarte
- Course: BSc Computing
- University: Bath Spa University
- Module: Code Lab II

## Application Features

- Search for countries by name
- Display country flags
- Display capital cities
- Display population
- Display geographical regions
- Display languages
- Display currencies
- Search and Clear buttons
- Error handling
- Live Mode and Demo Mode

## Technologies Used

- C++
- openFrameworks
- Visual Studio 2026
- REST Countries API
- JSON
- libcurl

## API Source

https://restcountries.com/

## How to Run the Application

1. Install openFrameworks and Visual Studio with C++ development support.
2. Download the GitHub repository as a ZIP file and extract it. Copy the `Data Driven App` folder into the openFrameworks `apps/myApps` directory and rename it to `CountryFacts`. Keep the existing folder structure, including `src` and `bin/data/flags`.
3. Open CountryFacts.sln in Visual Studio.
4. Select the Debug and x64 configuration.
5. Build and run the application.

## Demo Mode

If no API key is configured, the application automatically starts in Demo Mode.

Demo Mode supports five countries using locally stored sample data:

- Canada
- Portugal
- United Kingdom (UK)
- Japan
- South Korea

Each country includes its flag, capital city, population, geographical region, languages and currency.

Demo Mode allows the application to be demonstrated without an internet connection or a personal API key. Population figures are static sample values rather than live API data.


## Live Mode

Live Mode retrieves country information using the REST Countries API.

To enable Live Mode:

1. Obtain a valid API key from https://restcountries.com/.
2. Open the CountryFacts `bin` folder in File Explorer.
3. Type `powershell` into the File Explorer address bar and press Enter.
4. Enter the following command:

```powershell
$env:REST_COUNTRIES_API_KEY = [System.Net.NetworkCredential]::new("", (Read-Host "Enter API key" -AsSecureString)).Password
```

5. Enter your API key when prompted.
6. Launch the application from the same PowerShell window:

```powershell
.\CountryFacts_debug.exe
```

The application inherits the API key from the PowerShell session and automatically starts in Live Mode.

The personal Live Mode API key is not stored in the source code. If no key is configured, the application automatically starts in Demo Mode.

## Security

Private API keys must not be included in the source code or GitHub repository.

The application retrieves the API key from a Windows environment variable named REST_COUNTRIES_API_KEY.

## Limitations

- Live Mode requires an internet connection and a valid API key.
- Demo Mode is limited to five countries using locally stored sample data.
- Demo Mode information is not updated automatically.
- API availability and usage limits depend on the API provider.
- Extra spaces before or after a country name may prevent a successful Demo Mode search.
- The Clear button currently displays an outdated Canada-only status message in Demo Mode.
- Windows-specific font paths may affect portability.
- Synchronous API requests may temporarily affect application responsiveness.

## Acknowledgements

Country information is provided by REST Countries.

The application was developed using C++ and the openFrameworks creative coding framework.
