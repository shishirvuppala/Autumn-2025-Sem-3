#include "digipin.h"

using namespace std;

array<array<char, 4>, 4> GRID = {{{'F', 'C', '9', '8'},
                                  {'J', '3', '2', '7'},
                                  {'K', '4', '5', '6'},
                                  {'L', 'M', 'P', 'T'}}};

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
    double dLat = (latMax - latMin) / 4.0;
    double dLon = (lonMax - lonMin) / 4.0;

    const double eps = 1e-12;

    if (lon > lonMax - eps && lon < lonMax + eps)
    {
        // On the right boundary → shift left
        lon = lonMax - eps;
    }
    else
    {
        double t = (lon - lonMin) / dLon;
        double nearest = (t >= 0.0) ? (long)(t + 0.5) : (long)(t - 0.5);
        double diff = t - nearest;
        if (t > 0.0 && t < 4.0 && (diff < eps && diff > -eps))
        {
            // On an internal vertical gridline → shift right
            lon += eps;
        }
    }
    if (lat > latMax - eps && lat < latMax + eps)
    {
        // On the top boundary → shift down
        lat = latMax - eps;
    }
    else
    {
        double t = (lat - latMin) / dLat;
        double nearest = (t >= 0.0) ? (long)(t + 0.5) : (long)(t - 0.5);
        double diff = t - nearest;
        if (t > 0.0 && t < 4.0 && (diff < eps && diff > -eps))
        {
            // On an internal horizontal gridline → shift up
            lat += eps;
        }
    }
}

string Digipin::encode(double lat, double lon)
{
    if (!(lon >= LON_MIN && lon <= LON_MAX && lat >= LAT_MIN && lat <= LAT_MAX))
    {
        // coordinates outside digipin box
        return "-1";
    }

    string code;

    double curLonMin = LON_MIN, curLonMax = LON_MAX;
    double curLatMin = LAT_MIN, curLatMax = LAT_MAX;

    for (int level = 1; level <= 10; ++level)
    {
        double adjLat = lat, adjLon = lon;
        applyGridlineRules(adjLat, adjLon, curLatMin, curLatMax, curLonMin, curLonMax);

        double dLon = (curLonMax - curLonMin) / 4.0;
        double dLat = (curLatMax - curLatMin) / 4.0;

        int col = int((adjLon - curLonMin) / dLon);
        if (col < 0)
        {
            col = 0;
        }
        if (col > 3)
        {
            col = 3;
        }

        int rowS = int((adjLat - curLatMin) / dLat);
        if (rowS < 0)
        {
            rowS = 0;
        }
        if (rowS > 3)
        {
            rowS = 3;
        }
        int rowTop = 3 - rowS;

        char sym = GRID[rowTop][col];
        code.push_back(sym);

        curLonMin = curLonMin + col * dLon;
        curLonMax = curLonMin + dLon;
        curLatMin = curLatMin + rowS * dLat;
        curLatMax = curLatMin + dLat;
    }

    return code;
}

pair<double, double> Digipin::decode(string &code)
{
    if (code.size() != 10)
        return {-1, -1};

    double curLonMin = LON_MIN, curLonMax = LON_MAX;
    double curLatMin = LAT_MIN, curLatMax = LAT_MAX;

    for (char s : code)
    {
        auto [rowTop, col] = symbolToRC(s);

        double dLon = (curLonMax - curLonMin) / 4.0;
        double dLat = (curLatMax - curLatMin) / 4.0;

        int rowS = 3 - rowTop;

        curLonMin = curLonMin + col * dLon;
        curLonMax = curLonMin + dLon;
        curLatMin = curLatMin + rowS * dLat;
        curLatMax = curLatMin + dLat;
    }

    // Return center point instead of full bounding box
    double latCenter = (curLatMin + curLatMax) / 2.0;
    double lonCenter = (curLonMin + curLonMax) / 2.0;

    return {latCenter, lonCenter};
}
