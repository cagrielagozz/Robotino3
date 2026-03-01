#include "LidarSensor.h"
#include "FestoRobotAPI.h"
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

/**
 * @brief Entry point for testing the LidarSensor class.
 *
 * This program tests the functionality of the LidarSensor class by:
 * - Performing movements with the robot to simulate real-world data updates.
 * - Displaying the range values, angles, and identifying the maximum and minimum values.
 * - Verifying updates after a second set of movements.
 *
 * @return int Returns 0 upon successful execution.
 */
int main() {

    FestoRobotAPI* robotino = new FestoRobotAPI(); ///< Pointer to the FestoRobotAPI instance.

    // Connect to the robot and perform initial movements
    robotino->connect();
    robotino->move(FORWARD);
    Sleep(2000);
    robotino->move(RIGHT);
    Sleep(2000);
    robotino->rotate(RIGHT);
    Sleep(2000);
    robotino->stop();

    // Create a LidarSensor instance using the FestoRobotAPI
    LidarSensor lidar(robotino);

    lidar.update(); ///< Update Lidar data from the robot.

    int minIndex = 0;

    std::cout << "-------------------------LIDAR-SENSOR-TEST-----------------------------------" << std::endl << std::endl;
    std::cout << "TEST1" << std::endl << std::endl;

    std::cout << "----------------------------LIDAR-VALUES-------------------------------------" << std::endl << std::endl;
    for (int i = 0; i < lidar.getRangeNumber(); i++) {
        std::cout << "Range " << i << ": " << lidar.getSensorValue(i) << " meters" << std::endl; ///< SensorInterface function.
    }

    std::cout << "----------------------------MAX-VALUE----------------------------------------" << std::endl << std::endl;
    int maxIndex = 0;
    std::cout << "Max : " << lidar.getMax(maxIndex) << " meters" << std::endl; ///< getMax function test.
    std::cout << "Index : " << maxIndex << std::endl;

    std::cout << "----------------------------MIN-VALUE----------------------------------------" << std::endl << std::endl;
    std::cout << "Min : " << lidar.getMin(minIndex) << " meters" << std::endl; ///< getMin function test.
    std::cout << "Index : " << minIndex << std::endl;

    std::cout << "----------------------------ANGLE-VALUES-------------------------------------" << std::endl << std::endl;
    for (int i = 0; i < lidar.getRangeNumber(); i++) {
        std::cout << "Range " << i << ": " << lidar.getAngle(i) << " degree" << std::endl; ///< getAngle function test.
    }
    std::cout << "-----------------------------------------------------------------------------" << std::endl << std::endl;

    // Perform another set of movements and update the sensor readings
    std::cout << "TEST2" << std::endl << std::endl;
    std::cout << "----------------------------SECOND-MOVE-FOR-UPDATE---------------------------" << std::endl << std::endl;

    robotino->move(BACKWARD);
    Sleep(2000);
    robotino->move(LEFT);
    Sleep(2000);
    robotino->rotate(LEFT);
    Sleep(2000);
    robotino->stop();

    lidar.update(); ///< Update Lidar data after second movement.

    std::cout << "----------------------------LIDAR-UPDATING-VALUES----------------------------" << std::endl << std::endl;
    for (int i = 0; i < lidar.getRangeNumber(); i++) {
        std::cout << "Range " << i << ": " << lidar.getSensorValue(i) << " meters" << std::endl; ///< SensorInterface function.
    }

    std::cout << "----------------------------MAX-UPDATING-VALUES------------------------------" << std::endl << std::endl;
    int maxIndex2 = 0;
    std::cout << "Max : " << lidar.getMax(maxIndex2) << " meters" << std::endl;
    std::cout << "Index : " << maxIndex2 << std::endl;

    std::cout << "----------------------------MIN-UPDATING-VALUES------------------------------" << std::endl << std::endl;
    int minIndex2 = 0;
    std::cout << "Min : " << lidar.getMin(minIndex2) << " meters" << std::endl;
    std::cout << "Index : " << minIndex2 << std::endl;

    std::cout << "----------------------------ANGLE-UPDATING-VALUES----------------------------" << std::endl << std::endl;
    for (int i = 0; i < lidar.getRangeNumber(); i++) {
        std::cout << "Range " << i << ": " << lidar.getAngle(i) << " degree" << std::endl;
    }
    std::cout << "-----------------------------------------------------------------------------" << std::endl << std::endl;

    // Disconnect the robot and clean up resources
    robotino->disconnect();
    delete robotino;

    return 0;
}
