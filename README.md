# Weather Forecast

**Weather Forecast** is a lightweight C++ command-line application that retrieves real-time weather forecast data for any U.S. city.

The program:
- Accepts a city and state as input
- Retrieves geographic coordinates for the location
- Requests forecast data from the National Weather Service
- Saves the forecast data to a file

The application is distributed as source code and must be compiled before use. It runs entirely from the terminal and only requires 'curl'.

---

## How It Works

1. **Compile the Program**

Since this project ships as source code, compile it first:

``` bash
g++ -std=c++17 WeatherForecast.cpp -o WeatherForecast
```

or

``` bash
clang++ -std=c++17 WeatherForecast.cpp -o WeatherForecast
```

2. **Enter a City**

Run the compiled program with:

``` bash
./WeatherForecast "City, State"
```

3. **Find Location**

The program queries OpenStreetMap to obtain latitude and longitude coordinates for the provided city.

4. **Request Forecast**

The coordinates are used to request forecast data from the National Weather Service API.

5. **Save Results**

The retrieved forecast is written to:

``` bash
WeatherForecastData.txt
```

---

## Requirements

- C++17 compatible compiler ('g++' or 'clang++')
- 'curl' available in PATH
- Linux, macOS, or Windows (WSL or Unix-like environment recommended)

---

## Usage

After compiling:

``` bash
./WeatherForecast "Denver, CO"
```

After execution, forecast data will be available in:

``` bash
WeatherForecastData.txt
```

---

## Output

**WeatherForecastData.txt**  
Contains raw JSON forecast data returned by the U.S. National Weather Service.

---

## Notes

- Designed for U.S. locations supported by 'api.weather.gov'
- Forecast data is saved as raw JSON
- Minimal dependencies
- Terminal-focused workflow

---

## Example

``` bash
./WeatherForecast "Chicago, IL"
cat WeatherForecastData.txt
```

This retrieves live forecast data directly from the National Weather Service.

---

## License

Intended for educational and personal use.

Data provided by:
- OpenStreetMap (Nominatim)
- National Weather Service