#ifndef POSE_H
#define POSE_H

#pragma once

/**
 * @class Pose
 * @brief Represents a position (x, y) and an orientation (theta).
 */
class Pose {
private:
    double x;  ///< x-coordinate
    double y;  ///< y-coordinate
    double th; ///< orientation angle (theta)

public:
    /**
     * @brief Constructor with default and parameterized values.
     * @param x Initial x-coordinate, default is 0.
     * @param y Initial y-coordinate, default is 0.
     * @param th Initial orientation angle (theta), default is 0.
     */
    Pose(double x = 0, double y = 0, double th = 0);

    /**
     * @brief Gets the x-coordinate.
     * @return The x-coordinate value.
     */
    double getX();

    /**
     * @brief Gets the y-coordinate.
     * @return The y-coordinate value.
     */
    double getY();

    /**
     * @brief Gets the orientation angle (theta).
     * @return The theta value.
     */
    double getTh();

    /**
     * @brief Sets the x-coordinate.
     * @param x The new x-coordinate value.
     */
    void setX(double x);

    /**
     * @brief Sets the y-coordinate.
     * @param y The new y-coordinate value.
     */
    void setY(double y);

    /**
     * @brief Sets the orientation angle (theta).
     * @param th The new theta value.
     */
    void setTh(double th);

    /**
     * @brief Compares equality of two Pose objects.
     * @param other The Pose object to compare with.
     * @return True if the two Pose objects are equal, false otherwise.
     */
    bool operator==(const Pose& other);

    /**
     * @brief Adds two Pose objects.
     * @param other The Pose object to add.
     * @return A new Pose object representing the sum.
     */
    Pose operator+(const Pose& other);

    /**
     * @brief Subtracts one Pose object from another.
     * @param other The Pose object to subtract.
     * @return A new Pose object representing the difference.
     */
    Pose operator-(const Pose& other);

    /**
     * @brief Adds another Pose to the current Pose.
     * @param other The Pose object to add.
     * @return A reference to the current Pose object.
     */
    Pose& operator+=(const Pose& other);

    /**
     * @brief Subtracts another Pose from the current Pose.
     * @param other The Pose object to subtract.
     * @return A reference to the current Pose object.
     */
    Pose& operator-=(const Pose& other);

    /**
     * @brief Compares if the current Pose is less than another Pose.
     * @param other The Pose object to compare with.
     * @return True if the current Pose is less than the other Pose, false otherwise.
     */
    bool operator<(const Pose& other);

    /**
     * @brief Retrieves the x, y, and theta values into provided references.
     * @param _x Reference to store the x-coordinate.
     * @param _y Reference to store the y-coordinate.
     * @param _th Reference to store the theta value.
     */
    void getPose(double& _x, double& _y, double& _th);

    /**
     * @brief Sets the x, y, and theta values.
     * @param _x The x-coordinate to set.
     * @param _y The y-coordinate to set.
     * @param _th The theta value to set.
     */
    void setPose(double _x, double _y, double _th);

    /**
     * @brief Calculates the distance from the current Pose to another Pose.
     * @param pos The Pose object to calculate the distance to.
     * @return The distance to the other Pose.
     */
    double findDistanceTo(const Pose pos);

    /**
     * @brief Calculates the angle from the current Pose to another Pose.
     * @param pos The Pose object to calculate the angle to.
     * @return The angle to the other Pose.
     */
    double findAngleTo(const Pose pos);

    /**
     * @brief Destructor for the Pose class.
     */
    ~Pose() {};
};

#endif
