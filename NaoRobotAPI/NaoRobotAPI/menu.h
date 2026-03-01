#ifndef MENU_H
#define MENU_H

#include "RobotController.h"
#include "SensorInterface.h"

/**
 * @file Menu.h
 * @brief Definition of the Menu class, which facilitates interaction between the user and the robot.
 *
 * This file contains the Menu class, which is used for robot control and sensor interactions.
 */

/**
 * @class Menu
 * @brief Class that manages the robot control and sensor interaction menu.
 *
 * The Menu class provides a set of menus that allow the user to control the robot and access sensor data.
 */
class Menu {
private:
    RobotController* controller; ///< Robot controller object to manage the robot's control.
    SensorInterface* lidar;      ///< Robot's Lidar sensor.
    SensorInterface* ir;         ///< Robot's IR sensor.
    bool isConnected;            ///< Represents the connection status of the robot.
    bool running;                ///< Represents the running status of the menu.

    /**
     * @brief Displays the main menu.
     */
    void showMainMenu();

    /**
     * @brief Displays the connection menu.
     */
    void showConnectionMenu();

    /**
     * @brief Displays the motion menu.
     */
    void showMotionMenu();

    /**
     * @brief Displays the navigation menu.
     */
    void showNavigationMenu();

    /**
     * @brief Handles the navigation menu.
     *
     * @param ir IR sensor object.
     * @param controller Robot controller.
     */
    void handleNavigationMenu(SensorInterface* ir, RobotController* controller);

    /**
     * @brief Displays the robot movement menu.
     */
    void showMoveRobotMenu();

    /**
     * @brief Displays the sensor menu.
     *
     * @param irSensor IR sensor object.
     * @param lidarSensor Lidar sensor object.
     */
    void displaySensorMenu(SensorInterface& irSensor, SensorInterface& lidarSensor);

    /**
     * @brief Handles the user options in the main menu.
     */
    void handleMainMenu();

    /**
     * @brief Handles the user options in the connection menu.
     */
    void handleConnectionMenu();

    /**
     * @brief Handles the user options in the motion menu.
     */
    void handleMotionMenu();

    /**
     * @brief Handles the user options in the robot movement menu.
     */
    void handleMoveRobotMenu();

    /**
     * @brief Handles the menu that makes the robot move a specified distance.
     */
    void handleMoveDistanceMenu();

    /**
     * @brief Handles the menu that makes the robot stop when it gets close to a wall.
     */
    void handleCloseWallMenu();

    /**
     * @brief Handles the menu for adding a sensor.
     */
    void handleAddSensorMenu();

    /**
     * @brief Handles the menu for updating sensors.
     */
    void handleUpdateSensorsMenu();

    /**
     * @brief Gets the user's menu choice input.
     *
     * @return The menu option selected by the user.
     */
    int getUserChoice();

public:
    /**
     * @brief Constructor for the Menu class.
     *
     * @param rc Robot controller object.
     * @param ld Lidar sensor object.
     * @param irs IR sensor object.
     */
    Menu(RobotController* rc, SensorInterface* ld, SensorInterface* irs);

    /**
     * @brief Runs the menu.
     */
    void run();
};

#endif // MENU_H