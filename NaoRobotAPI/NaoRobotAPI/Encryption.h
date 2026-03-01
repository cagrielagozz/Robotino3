#pragma once
#ifndef ENCRYPTION_H
#define ENCRYPTION_H

/**
 * @file Encryption.h
 * @brief Header file containing the definition of the Encryption class.
 * 
 * This file defines the Encryption class, which provides functions for encrypting 
 * and decrypting 4-digit numbers.
 */

/**
 * @class Encryption
 * @brief Class used for encrypting and decrypting 4-digit numbers.
 * 
 * The Encryption class performs encryption and decryption operations through static methods.
 */
class Encryption {
public:
    /**
     * @brief Encrypts a given number.
     * 
     * @param code The 4-digit number to be encrypted.
     * @return The encrypted number.
     */
    static int encrypt(int code);

    /**
     * @brief Decrypts a given encrypted number.
     * 
     * @param code The encrypted 4-digit number.
     * @return The decrypted (original) number.
     */
    static int decrypt(int code);
};

#endif // ENCRYPTION_H
