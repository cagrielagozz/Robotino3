#include "MAP.h"
#include <iostream>

/**
 * @brief Constructs a MAP instance.
 * @param nX Number of columns.
 * @param nY Number of rows.
 * @param gS Size of each grid cell.
 */
MAP::MAP(int nX, int nY, double gS)
    : numberX(nX), numberY(nY), gridSize(gS) {
    grid = new int*[numberX];  // Dynamic array
    for (int i = 0; i < numberX; i++) {
        grid[i] = new int[numberY];
    }
    for (int i = 0; i < numberX; i++) {   // Set all grid values to 0
        for (int j = 0; j < numberY; j++) {
            grid[i][j] = 0;
        }
    }
}

/**
 * @brief Destructor for cleaning up resources.
 */
MAP::~MAP() {
    for (int i = 0; i < numberX; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}

/**
 * @brief Inserts a point into the grid.
 * @param p Point to be inserted.
 */
void MAP::insertPoint(Point p) {
    grid[int(p.getX())][int(p.getY())] = 1;
}

/**
 * @brief Gets the value of a grid cell.
 * @param indexX Column index.
 * @param indexY Row index.
 * @return The value of the grid cell.
 */
int MAP::getGrid(int indexX, int indexY) {
    return grid[indexX][indexY];
}

/**
 * @brief Sets the value of a grid cell.
 * @param indexX Column index.
 * @param indexY Row index.
 * @param value Value to be set.
 */
void MAP::setGrid(int indexX, int indexY, int value) {
    grid[indexX][indexY] = value;
}

/**
 * @brief Clears the map by setting all grid values to 0.
 */
void MAP::clearMap() {
    for (int i = 0; i < numberX; i++) {   // Set all grid values to 0
        for (int j = 0; j < numberY; j++) {
            grid[i][j] = 0;
        }
    }
}

/**
 * @brief Prints the map information.
 */
void MAP::printInfo() {
    std::cout << "Length of (x): " << numberX << std::endl;
    std::cout << "Length of (y): " << numberY << std::endl;
    std::cout << "Grid Size: " << gridSize << std::endl;
    showMap();
}

/**
 * @brief Overloads the << operator to display the map information.
 * @param os Output stream.
 * @param map Reference to the MAP object.
 * @return The output stream.
 */
std::ostream& operator<<(std::ostream& os, const MAP& map) {
    os << "Length of (x): " << map.numberX << std::endl;
    os << "Length of (y): " << map.numberY << std::endl;
    os << "Grid Size: " << map.gridSize << std::endl;
    os << "----------------- GRID -----------------" << std::endl;
    for (int i = 0; i < map.numberY; i++) {
        for (int j = 0; j < map.numberX; j++) {
            os << "[" << map.grid[i][j] << "]";
        }
        os << std::endl;
    }
    return os;
}

/**
 * @brief Displays the map.
 */
void MAP::showMap() {
    std::cout << "----------------- GRID -----------------" << std::endl;
    
    // Print column indices
    std::cout << "   ";
    for (int j = 0; j < numberX; j++) {
        std::cout << j % 10 << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < numberY; i++) {
        // Print row index
        std::cout << i % 10 << " ";
        
        for (int j = 0; j < numberX; j++) {
            if (grid[i][j] == 0) {
                std::cout << ".";
            } else {
                std::cout << "x";
            }
            std::cout << " ";
        }
        std::cout << std::endl;
    }
}