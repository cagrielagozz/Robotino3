#ifndef SAFENAVIGATION_H
#define SAFENAVIGATION_H
#include <iostream>
#include <string>
#include "RobotController.h"
#include "IRSensor.h"
#include "SensorInterface.h"
/**
 * @enum MOVESTATE
 * @brief Represents the movement state of the robot.
 */
enum MOVESTATE { MOVING, STOP };

/**
 * @class SafeNavigation
 * @brief Provides safe navigation for a robot using sensor data and a controller.
 */
class SafeNavigation {
private:
    FestoRobotAPI* api;
    RobotController* controller;
    SensorInterface*IR=new IRSensor(api);                  ///< Pointer to the IR sensor interface         ///< Pointer to the robot controller
    MOVESTATE state;                       ///< Current movement state of the robot

public:
    /**
     * @brief Constructor for SafeNavigation.
     * @param irSensor Pointer to the sensor interface.
     * @param robotController Pointer to the robot controller.
     */
    SafeNavigation(SensorInterface *IR, RobotController* controller);

    /**
     * @brief Safely moves the robot forward, avoiding obstacles.
     */
    void moveForwardSafe();

    /**
     * @brief Safely moves the robot backward, avoiding obstacles.
     */
    void moveBackwardSafe();
};

#endif // SAFENAVIGATION_H

