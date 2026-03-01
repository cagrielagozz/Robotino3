// RobotController.h
#ifndef ROBOTCONTROLLER_H
#define ROBOTCONTROLLER_H

#include "SensorInterface.h"
#include "FestoRobotAPI.h"
#include "Pose.h"
#include "IRSensor.h"
#include "LidarSensor.h"
#include "RobotOperator.h"
#include <vector>
#include <string>



/**
 * @class RobotController
 * @brief Manages robot operations, including movement, sensor updates, and access control.
 */
class RobotController {
private:

    FestoRobotAPI* robotAPI; /**< Pointer to the robot API for hardware communication. */
    Pose* position; /**< Robot's current position. */
    LidarSensor* lidar; /**< Pointer to the Lidar sensor instance. */
    IRSensor* ir; /**< Pointer to the IR sensor instance. */
    bool connectionStatus; /**< Connection status with the robot. */
    bool accessGranted; /**< Access control status. */
    std::vector<SensorInterface*> sensors; /**< List of sensors attached to the robot. */

public:

    /**
     * @brief Constructs a RobotController instance.
     * @param api Pointer to the FestoRobotAPI for communication with the robot.
     */
    RobotController(FestoRobotAPI* api);

    /**
     * @brief Destructor for cleaning up resources.
     */
    ~RobotController();

    /**
     * @brief Opens access to the robot.
     * @param password The password to grant access.
     */
    void openAccess(const RobotOperator& op, const std::string& password);

    /**
     * @brief Closes access to the robot.
     */
    void closeAccess();

    /**
     * @brief Rotates the robot to the left.
     */
    void turnLeft();

    /**
     * @brief Rotates the robot to the right.
     */
    void turnRight();

    /**
     * @brief Moves the robot forward.
     */
    void moveForward();

    /**
     * @brief Moves the robot backward.
     */
    void moveBackward();

    /**
     * @brief Moves the robot to the left side.
     */
    void moveLeft();

    /**
     * @brief Moves the robot to the right side.
     */
    void moveRight();

    /**
     * @brief Stops all robot movements.
     */
    void stop();

    /**
     * @brief Retrieves the robot's current position.
     * @return The current position as a Pose object.
     */
    Pose getPose();

    /**
     * @brief Prints the robot's sensor and position information.
     */
    void print();

    /**
     * @brief Connects to the robot and initializes its sensors.
     * @return True if the connection is successful, false otherwise.
     */
    bool connectRobot();

    /**
     * @brief Disconnects from the robot.
     * @return True if the disconnection is successful, false otherwise.
     */
    bool disconnectRobot();

    /**
     * @brief Updates all sensors attached to the robot.
     */
    void updateSensors();

    /**
     * @brief Adds a sensor to the robot's sensor list.
     * @param sensor Pointer to the sensor to be added.
     */
    void addSensor(SensorInterface* sensor);

	/**
	 * @brief Retrieves the list of sensors attached to the robot.
	 * @return The list of sensors.
	 */
    const std::vector<SensorInterface*>& getSensors() const;
};

#endif // ROBOTCONTROLLER_H
