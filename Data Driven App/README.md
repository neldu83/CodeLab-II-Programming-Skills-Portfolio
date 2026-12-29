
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
2. Place the CountryFacts project inside the openFrameworks apps/myApps directory.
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

Live Mode allows users to retrieve country information using the REST Countries API.

To enable Live Mode:

1. Obtain a valid REST Countries API key.
2. Open Windows PowerShell.
3. Enter the following command:

```powershell
$env:REST_COUNTRIES_API_KEY = [System.Net.NetworkCredential]::new("", (Read-Host "Enter API key" -AsSecureString)).Password
```

4. Enter the API key when prompted.
5. Navigate to the CountryFacts/bin directory.
6. Launch the application using:

```powershell
.\CountryFacts_debug.exe
```

The application will inherit the API key from the PowerShell session.

A separate assessment API key has been created for lecturer testing and can be provided privately through an approved secure channel.

## Security

Private API keys must not be included in the source code or GitHub repository.

The application retrieves the API key from a Windows environment variable named REST_COUNTRIES_API_KEY.

## Limitations

- Live Mode requires an internet connection and a valid API key.
- Demo Mode is limited to five countries using locally stored sample data.
- Demo Mode information is not updated automatically.
- API availability and usage limits depend on the API provider.

## Acknowledgements

Country information is provided by REST Countries.

The application was developed using C++ and the openFrameworks creative coding framework.
