#include "IRSensor.h"
#include <stdexcept>

/**
 * @brief Constructs an IRSensor instance.
 * @param robotAPI Pointer to FestoRobotAPI for accessing sensor data.
 */
IRSensor::IRSensor(FestoRobotAPI* robotAPI)
    : FestoRobotSensorInterface(robotAPI)
{
    for (int i = 0; i < 9; i++)
    {
        ranges[i] = 0.0;
    }
}

/**
 * @brief Updates the sensor readings from the robot.
 */
void IRSensor::update() {
    for (int i = 0; i < 9; i++)
    {
        ranges[i] = robotAPI->getIRRange(i);
    }
}

/**
 * @brief Returns the distance value for a given index.
 */
double IRSensor::getRange(int i) const
{
    if (i < 0 || i >= 9)
    {
        throw std::out_of_range("Index out of range");
    }
    return ranges[i];
}

/**
 * @brief Operator overload for array-style access.
 */
double IRSensor::operator[](int i) const
{
    return getRange(i);
}

/**
 * @brief Retrieves the type of the sensor.
 */
std::string IRSensor::getSensorType() const {
    return "IR";
}

/**
 * @brief Retrieves the sensor value at a specific index.
 */
double IRSensor::getSensorValue(int index) const {
    return getRange(index);
}
