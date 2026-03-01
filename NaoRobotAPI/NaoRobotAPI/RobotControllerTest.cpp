#include "RobotController.h"
#include "FestoRobotAPI.h"
#include "IRSensor.h"
#include "LidarSensor.h"
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Function to test the RobotController class.
 *
 * This function performs the following steps:
 * - Connects the robot using FestoRobotAPI.
 * - Adds IR and Lidar sensors to the RobotController.
 * - Executes movement sequences and updates the sensors.
 * - Reads and prints sensor values for both types of sensors.
 */
void RobotControllerTest()
{
    // Initialize the robot API and RobotController
    FestoRobotAPI* robot = new FestoRobotAPI();
    RobotController rc(robot);

    // Create and add sensors to the controller
    IRSensor* irSensor = new IRSensor(robot);
    LidarSensor* lidarSensor = new LidarSensor(robot);
    rc.addSensor(irSensor);
    rc.addSensor(lidarSensor);

    // Connect the robot
    rc.connectRobot();

    // Perform the first movement sequence
    rc.moveForward();
    Sleep(2000);
    rc.moveRight();
    Sleep(2000);
    rc.turnRight();
    Sleep(2000);
    rc.stop();

    // Update sensors and print initial readings
    rc.updateSensors();
    std::cout << "--------------------- FIRST SENSOR READINGS ---------------------\n";
    for (SensorInterface* sensor : rc.getSensors()) {
        std::cout << "Sensor Type: " << sensor->getSensorType() << "\n";

        // Determine the valid range based on sensor type
        int maxIndex = sensor->getSensorType() == "IR" ? 8 : 666; // IR: 0-8, Lidar: 0-666
        for (int i = 0; i <= maxIndex; i++) {
            std::cout << "Value[" << i << "]: " << sensor->getSensorValue(i) << "\n";
        }
    }

    // Perform the second movement sequence
    rc.moveBackward();
    Sleep(2000);
    rc.moveLeft();
    Sleep(2000);
    rc.turnLeft();
    Sleep(2000);
    rc.stop();

    // Update sensors and print updated readings
    rc.updateSensors();
    std::cout << "--------------------- UPDATED SENSOR READINGS ---------------------\n";
    for (SensorInterface* sensor : rc.getSensors()) {
        std::cout << "Sensor Type: " << sensor->getSensorType() << "\n";

        // Determine the valid range based on sensor type
        int maxIndex = sensor->getSensorType() == "IR" ? 8 : 666; // IR: 0-8, Lidar: 0-666
        for (int i = 0; i <= maxIndex; i++) {
            std::cout << "Value[" << i << "]: " << sensor->getSensorValue(i) << "\n";
        }
    }

    // Disconnect the robot and clean up resources
    rc.disconnectRobot();
    delete irSensor;
    delete lidarSensor;
    delete robot;
}

/**
 * @brief Main function to execute the RobotController test.
 *
 * This function simply calls the RobotControllerTest function.
 * @return int Program exit status.
 */
int main()
{
    RobotControllerTest();
    return 0;
}
