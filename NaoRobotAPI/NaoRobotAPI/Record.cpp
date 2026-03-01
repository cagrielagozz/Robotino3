#include "Record.h"
#include <iostream>
#include <cstdio>

/**
 * @brief Constructs a Record instance.
 * @param fn Name of the file.
 */
Record::Record(std::string fn) : fileName(fn) {
    if (fileName.empty())
        std::cerr << "File name is empty..." << std::endl;
}

/**
 * @brief Opens the file.
 * @return True if the file is opened successfully, false otherwise.
 */
bool Record::openFile() {
    file.open(fileName, std::ios::in | std::ios::out | std::ios::app);
    if (file.is_open())
        return true;
    else
        return false;
}

/**
 * @brief Closes the file.
 * @return True if the file is closed successfully, false otherwise.
 */
bool Record::closeFile() {
    file.close();
    if (!file.is_open())
        return true;
    else
        return false;
}

/**
 * @brief Reads a line from the file.
 * @return The line read from the file.
 */
std::string Record::readLine() {
    std::string output;
    if (file.is_open() && std::getline(file, output))
        return output;
    else {
        std::cerr << "Reading from file failed or end of file reached..." << std::endl;
        return "";
    }
}

/**
 * @brief Writes a line to the file.
 * @param str The line to be written.
 * @return True if the line is written successfully, false otherwise.
 */
bool Record::writeLine(const std::string& str) {
    if (file.is_open()) {
        file << str << std::endl;
        return true;
    }
    else {
        std::cerr << "Writing to file is failed..." << std::endl;
        return false;
    }
}

/**
 * @brief Overloads the << operator to write a line to the file.
 * @param record Reference to the Record object.
 * @param str The line to be written.
 * @return Reference to the Record object.
 */
Record& operator<<(Record& record, const std::string& str) {
    if (!record.file.is_open())
        std::cerr << "File is not opened, << operation failed..." << std::endl;
    record.file << str << std::endl;
    return record;
}

/**
 * @brief Overloads the >> operator to read a line from the file.
 * @param record Reference to the Record object.
 * @param str Reference to store the line read.
 * @return Reference to the Record object.
 */
Record& operator>>(Record& record, std::string& str) {
    if (!record.file.is_open())
        std::cerr << "File is not opened, >> operation failed..." << std::endl;
    std::getline(record.file, str);
    return record;
}

/**
 * @brief Destructor for cleaning up resources.
 */
Record::~Record() {
    if (file.is_open())
        file.close();
    if (!fileName.empty())
        std::remove(fileName.c_str());
    else
        std::cerr << "File destructor failed..." << std::endl;
}