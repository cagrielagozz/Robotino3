#pragma once
#include "FestoRobotAPI.h"
#include "RobotInterface.h"

/**
 * @class FestoRobotInterface
 * @brief Provides an interface to control the Festo robot using the FestoRobotAPI.
 */
class FestoRobotInterface : public RobotInterface {
private:
    FestoRobotAPI* robotAPI; ///< Pointer to the FestoRobotAPI object.
public:
    /**
     * @brief Constructs a FestoRobotInterface instance.
     * @param robo Pointer to the FestoRobotAPI object.
     */
    FestoRobotInterface(FestoRobotAPI* robo = nullptr) : robotAPI(robo) {}
    /**
     * @brief Destructor for cleaning up resources.
     */
    ~FestoRobotInterface() {}
    /**
     * @brief Rotates the robot to the left.
     */
    void turnLeft() override {
        robotAPI->rotate(LEFT);
    }
    /**
     * @brief Rotates the robot to the right.
     */
    void turnRight() override {
        robotAPI->rotate(RIGHT);
    }
    /**
     * @brief Moves the robot forward.
     */
    void moveForward() override {
        robotAPI->move(FORWARD);
    }
    /**
     * @brief Moves the robot backward.
     */
    void moveBackward() override {
        robotAPI->move(BACKWARD);
    }
    /**
     * @brief Moves the robot to the left.
     */
    void moveLeft() override {
        robotAPI->move(LEFT);
    }
    /**
     * @brief Moves the robot to the right.
     */
    void moveRight() override {
        robotAPI->move(RIGHT);
    }
    /**
     * @brief Stops the robot.
     */
    void stop() override {
        robotAPI->stop();
    }
    /**
     * @brief Prints the robot's information, including pose, IR ranges, and Lidar ranges.
     */
    void print() override {
        // Implementation for printing robot's information
    }
    /**
     * @brief Connects to the robot.
     * @return True if the connection is successful, false otherwise.
     */
    bool connectRobot() override {
        robotAPI->connect();
        connectionStatus = true;
        return connectionStatus;
    }
    /**
     * @brief Disconnects from the robot.
     * @return True if the disconnection is successful, false otherwise.
     */
    bool disconnectRobot() override {
        robotAPI->disconnect();
        connectionStatus = false;
        return !connectionStatus;
    }
    /**
     * @brief Gets the robot's current pose.
     * @return The current pose of the robot.
     */
    Pose getPose() override {
        double x, y, th;
        robotAPI->getXYTh(x, y, th);
        return Pose(x, y, th);
    }
};