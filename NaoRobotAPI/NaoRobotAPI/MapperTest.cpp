#include "Mapper.h"
#include "FestoRobotAPI.h"
#include <iostream>
#include <cassert>
#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Tests the Mapper class functionality.
 */
void MapperTest() {
    MAP map(10, 10);
    FestoRobotAPI* robotino = new FestoRobotAPI();
    LidarSensor* lidar = new LidarSensor(robotino);
    RobotController* controller = new RobotController(robotino);
    Mapper mapper(map, controller, lidar); // Pass map by reference

    robotino->connect();
    robotino->move(FORWARD);
    Sleep(2000);

    // Perform a mapping operation
    mapper.updateMap();
    bool firstUpdateSuccess = (map.getGrid(0, 0) != 0); // Assuming getGrid() returns 0 for an empty cell
    assert(firstUpdateSuccess);
    if (firstUpdateSuccess) {
        std::cout << "First mapping operation passed." << std::endl;
    }
    else {
        std::cout << "First mapping operation failed." << std::endl;
    }

    robotino->move(RIGHT);
    Sleep(2000);
    robotino->rotate(RIGHT);
    Sleep(2000);

    // Perform another mapping operation
    mapper.updateMap();
    bool secondUpdateSuccess = (map.getGrid(0, 0) != 0); // Assuming getGrid() returns 0 for an empty cell
    assert(secondUpdateSuccess);
    if (secondUpdateSuccess) {
        std::cout << "Second mapping operation passed." << std::endl;
    }
    else {
        std::cout << "Second mapping operation failed." << std::endl;
    }

    robotino->stop();

    mapper.showMap();

    // Clean up
    delete lidar;
    delete controller;
    delete robotino;
}

/**
 * @brief Main function to run the MapperTest.
 * @return int Exit status.
 */
int main() {
    MapperTest();
    return 0;
}
