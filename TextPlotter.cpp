#include "TextPlotter.h"
#include <iostream>
#include <iomanip>
#include <vector>

std::string TextPlotter::plotCandlestick(const std::vector<CandlestickData>& data) {
   const int maxY = 41;
    const int minY = -40;
    const int gridWidth = data.size();  // Set the x-axis based on data size

    // Prepare to draw the plot
    std::cout << "Starting..." << std::endl;
    // Output each row from top to bottom
    for (int row = maxY; row >= minY; --row) {
        // draw the y-axis line
        std::cout << std::setw(4) << static_cast<int>(row) << "|";

        for (int i = 0; i < gridWidth; ++i) {
            int high = int((data[i].high));
            int low = int((data[i].low));
            int open = int((data[i].open));
            int close = int((data[i].close));

            // Determine which character to draw
        if (row <= high && row >= low) {
            if (close > open) {
                // if Close is higher than open
                if (row <= close && row >= open) {
                    std::cout << "    +++++    ";
                } else {
                    //draw candletstick marker
                    std::cout << "      |      ";  
                }
            } else {
                // if Open is higher than close
                if (row <= open && row >= close) {
                    std::cout << "    -----    ";
                } else {
                    //draw candletstick marker
                    std::cout << "      |      "; 
                }
            }
        }else {
            // align the candlesitkcs
                std::cout << "             "; 
            }
    }
    std::cout << std::endl;
    }
    // Drawing the x-axis line
    for (int i = 0; i < gridWidth + 6; ++i) { 
        std::cout << "--------------";
    }
    //make space for x-axis
    std::cout << std::endl << "     ";  
    // Printing the years under the x-axis
    for (const auto& candle : data) {
        std::cout << "    " << candle.date.substr(0, 4) << "    ";
    }
    std::cout << std::endl;

    return ""; 
}

std::string TextPlotter::plotBar(const std::vector<std::pair<std::string, double>>& data){

    // define height length
    const int maxY = 41;
    const int minY = 0;
    const int gridWidth = data.size();

    std::cout << "Starting..." << std::endl;
    
    // Output each row from top to bottom
    for (int row = maxY; row >= minY; --row) {
        std::cout << std::setw(4) <<(row) << "|"; // Scale the row label

        for (const auto& point : data) {
            int maxTemp = int (point.second);
            if (row<= maxTemp) {
                std::cout << "    |=======|   "; // Plot the data point
            }else{
                std::cout << "                ";  // Spaces for alignment
            }
        }
        std::cout << std::endl;
    }
    // Drawing the x-axis
    for (int i = 0; i < gridWidth + 6; ++i) { 
        std::cout << "-------------";
    }
    std::cout << std::endl << "     ";  
    // Printing the years under the x-axis
    for (const auto& point : data) {
        std::cout << "      " << point.first.substr(0, 4) << "      "; // Extract and print the year part of the date
    }
    std::cout << std::endl;

    return ""; 

}