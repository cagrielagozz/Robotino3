#ifndef LIDAR_SENSOR_H
#define LIDAR_SENSOR_H

#include "FestoRobotSensorInterface.h"

/**
 * @class LidarSensor
 * @brief Handles the Lidar sensor of the robot and provides access to range values and angles.
 *
 * This class inherits from FestoRobotSensorInterface and provides
 * implementation for Lidar sensors.
 */
class LidarSensor : public FestoRobotSensorInterface {
private:

    double* ranges;      ///< Pointer to store Lidar range values.
    int rangeNumber;     ///< Number of range points.

public:

    /**
     * @brief Constructs a LidarSensor instance.
     * @param robotAPI Pointer to FestoRobotAPI for accessing sensor data.
     */
    LidarSensor(FestoRobotAPI* robotAPI);

    /**
     * @brief Destructor for cleaning up resources.
     */
    ~LidarSensor();

    /**
     * @brief Updates the Lidar sensor data.
     * 
     * Retrieves new Lidar data through FestoRobotAPI and updates the internal array.
     */
    void update() override;

    /**
     * @brief Gets the Lidar distance at a specific index.
     * @param index Index of the range data.
     * @return The range value at the specified index.
     * @throws std::out_of_range If the index is out of bounds.
     */
    double getRange(int index) const;

    /**
     * @brief Finds the maximum distance and its corresponding index.
     * @param index Reference to store the index of the maximum distance.
     * @return The maximum distance value.
     */
    double getMax(int& index) const;

    /**
     * @brief Finds the minimum distance and its corresponding index.
     * @param index Reference to store the index of the minimum distance.
     * @return The minimum distance value.
     */
    double getMin(int& index) const;

    /**
     * @brief Accesses range values using array notation.
     * @param i Index of the range data.
     * @return The range value at the specified index.
     */
    double operator[](int i) const;

    /**
     * @brief Gets the angle corresponding to a specific index.
     * @param i Index of the range data.
     * @return The angle in degrees for the specified index (-120 to 120 degrees).
     * @throws std::out_of_range If the index is out of bounds.
     */
    double getAngle(int i) const;

    /**
     * @brief Gets the total number of range points.
     * @return The number of range points.
     */
    int getRangeNumber() const;

    /**
    * @brief Retrieves the type of the sensor.
    * @return "Lidar" as the sensor type.
     */
    std::string getSensorType() const override;

    /**
     * @brief Retrieves the sensor value at a specific index.
     * @param index Index of the sensor value to retrieve.
     * @return The sensor value at the given index.
     */
    double getSensorValue(int index) const override;
};

#endif
