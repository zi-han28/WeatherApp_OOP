#include "WeatherApp.h"
#include "WeatherData.h"
#include "TextPlotter.h"
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <limits>
#include <numeric>
#include <algorithm>


WeatherApp::WeatherApp() : weatherData("data.csv") {}

void WeatherApp::init()
{
    while (true)
    {
        printMenu();
        int option = getUserOption();
        processUserOption(option);
    }
}

void WeatherApp::printMenu()
{
    std::cout << "1. Compute candlestick data\n";
    std::cout << "2. Create text-based plot\n";
    std::cout << "3. Filter and plot data\n";
    std::cout << "4. Predict and plot data\n";
    std::cout << "5. Exit\n";
}

int WeatherApp::getUserOption()
{
    int option;
    std::cin >> option;
    return option;
}

void WeatherApp::processUserOption(int userOption)
{
    switch (userOption)
    {
    case 1:
        computeCandlestickData();
        break;
    case 2:
        createTextPlot();
        break;
    case 3:
        filterAndPlotData();
        break;
    case 4:
        predictAndPlotData();
        break;
    case 5:
        exit(0);
    default:
        std::cout << "Invalid option\n";
    }
}



void WeatherApp::computeCandlestickData()
{
    // Implementation of task 1
    std::cout << "Enter country code:";
    std::string country;
    std::cin >> country;
    std::cout << "Enter timeMarker:";
    int timeMarker;
    std::cin >> timeMarker;
        // use last computed data
        lastComputedData = weatherData.computeCandlestickData(country, timeMarker);
        if (lastComputedData.empty()) {
            std::cout << "No data available for " << country << " starting from 1980 for " << timeMarker << "years." << std::endl;
        } else {
            for (auto const& data : lastComputedData) {
                std::cout << "Date: " << data.date 
                          << ", Open: " << data.open 
                          << ", High: " << data.high 
                          << ", Low: " << data.low 
                          << ", Close: " << data.close << std::endl;
            }

    } 
}
// Implementation for Task 2
void WeatherApp::createTextPlot()
{
    if (lastComputedData.empty()) {
        std::cout << "No candlestick data available to plot. Please compute data first." << std::endl;
        return;
    }
    // Create an instance of TextPlotter and use it to plot the graph
    TextPlotter plotter;
    std::string plotCandle = plotter.plotCandlestick(lastComputedData);
    std::cout<<plotCandle<<std::endl;
}
// implementation for task 3
void WeatherApp::filterAndPlotData()
{
    std::string country, start, end;

    // Get user input for country and year
    std::cout << "Enter country code: ";
    std::cin >> country;
    std::cout << "Enter start year (YYYY): ";
    std::cin >> start;
    std::cout << "Enter end of year (YYYY): ";
    std::cin >> end;

    // Initialize the start date and end date
    std::string startDate = start + "-01-01";
    std::string endDate = end + "-12-31";

    // insert weatherdata to barEntries
    std::vector<WeatherEntry> barEntries = weatherData.getEntries(country, startDate, endDate);

    // Organize data by year
    std::map<std::string, std::vector<double>> yearlyTemperatures;
    for (auto const& entry : barEntries) {
        std::string year = entry.timestamp.substr(0, 4);
        yearlyTemperatures[year].push_back(entry.temperature);
    }

    // Find maximum temperature for each year
    std::map<std::string, double> yearlyMaxTemps;
    for (auto const& [year, temps] : yearlyTemperatures) {
        auto maxTemperature = max_element(temps.begin(), temps.end());
        //assign the maxTemperature to its respective year
        yearlyMaxTemps[year] = *maxTemperature; 
    }
        // print out data for year and Max Temperature respectively
    for (auto const& [year, maxTemp] : yearlyMaxTemps) {
    std::cout << "Year: " << year << ", Max Temp: " << maxTemp << std::endl;
    }

    // make maxTemp data for plotting
    std::vector<std::pair<std::string, double>> plotData;
    for (auto const& [year, maxTemp] : yearlyMaxTemps) {
        plotData.push_back({year, maxTemp});
    }

    // Plot the data
    TextPlotter plotter;
    std::string plot = plotter.plotBar(plotData);
    std::cout << plot << std::endl;
}

// implement task 4
void WeatherApp::predictAndPlotData()
{
   std::string country = "AT";
    std::string startDate = "1980-01-01";
    std::string endDate = "2019-12-31";

    // Fetch sample data
    std::vector<WeatherEntry> sampleEntries = weatherData.getEntries(country, startDate, endDate);
    // Map to hold the maximum temperature of each year
    std::map<int, double> maxTemperature; 
    for (auto const& entry : sampleEntries) {
        // convert timestamp from string to integer
        int year = std::stoi(entry.timestamp.substr(0, 4));
        double temp = entry.temperature;
        if (temp > maxTemperature[year]) {
            // store maximum temperature for that year
            maxTemperature[year] = temp; 
        }
    }

    // For linear regression
    std::vector<double> temperatures, years;
    for (auto const& [year, temperature] : maxTemperature) {
        years.push_back(year);
        temperatures.push_back(temperature);
    }

    // Calculate gradient and intercept
    double xFactor = 0.0, yFactor = 0.0;
    for (size_t i = 0; i < years.size(); ++i) {
        //allign the years
        double x = years[i] - 2019;  
        xFactor += x * (temperatures[i] - temperatures.back());
        yFactor += x * x;
    }
    double gradient = xFactor / yFactor;
    double intercept = temperatures.back();// use the last temperature as the intercept

    // Predict future data points
    std::vector<std::pair<std::string, double>> task4_data;
    for (int i = 1; i <= 5; ++i) {
        double futureYear = 2019 + i;
        double predictedTemp = gradient * (futureYear - 2019) + intercept/i;
        task4_data.push_back({std::to_string((int)futureYear), predictedTemp});
    }

    // Plot predicted data
    TextPlotter plotter;
    std::string plot = plotter.plotBar(task4_data);
    std::cout << plot << std::endl;
}