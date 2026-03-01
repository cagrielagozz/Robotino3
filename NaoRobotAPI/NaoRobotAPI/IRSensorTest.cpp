#include "IRSensor.h"
#include "FestoRobotAPI.h"
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Tests the IRSensor class functionality.
 *
 * This function tests the new IRSensor interface, retrieves sensor data,
 * and demonstrates movements to validate real-time updates.
 */
void IRSensorTest()
{
    // Create an instance of FestoRobotAPI
    FestoRobotAPI* robotino = new FestoRobotAPI();

    // Connect to the robot
    robotino->connect();

    // Create an IRSensor instance using the FestoRobotAPI
    IRSensor ir(robotino);

    // Perform initial movements with the robot
    robotino->move(FORWARD);
    Sleep(2000);
    robotino->move(RIGHT);
    Sleep(2000);
    robotino->rotate(RIGHT);
    Sleep(2000);
    robotino->stop();

    // Update and display the IR sensor values
    ir.update();

    std::cout << "----------------------IR-SENSOR-TEST---------------------------" << std::endl;
    std::cout << "TEST1: Initial Movement" << std::endl;

    std::cout << "----------------------IR-SENSOR-VALUES-------------------------" << std::endl;
    for (int i = 0; i < 9; i++) {
        std::cout << "IR Sensor " << i + 1 << ": " << ir.getSensorValue(i) << " meters" << std::endl;
    }
    std::cout << "---------------------------------------------------------------" << std::endl;

    // Perform additional movements
    std::cout << "TEST2: Second Movement" << std::endl;
    robotino->move(BACKWARD);
    Sleep(2000);
    robotino->move(LEFT);
    Sleep(2000);
    robotino->rotate(LEFT);
    Sleep(2000);
    robotino->stop();

    // Update and display the IR sensor values again
    ir.update();

    std::cout << "----------------------IR-SENSOR-VALUES-------------------------" << std::endl;
    for (int i = 0; i < 9; i++) {
        std::cout << "IR Sensor " << i + 1 << ": " << ir.getSensorValue(i) << " meters" << std::endl;
    }
    std::cout << "---------------------------------------------------------------" << std::endl;

    // Disconnect the robot
    robotino->disconnect();

    // Clean up resources
    delete robotino;
}

/**
 * @brief Entry point of the application.
 *
 * This main function runs the IRSensorTest to demonstrate
 * the functionality of the IRSensor class.
 * @return int Returns 0 upon successful execution.
 */
int main() {
    IRSensorTest();
    return 0;
}
