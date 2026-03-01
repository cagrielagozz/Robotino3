#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#include <string>

/**
 * @class SensorInterface
 * @brief Abstract base class for defining common sensor functionalities.
 *
 * The SensorInterface class provides a standardized interface for interacting
 * with various types of sensors. It includes methods for retrieving sensor
 * types, values, and updating sensor data.
 */
class SensorInterface {

protected:
    /**
     * @brief The type of the sensor (e.g., "IR", "lidar").
     */
    std::string sensorType;

public:
    /**
     * @brief Virtual destructor to allow proper cleanup in derived classes.
     */
    virtual ~SensorInterface() {}

    /**
     * @brief Retrieves the type of the sensor.
     *
     * This method returns a string representing the type of the sensor.
     * Examples include "IR" for infrared sensors and "lidar" for LIDAR sensors.
     *
     * @return The type of the sensor as a string.
     */
    virtual std::string getSensorType() const = 0;

    /**
     * @brief Retrieves the value of the sensor at a specific index.
     *
     * This method provides the sensor data at a given index. The interpretation
     * of the index and the returned value depends on the specific sensor type.
     *
     * @param index The index of the sensor data to retrieve.
     * @return The sensor value at the specified index.
     * @throws std::out_of_range if the index is invalid (optional to implement in derived classes).
     */
    virtual double getSensorValue(int index) const = 0;

    /**
     * @brief Updates the sensor's data.
     *
     * This method is called to refresh the sensor readings. Derived classes
     * should implement this method to update their internal state.
     */
    virtual void update() = 0;
};

#endif // SENSOR_INTERFACE_H
