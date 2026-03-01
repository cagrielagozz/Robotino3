#ifndef FESTO_ROBOT_SENSOR_INTERFACE_H
#define FESTO_ROBOT_SENSOR_INTERFACE_H

#include "SensorInterface.h"
#include "FestoRobotAPI.h"
#include <string>

/**
 * @class FestoRobotSensorInterface
 * @brief Abstract class for Festo Robot sensors, inheriting SensorInterface.
 *
 * This class provides a base for sensor classes (IRSensor, LidarSensor) that interact with FestoRobotAPI.
 */
class FestoRobotSensorInterface : public SensorInterface {
protected:

    FestoRobotAPI* robotAPI; ///< Pointer to the FestoRobotAPI instance for accessing sensor data.

public:

    /**
     * @brief Constructor for FestoRobotSensorInterface.
     * @param robotAPI Pointer to FestoRobotAPI for accessing robot sensor data.
     */
    FestoRobotSensorInterface(FestoRobotAPI* robotAPI)
        : robotAPI(robotAPI) {}

    /**
     * @brief Virtual destructor.
     */
    virtual ~FestoRobotSensorInterface() {}

    /**
     * @brief Retrieves the type of the sensor (to be implemented by derived classes).
     * @return Sensor type as a string (e.g., "IR", "lidar").
     */
    virtual std::string getSensorType() const override = 0;

    /**
     * @brief Retrieves the value of the sensor at a specific index (to be implemented by derived classes).
     * @param index The index of the sensor data.
     * @return The value of the sensor at the specified index.
     */
    virtual double getSensorValue(int index) const override = 0;

    /**
     * @brief Updates the sensor's data (to be implemented by derived classes).
     */
    virtual void update() override = 0;
};

#endif // FESTO_ROBOT_SENSOR_INTERFACE_H
