#pragma once
#include <string>
#include <fstream>

/**
 * @class Record
 * @brief Manages file operations for reading and writing data.
 */
class Record {
private:
    std::string fileName; ///< Name of the file.
    std::fstream file; ///< File stream object.
public:
    /**
     * @brief Constructs a Record instance.
     * @param fn Name of the file.
     */
    Record(std::string fn = "");
    /**
     * @brief Destructor for cleaning up resources.
     */
    ~Record();
    /**
     * @brief Opens the file.
     * @return True if the file is opened successfully, false otherwise.
     */
    bool openFile();
    /**
     * @brief Closes the file.
     * @return True if the file is closed successfully, false otherwise.
     */
    bool closeFile();
    /**
     * @brief Sets the file name.
     * @param str Name of the file.
     */
    void setFileName(std::string str) { fileName = str; }
    /**
     * @brief Reads a line from the file.
     * @return The line read from the file.
     */
    std::string readLine();
    /**
     * @brief Writes a line to the file.
     * @param str The line to be written.
     * @return True if the line is written successfully, false otherwise.
     */
    bool writeLine(const std::string& str);
    /**
     * @brief Overloads the << operator to write a line to the file.
     * @param record Reference to the Record object.
     * @param str The line to be written.
     * @return Reference to the Record object.
     */
    friend Record& operator<<(Record& record, const std::string& str);
    /**
     * @brief Overloads the >> operator to read a line from the file.
     * @param record Reference to the Record object.
     * @param str Reference to store the line read.
     * @return Reference to the Record object.
     */
    friend Record& operator>>(Record& record, std::string& str);
};
