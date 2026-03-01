#pragma once
#include "Pose.h"

/**
 * @class RobotInterface
 * @brief Abstract base class for robot interfaces.
 *
 * The RobotInterface class provides a common interface for controlling robots.
 * It includes methods for moving, rotating, stopping, and printing the robot's status.
 */
class RobotInterface {
protected:
    Pose* position; ///< Pointer to the robot's position.
    bool connectionStatus; ///< Connection status of the robot.
public:
    /**
     * @brief Constructs a RobotInterface instance.
     */
    RobotInterface(Pose* pos = nullptr, bool con = false) : position(pos), connectionStatus(con) {}
    /**
     * @brief Destructor for cleaning up resources.
     */
    virtual ~RobotInterface() { delete position; }
    /**
     * @brief Rotates the robot to the left.
     */
    virtual void turnLeft() = 0;
    /**
     * @brief Rotates the robot to the right.
     */
    virtual void turnRight() = 0;
    /**
     * @brief Moves the robot forward.
     */
    virtual void moveForward() = 0;
    /**
     * @brief Moves the robot backward.
     */
    virtual void moveBackward() = 0;
    /**
     * @brief Moves the robot to the left.
     */
    virtual void moveLeft() = 0;
    /**
     * @brief Moves the robot to the right.
     */
    virtual void moveRight() = 0;
    /**
     * @brief Stops the robot.
     */
    virtual void stop() = 0;
    /**
     * @brief Gets the robot's current pose.
     * @return The current pose of the robot.
     */
    virtual Pose getPose() = 0;
    /**
     * @brief Prints the robot's information.
     */
    virtual void print() = 0;
    /**
     * @brief Connects to the robot.
     * @return True if the connection is successful, false otherwise.
     */
    virtual bool connectRobot() = 0;
    /**
     * @brief Disconnects from the robot.
     * @return True if the disconnection is successful, false otherwise.
     */
    virtual bool disconnectRobot() = 0;
};