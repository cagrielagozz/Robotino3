/**
 * @file Menu.cpp
 * @brief Implementation of the robot control menu and related functions.
 */

#include "RobotController.h"
#include "FestoRobotAPI.h"
#include "LidarSensor.h"
#include "IRSensor.h"
#include "SafeNavigation.h"
#include "RobotOperator.h"
#include "Menu.h"
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#define Sleep(x) usleep((x)*1000)
#endif

 /**
  * @brief Constructor for the Menu class.
  * @param rc Robot controller functionality.
  * @param ld Lidar sensor.
  * @param irs IR sensor.
  */
Menu::Menu(RobotController* rc, SensorInterface* ld, SensorInterface* irs)
    : controller(rc), lidar(ld), ir(irs), running(true) {
}

/**
 * @brief Runs the menu.
 */
void Menu::run() {
    while (running) {
        showMainMenu();
        handleMainMenu();
    }
    std::cout << "Exiting...\n";
}

/**
 * @brief Displays the main menu.
 */
void Menu::showMainMenu() {
    std::cout << "\n--- Main Menu ---\n";
    std::cout << "1. Connection\n";
    std::cout << "2. Motion\n";
    std::cout << "3. Sensor\n";
    std::cout << "4. Quit\n";
}

/**
 * @brief Handles the user options in the main menu.
 */
void Menu::handleMainMenu() {
    int choice = getUserChoice();
    switch (choice) {
    case 1:
        showConnectionMenu();
        handleConnectionMenu();
        break;
    case 2:
        showMotionMenu();
        handleMotionMenu();
        break;
    case 3:
        displaySensorMenu(*ir, *lidar);
        break;
    case 4:
        running = false;
        break;
    default:
        std::cout << "Wrong choice.\n";
        break;
    }
}

/**
 * @brief Displays the connection menu.
 */
void Menu::showConnectionMenu() {
    std::cout << "\n--- Connection Menu ---\n";
    std::cout << "1. Connect Robot\n";
    std::cout << "2. Disconnect Robot\n";
    std::cout << "3. Back\n";
}

/**
 * @brief Handles the user options in the connection menu.
 */
void Menu::handleConnectionMenu() {
    int choice = getUserChoice();
    switch (choice) {
    case 1: // Connect Robot
    {
        std::string name, surname, password;
        std::cout << "Enter operator's name: ";
        std::cin >> name;
        std::cout << "Enter operator's surname: ";
        std::cin >> surname;
        std::cout << "Enter access password: ";
        std::cin >> password;

        RobotOperator op(name, surname, 1234); // Assuming 1234 is the hidden access code
        controller->openAccess(op, password);
        if (controller->connectRobot()) {
            isConnected = true;
            std::cout << "<Connect>\nRobot is connected...\n";
        }
        else {
            std::cout << "Failed to connect robot.\n";
        }
    }
    break;
    case 2: // Disconnect Robot
        if (!isConnected) {
            std::cout << "Robot is not connected.\n";
        }
        else {
            if (controller->disconnectRobot()) {
                isConnected = false;
                controller->closeAccess();
                std::cout << "<Disconnect>\nRobot is disconnected...\n";
            }
            else {
                std::cout << "Failed to disconnect robot.\n";
            }
        }
        break;

    case 3: // Back
        return;
    default:
        std::cout << "Invalid choice.\n";
        break;
    }
    showConnectionMenu();
    handleConnectionMenu();
}

/**
 * @brief Displays the motion menu.
 */
void Menu::showMotionMenu() {
    std::cout << "\n--- Motion Menu ---\n";
    std::cout << "1. Move robot\n";
    std::cout << "2. Safe Move Robot \n";
    std::cout << "3. Move distance\n";
    std::cout << "4. Close Wall\n";
    std::cout << "5. Back\n";
}

/**
 * @brief Handles the user options in the motion menu.
 */
void Menu::handleMotionMenu() {
    int choice = getUserChoice();
    switch (choice) {
    case 1:
        showMoveRobotMenu();
        handleMoveRobotMenu();
        break;
    case 2:
        showNavigationMenu();
        handleNavigationMenu(ir, controller);
        break;
    case 3:
        handleMoveDistanceMenu();
        break;
    case 4: // Move Towards Wall
        handleCloseWallMenu();
        break;
    case 5:
        return;
    default:
        std::cout << "Invalid choice.\n";
        break;
    }
    showMotionMenu();
    handleMotionMenu();
}

/**
 * @brief Displays the robot movement menu.
 */
