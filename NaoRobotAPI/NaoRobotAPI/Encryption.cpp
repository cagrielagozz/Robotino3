/**
 * @file Encryption.cpp
 * @brief Implementation file containing the encryption and decryption operations for the Encryption class.
 * 
 * This file contains the Encryption class, which provides functions to encrypt and decrypt a 4-digit number.
 */

#include "Encryption.h"
#include <stdexcept> // For error handling
#include <cmath>     // For mathematical operations
using namespace std;

/**
 * @brief Encrypts a 4-digit number.
 * 
 * The encryption process adds 7 to each digit, takes the result modulo 10,
 * and swaps certain digits.
 * 
 * @param number The 4-digit number to be encrypted.
 * @return The encrypted number.
 */
int Encryption::encrypt(int number) {
    // Separate the digits
    int digits[4];
    for (int i = 3; i >= 0; --i) {
        digits[i] = number % 10;
        number /= 10;
    }

    // Add 7 to each digit and take the result modulo 10
    for (int i = 0; i < 4; ++i) {
        digits[i] = (digits[i] + 7) % 10;
    }

    // Swap the first and third digits
    swap(digits[0], digits[2]);

    // Swap the second and fourth digits
    swap(digits[1], digits[3]);

    // Recombine the number
    int encryptedNumber = 0;
    for (int i = 0; i < 4; ++i) {
        encryptedNumber = encryptedNumber * 10 + digits[i];
    }

    return encryptedNumber;
}

/**
 * @brief Decrypts an encrypted number.
 * 
 * The decryption process swaps certain digits and subtracts 7 from each digit.
 * 
 * @param number The encrypted 4-digit number.
 * @return The decrypted (original) number.
 */
int Encryption::decrypt(int number) {
    // Separate the digits
    int digits[4];
    for (int i = 3; i >= 0; --i) {
        digits[i] = number % 10;
        number /= 10;
    }

    // Swap the first and third digits back
    swap(digits[0], digits[2]);

    // Swap the second and fourth digits back
    swap(digits[1], digits[3]);

    // Subtract 7 from each digit, adding 10 to handle negative results
    for (int i = 0; i < 4; ++i) {
        digits[i] = (digits[i] + 3) % 10; // +3 because 10 - 7 = 3
    }

    // Recombine the number
    int decryptedNumber = 0;
    for (int i = 0; i < 4; ++i) {
        decryptedNumber = decryptedNumber * 10 + digits[i];
    }

    return decryptedNumber;
}
