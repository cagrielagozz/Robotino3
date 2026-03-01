#include <iostream>
#include <Windows.h>  // Required for Sleep
#include "SafeNavigation.h"
#include "RobotController.h"
#include "SensorInterface.h"
#include "FestoRobotAPI.h"
/**
 * @brief Main function to test safe navigation with real obstacle avoidance.
 *
 * This function initializes the robot components and allows the user to test
 * the robot's movement with obstacle detection. The robot can move forward,
 * backward, or quit based on the user's input. The safe navigation functionality
 * ensures that the robot avoids obstacles while moving.
 *
 * @return int Returns 0 if the program completes successfully, 1 if there is a failure.
 */
int main() {
    // Initialize robot components
    FestoRobotAPI* robotAPI = new FestoRobotAPI();  ///< Create an instance of the FestoRobotAPI for robot control
    RobotController* robotController = new RobotController(robotAPI);  ///< Create an instance of RobotController to control robot movements
    SensorInterface* i = new IRSensor(robotAPI);  ///< Create an instance of IRSensor to interact with the robot's infrared sensors
    SafeNavigation* safeNavigation = new SafeNavigation(i, robotController);  ///< Create an instance of SafeNavigation to safely control the robot

    // Connect to the robot
    if (!robotController->connectRobot()) {  ///< Try to connect to the robot
        std::cout << "Failed to connect to the robot. Exiting..." << std::endl;  ///< Display an error message if connection fails
        delete safeNavigation;
        delete i;
        delete robotController;
        delete robotAPI;
        return 1;  ///< Exit with an error code if the robot cannot be connected
    }

    Sleep(2000); // Wait 2 seconds for sensors to stabilize

    char userChoice = ' ';  ///< Variable to store the user's choice for the action
    do {
        // Prompt the user to choose an action
        std::cout << "Choose an action: (f) Move forward safely, (b) Move backward safely, (q) Quit: ";
        std::cin >> userChoice;  ///< Get the user's choice

        if (userChoice == 'f') {  ///< If the user chooses to move forward
            std::cout << "Moving forward safely until an obstacle is detected..." << std::endl;
            safeNavigation->moveForwardSafe();  ///< Call SafeNavigation to move the robot forward safely
        }
        else if (userChoice == 'b') {  ///< If the user chooses to move backward
            std::cout << "Moving backward safely until an obstacle is detected..." << std::endl;
            safeNavigation->moveBackwardSafe();  ///< Call SafeNavigation to move the robot backward safely
        }
        else if (userChoice == 'q') {  ///< If the user chooses to quit the program
            std::cout << "Exiting the program..." << std::endl;
        }
        else {  ///< If the user enters an invalid choice
            std::cout << "Invalid choice. Please select 'f', 'b', or 'q'." << std::endl;
        }

    } while (userChoice != 'q');  ///< Repeat the process until the user chooses to quit

    // Disconnect from the robot
    if (!robotController->disconnectRobot()) {  ///< Try to disconnect from the robot
        std::cout << "Failed to disconnect from the robot." << std::endl;  ///< Display an error message if disconnection fails
    }

    // Clean up resources
    delete safeNavigation;  ///< Delete SafeNavigation instance
    delete i;  ///< Delete SensorInterface instance
    delete robotController;  ///< Delete RobotController instance
    delete robotAPI;  ///< Delete FestoRobotAPI instance

    return 0;  ///< Return 0 to indicate successful execution
}

