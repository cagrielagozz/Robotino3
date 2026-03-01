#include <iostream>
#include "SafeNavigation.h"
#include <string>
/**
 * @brief Constructs the SafeNavigation object with given IRSensor and RobotController.
 *
 * Initializes the SafeNavigation class with pointers to the IRSensor and RobotController.
 * It sets the initial state of the robot to MOVING.
 *
 * @param irSensor Pointer to the IRSensor used for detecting obstacles.
 * @param robotController Pointer to the RobotController that controls the robot's movements.
 */
FestoRobotAPI* api;
SensorInterface* _IR = new IRSensor(api);
SafeNavigation::SafeNavigation(SensorInterface *_IR, RobotController* robotController)
    : IR(_IR), controller(robotController), state(MOVING)
{
}

/**
 * @brief Continuously moves the robot forward while checking for obstacles.
 *
 * The robot will keep moving forward, printing sensor data continuously,
 * until an obstacle is detected within 0.2 meters. If an obstacle is detected,
 * the robot will stop.
 */
void SafeNavigation::moveForwardSafe() {
    while (true) {  ///< Infinite loop to keep moving and checking
        IR->update();  ///< Update the IR sensor readings

        // Print the IR sensor values
        std::cout << "IR Sensor Values:" << std::endl;
        for (int i = 0; i < 9; i++) {
            std::cout << "IR Sensor " << i << ": " << IR->getSensorValue(i) << " meters" << std::endl;
        }

        // Check for obstacles using front sensors (0, 1, 8)
        bool obstacleDetected = false;
        for (int i : {0, 1, 8}) {  ///< Check front sensors (0, 1, 8)
            double range = IR->getSensorValue(i);
            if (range < 0.2) {  ///< If an obstacle is detected within 0.2 meters
                obstacleDetected = true;
                break;
            }
        }

        if (obstacleDetected) {
            std::cout << "Obstacle detected! Stopping the robot..." << std::endl;
            controller->stop();  ///< Stop the robot if an obstacle is detected
            state = STOP;  ///< Change state to STOP
            break;  ///< Exit the loop
        }
        else {
            std::cout << "No obstacles detected! Moving forward..." << std::endl;
            controller->moveForward();  ///< Move the robot forward if no obstacles are detected
            state = MOVING;  ///< Change state to MOVING
        }
    }
}

/**
 * @brief Continuously moves the robot backward while checking for obstacles.
 *
 * The robot will keep moving backward, printing sensor data continuously,
 * until an obstacle is detected within 0.2 meters. If an obstacle is detected,
 * the robot will stop.
 */
void SafeNavigation::moveBackwardSafe() {
    while (true) {  ///< Infinite loop to keep moving and checking
        IR->update();  ///< Update the IR sensor readings

        // Print the IR sensor values
        std::cout << "IR Sensor Values:" << std::endl;
        for (int i = 0; i < 9; i++) {
            std::cout << "IR Sensor " << i << ": " << IR->getSensorValue(i) << " meters" << std::endl;
        }

        // Check for obstacles using rear sensors (4, 5)
        bool obstacleDetected = false;
        for (int i : {4, 5}) {  ///< Check rear sensors (4, 5)
            double range = IR->getSensorValue(i);
            if (range < 0.2) {  ///< If an obstacle is detected within 0.2 meters
                obstacleDetected = true;
                break;
            }
        }

        if (obstacleDetected) {
            std::cout << "Obstacle detected! Stopping the robot..." << std::endl;
            controller->stop();  ///< Stop the robot if an obstacle is detected
            state = STOP;  ///< Change state to STOP
            break;  ///< Exit the loop
        }
        else {
            std::cout << "No obstacles detected! Moving backward..." << std::endl;
            controller->moveBackward();  ///< Move the robot backward if no obstacles are detected
            state = MOVING;  ///< Change state to MOVING
        }
    }
}


