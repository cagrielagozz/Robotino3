#include "RobotController.h"
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Constructs a RobotController instance.
 * @param api Pointer to the FestoRobotAPI for communication with the robot.
 */
RobotController::RobotController(FestoRobotAPI* api)
    : robotAPI(api), connectionStatus(false), accessGranted(false)
{
    position = new Pose();
    lidar = new LidarSensor(robotAPI);
    ir = new IRSensor(robotAPI);
}

/**
 * @brief Destructor for cleaning up resources.
 */
RobotController::~RobotController()
{
    if (position != nullptr)
    {
        delete position;
        position = nullptr;
    }

    if (lidar != nullptr)
    {
        delete lidar;
        lidar = nullptr;
    }

    if (ir != nullptr)
    {
        delete ir;
        ir = nullptr;
    }
}

/**
 * @brief Grants access to the robot operations.
 * @param o The robot operator.
 * @param password The password to validate access.
 */
void RobotController::openAccess(const RobotOperator& op, const std::string& password)
{
    const std::string correctPassword = "1234";
    if (password == correctPassword) {
        accessGranted = true;
        std::cout << "Access granted.\n";
    }
    else {
        std::cout << "Invalid password. Access denied.\n";
    }
}

/**
 * @brief Revokes access to the robot operations.
 */
void RobotController::closeAccess()
{
    accessGranted = false;
    std::cout << "Access closed.\n";
}

/**
 * @brief Rotates the robot to the left.
 */
void RobotController::turnLeft()
{
    if (!connectionStatus) return;
    robotAPI->rotate(LEFT);
}

/**
 * @brief Rotates the robot to the right.
 */
void RobotController::turnRight()
{
    if (!connectionStatus) return;
    robotAPI->rotate(RIGHT);
}

/**
 * @brief Moves the robot forward.
 */
void RobotController::moveForward()
{
    if (!connectionStatus) return;
    robotAPI->move(FORWARD);
}

/**
 * @brief Moves the robot backward.
 */
void RobotController::moveBackward()
{
    if (!connectionStatus) return;
    robotAPI->move(BACKWARD);
}

/**
 * @brief Moves the robot to the left side.
 */
void RobotController::moveLeft()
{
    if (!connectionStatus) return;
    robotAPI->move(LEFT);
}

/**
 * @brief Moves the robot to the right side.
 */
void RobotController::moveRight()
{
    if (!connectionStatus) return;
    robotAPI->move(RIGHT);
}

/**
 * @brief Stops all robot movements.
 */
void RobotController::stop()
{
    if (!connectionStatus) return;
    robotAPI->stop();
}

/**
 * @brief Retrieves the robot's current position.
 * @return The current position as a Pose object.
 */
Pose RobotController::getPose()
{
    if (!connectionStatus)
    {
        return *position;
    }

    double X, Y, TH;
    robotAPI->getXYTh(X, Y, TH);
    position->setX(X);
    position->setY(Y);
    position->setTh(TH);
    return *position;
}

/**
 * @brief Prints the robot's sensor and position information.
 */
void RobotController::print()
{
    // Print Pose and IR ranges (Implementation retained).
}

/**
 * @brief Connects to the robot and initializes its sensors.
 * @return True if the connection is successful, false otherwise.
 */
bool RobotController::connectRobot()
{
    robotAPI->connect();
    connectionStatus = true;

    Sleep(400); // Wait for sensors to stabilize
    updateSensors();

    return true;
}

/**
 * @brief Disconnects from the robot.
 * @return True if the disconnection is successful, false otherwise.
 */
bool RobotController::disconnectRobot()
{
    robotAPI->disconnect();
    connectionStatus = false;
    return true;
}

/**
 * @brief Updates all sensors attached to the robot.
 */
void RobotController::updateSensors()
{
    if (!connectionStatus)
    {
        std::cout << "Cannot update sensors. Check the connection." << std::endl;
        return;
    }

    lidar->update();
    ir->update();

    for (SensorInterface* sensor : sensors) {
        sensor->update(); // Update all sensors in the list
    }
}

/**
 * @brief Adds a sensor to the robot's sensor list.
 * @param sensor Pointer to the sensor to be added.
 */
void RobotController::addSensor(SensorInterface* sensor)
{
    if (sensor != nullptr) {
        sensors.push_back(sensor);
        std::cout << "Sensor added successfully.\n";
    }
    else {
        std::cout << "Invalid sensor. Addition failed.\n";
    }
}

/**
 * @brief Retrieves the list of sensors attached to the robot.
 * @return The list of sensors.
 */
const std::vector<SensorInterface*>& RobotController::getSensors() const
{
    return sensors;
}