void Menu::showMoveRobotMenu() {
    std::cout << "\n--- Move Robot Menu ---\n";
    std::cout << " 1. Move Forward\n";
    std::cout << " 2. Move Backward\n";
    std::cout << " 3. Constantly Forward\n";
    std::cout << " 4. Constantly Backward\n";
    std::cout << " 5. Constantly Move Left\n";
    std::cout << " 6. Constantly Move Right\n";
    std::cout << " 7. Constantly Turn Left\n";
    std::cout << " 8. Constantly Turn Right\n";
    std::cout << " 9. Turn Left(90 degrees)\n";
    std::cout << "10. Turn Right(90 degrees)\n";
    std::cout << "11. Move Left\n";
    std::cout << "12. Move Right\n";
    std::cout << "13. Stop\n";
    std::cout << "14. Back\n";
}

/**
 * @brief Handles the user options in the robot movement menu.
 */
void Menu::handleMoveRobotMenu() {
    int choice = getUserChoice();
    switch (choice) {
    case 1: // Move Forward
        controller->moveForward();
        Sleep(2000);
        controller->stop();
        std::cout << "Robot moved forward.\n";
        break;

    case 2: // Move Backward
        controller->moveBackward();
        Sleep(2000);
        controller->stop();
        std::cout << "Robot moved backward.\n";
        break;

    case 3: // Move Forward Continuously
        controller->moveForward();
        std::cout << "Robot is moving forward constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 4: // Move Backward Continuously
        controller->moveBackward();
        std::cout << "Robot is moving backward constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 5: // Move Left Continuously
        controller->moveLeft();
        std::cout << "Robot is moving left constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 6: // Move Right Continuously
        controller->moveRight();
        std::cout << "Robot is moving right constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 7: // Turn Left Continuously
        controller->turnLeft();
        std::cout << "Robot is turning left constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 8: // Turn Right Continuously
        controller->turnRight();
        std::cout << "Robot is turning right constantly. Press 13 to stop." << std::endl;
        while (true) {
            int userStop;
            std::cin >> userStop;
            if (userStop == 13) {
                controller->stop();
                std::cout << "Robot stopped." << std::endl;
                break;
            }
            else {
                std::cout << "Invalid command. Press 13 to stop the robot." << std::endl;
            }
        }
        break;

    case 9: // Turn Left (90 degrees)
        controller->turnLeft();
        Sleep(500);
        controller->stop();
        std::cout << "Robot turned left (90 degrees).\n";
        break;

    case 10: // Turn Right (90 degrees)
        controller->turnRight();
        Sleep(500);
        controller->stop();
        std::cout << "Robot turned right (90 degrees).\n";
        break;

    case 11: // Move Left
        controller->moveLeft();
        Sleep(2000);
        controller->stop();
        std::cout << "Robot moved left.\n";
        break;

    case 12: // Move Right
        controller->moveRight();
        Sleep(2000);
        controller->stop();
        std::cout << "Robot moved right.\n";
        break;

    case 13: // Stop
        controller->stop();
        std::cout << "Robot stopped.\n";
        break;

    case 14: // Come back
        return;

    default:
        std::cout << "Wrong choice.\n";
        break;
    }
    showMoveRobotMenu();
    handleMoveRobotMenu();
}

/**
 * @brief Handles the menu that makes the robot move a specified distance.
 */
void Menu::handleMoveDistanceMenu() {
    double distance;
    std::cout << "Enter the distance to move (in meters): ";
    std::cin >> distance;

    // Move the robot forward by the specified distance
    controller->moveForward();
    Sleep(distance * 1000); // Move for the specified duration
    controller->stop();
    std::cout << "Robot moved " << distance << " meters forward.\n";
}

/**
 * @brief Handles the menu that makes the robot stop when it gets close to a wall.
 */
void Menu::handleCloseWallMenu() {
    // Update lidar sensor data
    lidar->update();

    // Find the minimum distance to the wall
    int minIndex = 0;
    double minDistance = static_cast<LidarSensor*>(lidar)->getMin(minIndex);

    // Move towards the wall until a certain distance (e.g., 0.5 meters)
    while (minDistance > 0.5) {
        controller->moveForward();
        Sleep(500); // Move forward for a short time
        controller->stop();
        lidar->update();
        minDistance = static_cast<LidarSensor*>(lidar)->getMin(minIndex);
    }

    std::cout << "Robot is close to the wall.\n";
}

/**
 * @brief Displays the safe movement menu.
 */
void Menu::showNavigationMenu() {
    std::cout << "\n--- Safe Move Robot Menu ---\n";
    std::cout << "1. Move Forward Safely\n";
    std::cout << "2. Move Backward Safely\n";
    std::cout << "3. Back\n";
}

