## 1. Objective
In this lab exam, you are required to implement two functions:

- string encode(double lat, double lon)
- DigipinBBox decode(string &code) 

You have to implement these functions and it's helping functions in the digipin.cpp file.

The goal is to **encode geographic coordinates (latitude, longitude)** into a **10-character DIGIPIN code**, and to **decode a DIGIPIN code** back into its corresponding bounding box.

## 2. DIGIPIN System Overview

digipin.pdf contains the specification document for digipin. Here is the short summary of the specification. Please refer to the pdf if there is something unclear.

DIGIPIN is a standardized **geo-coded addressing system** designed for India. It divides the bounding box covering India into a **hierarchical 4×4 grid**, repeated across 10 levels.

- Each level adds one symbol (out of 16) to the DIGIPIN code.  
- After 10 levels, the code pinpoints a ~3.8m × 3.8m cell.

**Symbols used:**  

2, 3, 4, 5, 6, 7, 8, 9, C, F, J, K, L, M, P, T

- The symbols are assigned to these 16 boxes in counterclockwise spiral manner starting from 2 at box index [1][2](0 based).

The symbols 
**Bounding Box:**  
- Longitude: **63.5°E to 99.5°E**  
- Latitude: **2.5°N to 38.5°N**  

Any coordinate outside this box is invalid.

## 3. Encoding Rules

1. Start with the full bounding box.  
2. Divide it into a **4×4 grid**.  
3. Locate the sub-cell containing the coordinate (lat, lon).  
4. Assign the symbol of that cell (from the fixed grid).  
5. Narrow the bounding box to that sub-cell.  
6. Repeat steps 2–5 for **10 levels** to form the **10-character code**.

### Special Cases (Gridlines)
- If coordinate lies **exactly on an internal vertical line** → assign to the **right (east) cell**.  
- If coordinate lies **exactly on an internal horizontal line** → assign to the **upper (north) cell**.  
- If coordinate lies **at an intersection of grid lines** → assign to the **top-right cell**.  
- **Exception:** At the top boundary (38.5°N) or right boundary (99.5°E), assign to the **lower/left cell** instead.

## 4. Decoding Rules

1. Start with the full bounding box [LAT_MIN, LAT_MAX] × [LON_MIN, LON_MAX].  
2. For each symbol in the DIGIPIN code (10 characters):  
   - Find its **row and column** from the grid.  
   - Narrow the bounding box to that cell.  
3. The final bounding box is the decoded result.

If the code is not exactly 10 characters or contains invalid symbols, return { -1, -1, -1, -1 }.

## 5. Input / Output Format

### Encode Function

string encode(double lat, double lon);

- Input: latitude, longitude
- Output: 10-character DIGIPIN string  
- Invalid input → return string "-1" 

### Decode Function

pair<double,double> decode(std::string &code);

- Input: DIGIPIN code (length = 10)  
- Output: Bounding box Center{latMin+latMax/2, lonMin+lonMax/2}
- Invalid input → return { -1, -1 }
