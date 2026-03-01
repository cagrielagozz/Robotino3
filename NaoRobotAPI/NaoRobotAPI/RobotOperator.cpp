/**
 * @file RobotOperator.cpp
 * @brief Implementation file for the RobotOperator class.
 * 
 * This file contains the implementation of the methods of the RobotOperator class, 
 * which represents the properties and behaviors of a robot operator.
 */

#include "RobotOperator.h"
#include <iostream>
#include "Encryption.h"
using namespace std;

/**
 * @brief Constructor of the RobotOperator class.
 * 
 * @param name The operator's name.
 * @param surname The operator's surname.
 * @param code The operator's access code (before encryption).
 */
RobotOperator::RobotOperator(const string& name, const string& surname, int code) 
    : name(name), surname(surname), accessCode(Encryption::encrypt(code)), accessState(false) {
}

/**
 * @brief Encrypts the given access code.
 * 
 * @param code The access code to be encrypted.
 * @return The encrypted access code.
 */
int RobotOperator::encryptCode(int code) const {
    return Encryption::encrypt(code); // Using Encryption class for encryption
}

/**
 * @brief Decrypts the given encrypted code.
 * 
 * @param code The encrypted access code.
 * @return The decrypted (original) access code.
 */
int RobotOperator::decryptCode(int code) const {
    return Encryption::decrypt(code); // Using Encryption class for decryption
}

/**
 * @brief Checks the operator's access code.
 * 
 * @param code The access code entered by the user.
 * @return True if the code is correct, false otherwise.
 * 
 * If the code is correct, the access state is updated.
 */
bool RobotOperator::checkAccessCode(int code) {
    if(decryptCode(accessCode) == code) {
        accessState = true; // Grant access if the code is correct
        return true;
    } else {
        accessState = false; // Deny access if the code is incorrect
        return false;
    }
}

/**
 * @brief Prints the operator's information.
 * 
 * Displays the operator's name, surname, and access status on the screen.
 */
void RobotOperator::print() const {
    cout << "Operator Name: " << name << endl;
    cout << "Operator Surname: " << surname << endl;
    if (accessState) {
        cout << "Access Granted" << endl;
    } else {
        cout << "Access Denied" << endl;
    }
}