/**
 * @brief Processes the safe navigation menu.
 * @param irSensor IR sensor reference.
 * @param robotController Robot controller reference.
 */
void Menu::handleNavigationMenu(SensorInterface* irSensor, RobotController* robotController) {
    int choice = getUserChoice();
    SafeNavigation* safeNav = new SafeNavigation(static_cast<IRSensor*>(irSensor), robotController);
    switch (choice) {
    case 1:
        safeNav->moveForwardSafe();
        break;
    case 2:
        safeNav->moveBackwardSafe();
        break;
    case 3:
        std::cout << "Exiting navigation menu...\n";
        delete safeNav;
        return;
    default:
        std::cout << "Wrong choice.\n";
        break;
    }
    showNavigationMenu();
    handleNavigationMenu(irSensor, robotController);
}

/**
 * @brief Displays the sensor menu and processes user input.
 * @param irSensor IR sensor reference.
 * @param lidarSensor Lidar sensor reference.
 */
void Menu::displaySensorMenu(SensorInterface& irSensor, SensorInterface& lidarSensor) {
    int choice;
    bool inSensorMenu = true;

    while (inSensorMenu) {
        std::cout << "\n--- Sensor Menu ---" << std::endl;
        std::cout << "1. Show IR Sensor Values" << std::endl;
        std::cout << "2. Show Lidar Sensor Values" << std::endl;
        std::cout << "4. Add Sensor\n";
        std::cout << "5. Update Sensors\n";
        std::cout << "3. Back" << std::endl;
        std::cout << "Choose one: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            irSensor.update();
            std::cout << "IR Sensor Values: " << std::endl;
            for (int i = 0; i < 9; ++i) {
                std::cout << "Sensor " << i + 1 << ": " << irSensor.getSensorValue(i) << " meters" << std::endl;
            }
            break;
        case 2:
            lidarSensor.update();
            if (static_cast<LidarSensor&>(lidarSensor).getRangeNumber() > 0) {
                std::cout << "Lidar Sensor Values: " << std::endl;
                for (int i = 0; i < static_cast<LidarSensor&>(lidarSensor).getRangeNumber(); ++i) {
                    std::cout << "Range " << i << ": " << lidarSensor.getSensorValue(i)
                        << " meters, Angle: " << static_cast<LidarSensor&>(lidarSensor).getAngle(i) << " degrees\n";
                }
            }
            else {
                std::cout << "There is no Lidar data available." << std::endl;
            }
            break;
        case 3:
            inSensorMenu = false;
            break;
        case 4:
			handleAddSensorMenu();
			break;
		case 5:
			handleUpdateSensorsMenu();
			break;
        default:
            std::cout << "Invalid choice, please try again." << std::endl;
            break;
        }
    }
}

/**
 * @brief Handles the menu for adding a sensor.
 */
void Menu::handleAddSensorMenu() {
    int choice;
    std::cout << "\n--- Add Sensor Menu ---" << std::endl;
    std::cout << "1. Add Lidar Sensor" << std::endl;
    std::cout << "2. Add IR Sensor" << std::endl;
    std::cout << "3. Back" << std::endl;
    std::cout << "Choose one: ";
    std::cin >> choice;

    switch (choice) {
    case 1:
        controller->addSensor(lidar);
        std::cout << "Lidar sensor added.\n";
        break;
    case 2:
        controller->addSensor(ir);
        std::cout << "IR sensor added.\n";
        break;
    case 3:
        return;
    default:
        std::cout << "Invalid choice, please try again." << std::endl;
        break;
    }
}

/**
 * @brief Handles the menu for updating sensors.
 */
void Menu::handleUpdateSensorsMenu() {
    controller->updateSensors();
    std::cout << "Sensors updated.\n";
}

/**
 * @brief Gets a choice from the user.
 * @return The user's choice.
 */
int Menu::getUserChoice() {
    int choice;
    std::cout << "Choose one : ";
    std::cin >> choice;
    return choice;
}

/**
 * @brief The entry point of the program.
 *
 * @return On success, 0 is returned.
 */
int main() {
    FestoRobotAPI* api = new FestoRobotAPI();
    RobotController* rc = new RobotController(api);
    LidarSensor* ld = new LidarSensor(api);
    IRSensor* irs = new IRSensor(api);

    Menu menu(rc, ld, irs);
    menu.run();

    delete irs;
    delete ld;
    delete rc;
    delete api;

    return 0;
}



