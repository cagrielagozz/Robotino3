#pragma once
#ifndef POINT_H
#define POINT_H
#include "Pose.h"

/**
 * @file Point.h
 * @brief Header file defining the Point class that represents 2D points.
 * 
 * This file defines the Point class, which stores the x and y coordinates
 * of a point and provides basic mathematical operations.
 */

/**
 * @class Point
 * @brief A class representing a 2D point.
 * 
 * The Point class is used to store the x and y coordinates of a point
 * and perform operations on these coordinates.
 */
class Point {
private:
    double x; ///< The x-coordinate of the point.
    double y; ///< The y-coordinate of the point.

public:
    /**
     * @brief Constructor for the Point class.
     * 
     * @param x The initial x-coordinate of the point (default is 0.0).
     * @param y The initial y-coordinate of the point (default is 0.0).
     */
    Point(double x = 0.0, double y = 0.0);

    /**
     * @brief Returns the x-coordinate of the point.
     * 
     * @return The x-coordinate of the point.
     */
    double getX() const;

    /**
     * @brief Returns the y-coordinate of the point.
     * 
     * @return The y-coordinate of the point.
     */
    double getY() const;

    /**
     * @brief Sets the x-coordinate of the point.
     * 
     * @param x The new x-coordinate.
     */
    void setX(double x);

    /**
     * @brief Sets the y-coordinate of the point.
     * 
     * @param y The new y-coordinate.
     */
    void setY(double y);

    /**
     * @brief Sets both the x and y coordinates of the point.
     * 
     * @param x The new x-coordinate.
     * @param y The new y-coordinate.
     */
    void setPoint(double x, double y);

    /**
     * @brief Retrieves the coordinates of the point.
     * 
     * @param x The x-coordinate of the point (output parameter).
     * @param y The y-coordinate of the point (output parameter).
     */
    void getPoint(double& x, double& y) const;

    /**
     * @brief Calculates the distance from this point to another point.
     * 
     * @param pos The other point to calculate the distance to.
     * @return The distance between the two points.
     */
    double findDistanceTo(const Point& pos) const;

    /**
     * @brief Calculates the angle between this point and another point.
     * 
     * @param pos The other point to calculate the angle to.
     * @return The angle between the two points (in radians).
     */
    double findAngleTo(const Point& pos) const;

    /**
     * @brief Checks if two points are equal.
     * 
     * @param other The other point to compare with.
     * @return True if the x and y coordinates are equal, otherwise false.
     */
    bool operator==(const Point& other) const;
};

#endif
