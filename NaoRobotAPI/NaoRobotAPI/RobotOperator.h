#pragma once
#ifndef ROBOTOPERATOR_H
#define ROBOTOPERATOR_H

#include <string>
using namespace std;

/**
 * @file RobotOperator.h
 * @brief Header file containing the definition of the RobotOperator class.
 * 
 * This file defines the RobotOperator class, which stores information about a robot operator
 * and provides mechanisms for access control.
 */

/**
 * @class RobotOperator
 * @brief Class representing a robot operator.
 * 
 * The RobotOperator class is used to store information about an operator such as name, surname,
 * and access code, as well as to manage access control.
 */
class RobotOperator {
private:
    string name;          ///< The operator's name.
    string surname;       ///< The operator's surname.
    unsigned int accessCode; ///< The operator's encrypted access code.
    bool accessState;     ///< The operator's access status.

    /**
     * @brief Encrypts an access code.
     * 
     * @param code The access code to be encrypted.
     * @return The encrypted code.
     */
    int encryptCode(int code) const;

    /**
     * @brief Decrypts an encrypted access code.
     * 
     * @param code The encrypted code to be decrypted.
     * @return The decrypted (original) code.
     */
    int decryptCode(int code) const;

public:
    /**
     * @brief Constructor for the RobotOperator class.
     * 
     * @param name The operator's name.
     * @param surname The operator's surname.
     * @param code The operator's access code.
     */
    RobotOperator(const std::string& name, const std::string& surname, int code);

    /**
     * @brief Checks the operator's access code.
     * 
     * @param code The access code entered by the user.
     * @return True if the code is correct, false otherwise.
     */
    bool checkAccessCode(int code);

    /**
     * @brief Prints the operator's information and access status.
     */
    void print() const;
};

#endif // ROBOTOPERATOR_H
