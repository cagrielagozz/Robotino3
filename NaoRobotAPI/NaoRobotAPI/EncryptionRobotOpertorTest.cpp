#include <iostream>
#include "Point.h"
#include "RobotOperator.h"
#include "Encryption.h"
using namespace std;

/**
 * @brief Test the Point class functionality.
 * 
 * This function demonstrates how to use the Point class to set coordinates, 
 * calculate distances, and compute angles between points.
 */
void testPoint() {
    cout << "Testing Point class...\n";
    cout << "-----------------------\n";
    
    // Create two points
    Point p1, p2;
    p1.setX(3.0);  ///< Set X coordinate of p1
    p1.setY(4.0);  ///< Set Y coordinate of p1
    p2.setPoint(6.0, 0.0);  ///< Set both X and Y coordinates of p2

    cout << "p1: (" << p1.getX() << ", " << p1.getY() << ")\n";
    cout << "p2: (" << p2.getX() << ", " << p2.getY() << ")\n";

    // Test distance calculation
    Point p3;
    p3.setPoint(0.0, 8.0);  ///< Set point p3 coordinates
    cout << "p3: (" << p3.getX() << ", " << p3.getY() << ")\n";
    double distance = p2.findDistanceTo(p3);  ///< Calculate distance from p2 to p3
    cout << "Distance from p2 to p3: " << distance << "\n";

    // Test angle calculation
    double angle = p2.findAngleTo(p3);  ///< Calculate angle from p2 to p3
    cout << "Angle from p2 to p3: " << angle << " radians\n";
}

/**
 * @brief Test the Encryption class functionality.
 * 
 * This function demonstrates the encryption and decryption process using
 * the Encryption class.
 */
void testEncryption() {
    cout << "\nTesting Encryption class...\n";
    cout << "---------------------------\n";
    Encryption encryption;

    int originalCode = 1234;  ///< Original code to be encrypted
    int encryptedCode = encryption.encrypt(originalCode);  ///< Encrypt the code
    int decryptedCode = encryption.decrypt(encryptedCode);  ///< Decrypt the code

    cout << "Original code: " << originalCode << "\n";
    cout << "Encrypted code: " << encryptedCode << "\n";
    cout << "Decrypted code: " << decryptedCode << "\n";

    if (originalCode == decryptedCode) {
        cout << "Encryption and decryption successful!\n";
    } else {
        cout << "Error in encryption/decryption process.\n";
    }
    cout << endl;
}

/**
 * @brief Test the RobotOperator class functionality.
 * 
 * This function demonstrates the usage of the RobotOperator class,
 * including checking access codes and printing operator information.
 */
void testRobotOperator() {
    cout << "IMPORTANT !!!! accessCode is arranged as 1234\n";

    cout << "\nTesting RobotOperator class...\n";
    cout << "--------------------------------\n";

    RobotOperator op("John", "Doe", 5678);  ///< Create a RobotOperator instance

    // Print operator information
    op.print();  ///< Print operator details

    // Test access code with incorrect code
    if (op.checkAccessCode(0056)) {
        cout << "Access granted!" << endl;
    } else {
        cout << "Access denied!" << endl;
    }

    // Test access code with correct code
    if (op.checkAccessCode(5678)) {
        cout << "Access granted!" << endl;
    } else {
        cout << "Access denied!" << endl;
    }

    op.print();  ///< Print updated operator details
}

/**
 * @brief Main function to test all the classes.
 * 
 * This function calls the test functions for Point, Encryption, and RobotOperator classes.
 * 
 * @return int Returns 0 when the program ends successfully.
 */
int main() {
    testPoint();         ///< Test Point class functionality
    testEncryption();    ///< Test Encryption class functionality
    testRobotOperator(); ///< Test RobotOperator class functionality

    return 0;  ///< Return 0 to indicate successful execution
}
