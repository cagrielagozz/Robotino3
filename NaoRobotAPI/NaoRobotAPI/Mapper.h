#pragma once
#include "Record.h"
#include "MAP.h"
#include "SensorInterface.h"
#include "RobotController.h"
#include "LidarSensor.h" // Include LidarSensor header

/**
* @class Mapper
 * @brief Handles the mapping of the robot's environment using Lidar sensor data.
 *
 * The Mapper class is responsible for updating and recording the map of the robot's
 * environment based on the Lidar sensor data. It uses the MAP class to store the map
 * data and interacts with the RobotController and LidarSensor classes to access the
 * robot's pose and Lidar sensor data.
 */
class Mapper {
private:
	MAP& map; ///< Reference to the map object.
	RobotController* controller;  ///< Pointer to the RobotController object.
	SensorInterface* lidar;  ///< Pointer to the SensorInterface object.
public:
	/**
  * @brief Constructs a Mapper instance.
  * @param map Reference to the MAP object for storing the map data.
  * @param controller Pointer to the RobotController object for robot control.
  * @param lidar Pointer to the SensorInterface object for Lidar data access.
  */
	Mapper(MAP& m, RobotController* c, SensorInterface* l);
	/**
	* @brief Destructor for cleaning up resources.
	*/
	~Mapper();
	/**
  * @brief Updates the map based on the Lidar sensor data.
  */
	void updateMap();
	/**
  * @brief Records the map data to a file.
  * @return True if the recording is successful, false otherwise.
  */
	bool recordMap();
	/**
  * @brief Displays the map information.
  */
	void showMap();
};