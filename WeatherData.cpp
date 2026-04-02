#include "WeatherData.h"
#include "CSVReader.h"
#include "WeatherEntry.h"
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <set>
#include <numeric>
#include <map>

WeatherData::WeatherData(const std::string& filename) { 
    //Read csv using CSVreader 
     auto data =  CSVReader ::readCSV (filename); 

    // Parse each subsequent row 
    if (!data.empty()) { 
        auto const& Data_head = data.front(); 
        for (int i = 1; i < data.size(); i++) { 
            auto const& row = data[i]; 
            std::string timestamp = row[0]; //first row is timestamp
            // parse each row
            for (int j = 1; j < row.size(); j++) { 
                if (j < Data_head.size()) { 
                    std::string country = Data_head[j].substr(0, Data_head[j].find('_')); 
                    double temperature = std::stod(row[j]); 
                    entries.emplace_back(timestamp, country, temperature); 
                } 
            } 
        } 
    } 
}

std::vector<std::string> WeatherData::getKnownCountries() const {
    std::set<std::string> Country_code;
    for (auto const& entry : entries) { 
        // Insert country name into the set 
        Country_code.insert(entry.country);  
    }
    return std::vector<std::string>(Country_code.begin(), Country_code.end());
}

std::vector<WeatherEntry> WeatherData::getEntries(const std::string& country, const std::string& startDate, const std::string& endDate) const {
    std::vector<WeatherEntry> candlestick_entries;
    
    for (auto const& entry : entries) {
        //check if entry is in correct date range
        if (entry.country == country && entry.timestamp >= startDate + "T00:00:00Z" && entry.timestamp <= endDate + "T23:00:00Z") {
            candlestick_entries.push_back(entry);
        }
    }
    return candlestick_entries;
}

std::vector<CandlestickData> WeatherData::computeCandlestickData(const std::string& country, int timeMarker) const {
    std::map<std::string, std::vector<double>> candlestick_temp;
    // filter out the years
    std::string startYear = "1980-01-01T00:00:00Z";
    //calculate endYear based on timeMarker
    std::string endYear = std::to_string(1980 + timeMarker - 1) + "-12-31T23:00:00Z";

    // Filter data by country and organize temperatures by year
    for (auto const& entry : entries) {
        if (entry.country == country && entry.timestamp >= startYear && entry.timestamp <= endYear) {
            std::string entryYear = entry.timestamp.substr(0,4);
            // store the temperature data
            candlestick_temp[entryYear].push_back(entry.temperature);
        }
    }
    std::vector<CandlestickData>candlesticks;
    // create a previous yaer array
    std::string previousYear= "";

    for (auto const& [year, temperatures] : candlestick_temp) {
        // initiate candlestick variables
        double open = 0, close = 0, high = 0, low = 0;
        // calculate high, open and close
        if (!temperatures.empty()) { 
            high = *max_element(temperatures.begin(), temperatures.end()); 
            low = *min_element(temperatures.begin(), temperatures.end()); 
            close = std::accumulate(temperatures.begin(),temperatures.end(),0.0)/temperatures.size(); 
        }
        //calculate open
        if(!previousYear.empty() && !candlestick_temp[previousYear].empty()){
            auto const& prevTemperatures =candlestick_temp[previousYear];
            open = std::accumulate(prevTemperatures.begin(), prevTemperatures.end(), 0.0) / prevTemperatures.size();
        }

        // Store candlestick data in current year
        candlesticks.push_back(CandlestickData{year, open, high, low, close});
        //update previous year
        previousYear = year;
    }
    return candlesticks;     
}