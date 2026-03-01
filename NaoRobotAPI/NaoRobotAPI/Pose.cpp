#include "Pose.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14 ///< Define the value of pi if not already defined
#endif

/**
 * @brief Constructor to initialize x, y, and theta values.
 * @param _x The initial x-coordinate.
 * @param _y The initial y-coordinate.
 * @param _th The initial orientation angle (theta).
 */
Pose::Pose(double _x, double _y, double _th)
    : x(_x), y(_y), th(_th) {
}

/**
 * @brief Getter for the x-coordinate.
 * @return The current x-coordinate value.
 */
double Pose::getX() {
    return x;
}

/**
 * @brief Getter for the y-coordinate.
 * @return The current y-coordinate value.
 */
double Pose::getY() {
    return y;
}

/**
 * @brief Getter for the orientation angle (theta).
 * @return The current theta value.
 */
double Pose::getTh() {
    return th;
}

/**
 * @brief Setter for the x-coordinate.
 * @param _x The new x-coordinate value.
 */
void Pose::setX(double _x) {
    x = _x;
}

/**
 * @brief Setter for the y-coordinate.
 * @param _y The new y-coordinate value.
 */
void Pose::setY(double _y) {
    y = _y;
}

/**
 * @brief Setter for the orientation angle (theta).
 * @param _th The new theta value.
 */
void Pose::setTh(double _th) {
    th = _th;
}

/**
 * @brief Overloaded equality operator to compare two Pose objects.
 * @param other The Pose object to compare with.
 * @return True if the two Pose objects are equal, false otherwise.
 */
bool Pose::operator==(const Pose& other) {
    return std::abs(x - other.x) < 1e-9 &&
        std::abs(y - other.y) < 1e-9 &&
        std::abs(th - other.th) < 1e-9;
}

/**
 * @brief Overloaded addition operator to add two Pose objects.
 * @param other The Pose object to add.
 * @return A new Pose object representing the sum.
 */
Pose Pose::operator+(const Pose& other) {
    return Pose(x + other.x, y + other.y, th + other.th);
}

/**
 * @brief Overloaded subtraction operator to subtract one Pose from another.
 * @param other The Pose object to subtract.
 * @return A new Pose object representing the difference.
 */
Pose Pose::operator-(const Pose& other) {
    return Pose(x - other.x, y - other.y, th - other.th);
}

/**
 * @brief Overloaded addition assignment operator to add another Pose to the current Pose.
 * @param other The Pose object to add.
 * @return A reference to the current Pose object.
 */
Pose& Pose::operator+=(const Pose& other) {
    x += other.x;
    y += other.y;
    th += other.th;
    return *this;
}

/**
 * @brief Overloaded subtraction assignment operator to subtract another Pose from the current Pose.
 * @param other The Pose object to subtract.
 * @return A reference to the current Pose object.
 */
Pose& Pose::operator-=(const Pose& other) {
    x -= other.x;
    y -= other.y;
    th -= other.th;
    return *this;
}

/**
 * @brief Overloaded less-than operator to compare two Pose objects.
 * @param other The Pose object to compare with.
 * @return True if the current Pose is less than the other Pose, false otherwise.
 */
bool Pose::operator<(const Pose& other) {
    return x < other.x || (x == other.x && y < other.y);
}

/**
 * @brief Retrieves the current x, y, and theta values through references.
 * @param _x Reference to store the x-coordinate.
 * @param _y Reference to store the y-coordinate.
 * @param _th Reference to store the theta value.
 */
void Pose::getPose(double& _x, double& _y, double& _th) {
    _x = x;
    _y = y;
    _th = th;
}

/**
 * @brief Sets the x, y, and theta values.
 * @param _x The new x-coordinate value.
 * @param _y The new y-coordinate value.
 * @param _th The new theta value.
 */
void Pose::setPose(double _x, double _y, double _th) {
    x = _x;
    y = _y;
    th = _th;
}

/**
 * @brief Calculates the Euclidean distance to another Pose.
 * @param pos The Pose object to calculate the distance to.
 * @return The distance to the other Pose.
 */
double Pose::findDistanceTo(const Pose pos) {
    return std::sqrt(std::pow(pos.x - x, 2) + std::pow(pos.y - y, 2));
}

/**
 * @brief Calculates the angle (in degrees) to another Pose.
 * @param pos The Pose object to calculate the angle to.
 * @return The angle to the other Pose in degrees.
 */
double Pose::findAngleTo(const Pose pos) {
    double angleRad = std::atan2(pos.y - y, pos.x - x); // Calculate angle in radians
    double angleDeg = angleRad * (180.0 / M_PI);       // Convert radians to degrees
    return angleDeg;
}
