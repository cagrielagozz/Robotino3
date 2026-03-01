#pragma once
#include "Point.h"
#include <fstream>

/**
* @class MAP
 * @brief Represents a 2D grid map for storing environment data.
 *
 * The MAP class is responsible for storing the environment data in a 2D grid
 * format. It provides methods for inserting points into the grid, getting and
 * setting grid values, clearing the map, and displaying the map information.
 */
class MAP {
private:
	int** grid; ///< 2D grid for storing environment data.
	int numberX; ///< Number of columns.
	int numberY; ///< Number of rows.
	double gridSize; ///< Size of each grid cell.
public:
    /**
	* @brief Constructs a MAP instance.
	* @param nX Number of columns.
	* @param nY Number of rows.
	* @param gS Size of each grid cell.
    */
    MAP(int nX = 18, int nY = 15, double gS = 5);
	/**
	* @brief Destructor for cleaning up resources.
    */
    ~MAP();
    /**
	* @brief Inserts a point into the grid.
	* @param p Point to be inserted.
    */
    void insertPoint(Point p);
    /**
	* @brief Gets the value of a grid cell.
	* @param indexX Column index.
	* @param indexY Row index.
	* @return The value of the grid cell.
    */
    int getGrid(int indexX, int indexY);
    /**
	*@brief Sets the value of a grid cell.
	* @param indexX Column index.
	* @param indexY Row index.
	* @param value Value to be set.
    */
    void setGrid(int indexX, int indexY, int value);
	/**
	* @brief Clears the map by setting all grid values to 0.
	*/
    void clearMap();
	/**
	* @brief Prints the map information.
	*/
    void printInfo();
	/**
	*@brief Overloads the << operator to display the map information.
	* @param os Output stream.
	* @param map Reference to the MAP object.
	* @return The output stream.
	*/
    friend std::ostream& operator<<(std::ostream& os, const MAP& map);
	/**
	* @brief Displays the map.
	*/
    void showMap();
	/**
	*@brief Gets the number of columns.
	* @return The number of columns.
	*/
	int getNumberX() { return numberX; }
	/**
	*@brief Gets the number rows.
	* @return The number of rows.
	*/
    int getNumberY() { return numberY; }
	/**
	*@brief Gets the grid size.
	* @return The grid size.
	*/
    double addGridSize() { return gridSize; }
	/**
	* @brief Sets the grid size.
	* @param size Size of each grid cell.
	*/
    void setGridSize(const double& size) { gridSize = size; }
};