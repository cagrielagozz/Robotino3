#include "Mapper.h"
#include <iostream>

/**
* @brief Constructs a Mapper instance.
* @param map Reference to the MAP object for storing the map data.
* @param controller Pointer to the RobotController object for robot control.
* @param lidar Pointer to the SensorInterface object for Lidar data access.
*/
Mapper::Mapper(MAP& m, RobotController* c, SensorInterface* l)
    : map(m), controller(c), lidar(l) {
    // Constructor
}

/**
* @brief Destructor for cleaning up resources.
*/
Mapper::~Mapper() {  // Destructor
    delete controller;
    delete lidar;
}

/**
* @brief Updates the map based on the Lidar sensor data.
*/
void Mapper::updateMap() {
    // Use the existing lidar pointer instead of creating a new LidarSensor instance
    lidar->update();

    // Assuming the LidarSensor object has these methods
    int rangeNumber = static_cast<LidarSensor*>(lidar)->getRangeNumber();

    // Get the robot's current pose
    Pose robotPose = controller->getPose();
    double robotX = robotPose.getX();
    double robotY = robotPose.getY();
    double robotTheta = robotPose.getTh();

    // Iterate through each Lidar range point
    for (int i = 0; i < rangeNumber; ++i) {
        double range = lidar->getSensorValue(i);
        double angle = static_cast<LidarSensor*>(lidar)->getAngle(i);

        // Convert Lidar data to map coordinates
        double globalX = robotX + range * cos(robotTheta + angle);
        double globalY = robotY + range * sin(robotTheta + angle);

        // Convert global coordinates to map grid indices
        int mapX = static_cast<int>(globalX / map.addGridSize());
        int mapY = static_cast<int>(globalY / map.addGridSize());

        // Update the map
        if (mapX >= 0 && mapX < map.getNumberX() && mapY >= 0 && mapY < map.getNumberY()) {
            map.setGrid(mapX, mapY, 1);
        }
    }
}

/**
* @brief Prints the map information.
*/
void Mapper::showMap() {
    map.printInfo(); // Function call to print the map information
}

/**
* @brief Records the map data to a file.
* @return True if the recording is successful, false otherwise.
*/
bool Mapper::recordMap() { // Record the map data to a file
    Record record("map_data.txt");
    if (!record.openFile()) { // Open the file
        std::cerr << "Failed to open file for recording map." << std::endl;
        return false;
    }

    for (int i = 0; i < map.getNumberY(); ++i) {
        for (int j = 0; j < map.getNumberX(); ++j) {
            record.writeLine(std::to_string(map.getGrid(j, i)));  // Writes into the txt file
        }
    }

    if (!record.closeFile()) { // Close the file
        std::cerr << "Failed to close file after recording map." << std::endl;
        return false;
    }

    return true;
}