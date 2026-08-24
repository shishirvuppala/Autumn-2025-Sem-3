#include "digipin.h"
// Implement your code here

using namespace std;

// SOME HELPER FUNCTIONS DECLATIONS, WHICH MAY HELP YOU IMPLEMENT THE TASK

// Digipin symbols grid
array<array<char, 4>, 4> GRID = {{{'F', 'C', '9', '8'},
                                  {'J', '3', '2', '7'},
                                  {'K', '4', '5', '6'},
                                  {'L', 'M', 'P', 'T'}}};

// function to get the grid index corresponding to a Digipin symbols
pair<int, int> symbolToRC(char s)
{
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            if (GRID[r][c] == s)
                return {r, c};
    return {0, 0};
}

void applyGridlineRules(double &lat, double &lon,
                        double latMin, double latMax,
                        double lonMin, double lonMax)
{
    // To handle coordinates coinciding with DIGIPIN Grid Lines
    // shift by 1e-12 in the correct direction according to the specification;
}

// TASK IS TO IMPLEMENT THE FOLLOWING TWO FUNCTIONS

string Digipin::encode(double lat, double lon)
{
    // Implement to get Digipin from latitude and longitude values
  return "";
}

pair<double, double> Digipin::decode(string &code)
{
    // Implement to get the center of the bounding box
  double latCenter = 0;
  double lonCenter = 0;

  return {latCenter, lonCenter}; // Return center of the cell
}
