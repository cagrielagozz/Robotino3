#ifndef IR_SENSOR_H
#define IR_SENSOR_H

#include "FestoRobotSensorInterface.h"

/**
 * @class IRSensor
 * @brief Manages the IR sensors of the robot and provides access to their range values.
 *
 * This class inherits from FestoRobotSensorInterface and provides
 * implementation for IR sensors.
 */
class IRSensor : public FestoRobotSensorInterface {
private:

    double ranges[9]; ///< Array holding the 9 IR sensor values.

public:

    /**
     * @brief Constructs an IRSensor instance.
     * @param robotAPI Pointer to FestoRobotAPI for accessing sensor data.
     */
    IRSensor(FestoRobotAPI* robotAPI);

    /**
     * @brief Updates the sensor readings from the robot.
     */
    void update() override;

    /**
     * @brief Returns the distance from a specific sensor by index.
     * @param i Index of the sensor (0-8).
     * @return The distance value for the given sensor index.
     * @throws std::out_of_range If the index is not in the range [0, 8].
     */
    double getRange(int i) const;

    /**
     * @brief Access sensor data using array notation.
     * @param i Index of the sensor (0-8).
     * @return The distance value for the given sensor index.
     */
    double operator[](int i) const;

    /**
     * @brief Retrieves the type of the sensor.
     * @return "IR" as the sensor type.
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

