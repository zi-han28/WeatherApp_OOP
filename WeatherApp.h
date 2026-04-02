#pragma once
#include <string>
#include <vector>
#include "WeatherData.h"

class WeatherApp {
public:
    WeatherApp();
    void init();

private:
    void printMenu();
    void processUserOption(int userOption);
    int getUserOption();
    void computeCandlestickData();
    void createTextPlot();
    void filterAndPlotData();
    void predictAndPlotData();

    WeatherData weatherData;
    std:: vector<CandlestickData> lastComputedData;
    std::string currentTimestamp;
};