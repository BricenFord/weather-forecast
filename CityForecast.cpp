#include <iostream>
#include <fstream>
#include <cstdlib>
#include <sstream>
#include <string>
#include <algorithm>
#include <stdexcept>

std::string fetchWebsiteContentToString(const std::string& url) {
    std::string command = "curl -s \"" + url + "\"";
    std::string data;
    char buffer[256];

    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        throw std::runtime_error("Failed to run curl.");
    }

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        data += buffer;
    }

    pclose(pipe);
    return data;
}

void fetchWebsiteContentToFile(const std::string& url, const std::string& file) {
    std::string command = "curl -s \"" + url + "\" > " + file;
    system(command.c_str());
}

int* parseCoordinatesFromString(const std::string& content) {
    size_t latPos = content.find("\"lat\":\"");
    if (latPos == std::string::npos)
        throw std::runtime_error("\"lat\" not found.");

    latPos += 7;
    size_t latEnd = content.find("\"", latPos);
    std::string latStr = content.substr(latPos, latEnd - latPos);

    size_t lonPos = content.find("\"lon\":\"");
    if (lonPos == std::string::npos)
        throw std::runtime_error("\"lon\" not found.");

    lonPos += 7;
    size_t lonEnd = content.find("\"", lonPos);
    std::string lonStr = content.substr(lonPos, lonEnd - lonPos);

    double lat = std::stod(latStr);
    double lon = std::stod(lonStr);

    int* coords = new int[2];
    coords[0] = static_cast<int>(lat);
    coords[1] = static_cast<int>(lon);

    return coords;
}

std::string parseForecastURL() {
    std::ifstream file("CityForecastData.txt");
    if (!file.is_open())
        throw std::runtime_error("CityForecastData.txt not found.");

    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    size_t forecastKeyPos = content.find("\"forecast\":");
    if (forecastKeyPos == std::string::npos)
        throw std::runtime_error("\"forecast\" key not found.");

    forecastKeyPos += 11;

    while (content[forecastKeyPos] != '\"')
        ++forecastKeyPos;

    ++forecastKeyPos;

    size_t forecastEndPos = content.find("\"", forecastKeyPos);
    return content.substr(forecastKeyPos, forecastEndPos - forecastKeyPos);
}

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: ./CityForecast \"City, ST\"" << std::endl;
        return 1;
    }

    std::string input = argv[1];
    size_t commaPos = input.find(',');

    if (commaPos == std::string::npos) {
        std::cerr << "Invalid format. Use: \"City, ST\"" << std::endl;
        return 1;
    }

    std::string city = input.substr(0, commaPos);
    std::string state = input.substr(commaPos + 1);

    if (!state.empty() && state[0] == ' ')
        state.erase(0, 1);

    // Encode spaces as %20
    size_t pos = 0;
    while ((pos = city.find(' ', pos)) != std::string::npos) {
        city.replace(pos, 1, "%20");
        pos += 3;
    }

    std::string url;
    int lat;
    int lon;

    url = "https://nominatim.openstreetmap.org/search?";
    url += "city=" + city + "&state=" + state + "&format=json";

    std::string coordinateJSON = fetchWebsiteContentToString(url);

    int* coords = parseCoordinatesFromString(coordinateJSON);
    lat = coords[0];
    lon = coords[1];
    delete[] coords;

    url = "https://api.weather.gov/points/" +
          std::to_string(lat) + "," + std::to_string(lon);

    fetchWebsiteContentToFile(url, "CityForecastData.txt");

    url = parseForecastURL();

    fetchWebsiteContentToFile(url, "CityForecastData.txt");

    return 0;
}