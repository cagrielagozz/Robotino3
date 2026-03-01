/**
 * @file Point.cpp
 * @brief Implementation file for the Point class.
 * 
 * This file contains the implementation of the methods of the Point class,
 * which provides basic functionality for 2D points.
 */

#include "Point.h"
#include <cmath>
using namespace std;

/**
 * @brief Constructor for the Point class.
 * 
 * @param x The x-coordinate of the point.
 * @param y The y-coordinate of the point.
 */
Point::Point(double x, double y) : x(x), y(y) {}

/**
 * @brief Returns the x-coordinate of the point.
 * 
 * @return The x-coordinate of the point.
 */
double Point::getX() const {
    return x;
}

/**
 * @brief Returns the y-coordinate of the point.
 * 
 * @return The y-coordinate of the point.
 */
double Point::getY() const {
    return y;
}

/**
 * @brief Sets the x-coordinate of the point.
 * 
 * @param x The new x-coordinate.
 */
void Point::setX(double x) {
    this->x = x;
}

/**
 * @brief Sets the y-coordinate of the point.
 * 
 * @param y The new y-coordinate.
 */
void Point::setY(double y) {
    this->y = y;
}

/**
 * @brief Sets both the x and y coordinates of the point.
 * 
 * @param x The new x-coordinate.
 * @param y The new y-coordinate.
 */
void Point::setPoint(double x, double y) {
    this->x = x;
    this->y = y;
}

/**
 * @brief Retrieves the coordinates of the point.
 * 
 * @param x The x-coordinate of the point (output parameter).
 * @param y The y-coordinate of the point (output parameter).
 */
void Point::getPoint(double& x, double& y) const {
    x = this->x;
    y = this->y;
}

/**
 * @brief Calculates the distance between this point and another point.
 * 
 * @param pos The other point to calculate the distance to.
 * @return The distance between the two points.
 */
double Point::findDistanceTo(const Point& pos) const {
    double dx = pos.x - this->x;
    double dy = pos.y - this->y;
    return std::sqrt(dx * dx + dy * dy);
}

/**
 * @brief Calculates the angle between this point and another point.
 * 
 * @param pos The other point to calculate the angle to.
 * @return The angle between the two points (in radians).
 */
double Point::findAngleTo(const Point& pos) const {
    return std::atan2(pos.y - this->y, pos.x - this->x);
}

/**
 * @brief Checks if two points are equal.
 * 
 * @param other The other point to compare with.
 * @return True if the x and y coordinates are equal, otherwise false.
 */
bool Point::operator==(const Point& other) const {
    return x == other.x && y == other.y;
}
