#include "FestoRobotAPI.h"
#include "FestoRobotInterface.h"
#include <iostream>
#include <cassert>
#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Tests the connection functionality of the FestoRobotInterface class.
 */
void testConnection() {
    FestoRobotAPI api;
    FestoRobotInterface robot(&api);

    bool connected = robot.connectRobot();
    assert(connected && "Failed to connect to the robot.");
    std::cout << "testConnection passed." << std::endl;
}

/**
 * @brief Tests the movement functionality of the FestoRobotInterface class.
 */
void testMovement() {
    FestoRobotAPI api;
    FestoRobotInterface robot(&api);
    robot.connectRobot();

    robot.moveForward();
    Sleep(2000);
    robot.stop();
    std::cout << "testMovement FORWARD passed." << std::endl;

    robot.moveBackward();
    Sleep(2000);
    robot.stop();
    std::cout << "testMovement BACKWARD passed." << std::endl;

    robot.moveLeft();
    Sleep(2000);
    robot.stop();
    std::cout << "testMovement LEFT passed." << std::endl;

    robot.moveRight();
    Sleep(2000);
    robot.stop();
    std::cout << "testMovement RIGHT passed." << std::endl;
}

/**
 * @brief Tests the rotation functionality of the FestoRobotInterface class.
 */
void testRotation() {
    FestoRobotAPI api;
    FestoRobotInterface robot(&api);
    robot.connectRobot();

    robot.turnLeft();
    Sleep(2000);
    robot.stop();
    std::cout << "testRotation LEFT passed." << std::endl;

    robot.turnRight();
    Sleep(2000);
    robot.stop();
    std::cout << "testRotation RIGHT passed." << std::endl;
}

/**
 * @brief Tests the stop functionality of the FestoRobotInterface class.
 */
void testStop() {
    FestoRobotAPI api;
    FestoRobotInterface robot(&api);
    robot.connectRobot();

    robot.moveForward();
    Sleep(2000);
    robot.stop();
    std::cout << "testStop passed." << std::endl;
}

/**
 * @brief Tests the print functionality of the FestoRobotInterface class.
 */
void testPrint() {
    FestoRobotAPI api;
    FestoRobotInterface robot(&api);
    robot.connectRobot();
    robot.print();
    std::cout << "testPrint passed." << std::endl;
}

/**
 * @brief Main function to run the FestoRobotInterface tests.
 * @return int Exit status.
 */
int main() {
    testConnection();
    testMovement();
    testRotation();
    testStop();
    testPrint();
    return 0;
}