#include "Record.h"
#include <iostream>
#include <cassert>

/**
 * @brief Tests the readLine method of the Record class.
 */
void testReadLine() {
    Record record("testfile.txt");

    // Set up the file with some content
    record.openFile();
    record.writeLine("First line");
    record.writeLine("Second line");
    record.closeFile();

    // Test reading the lines
    record.openFile();
    std::string line1 = record.readLine();
    std::string line2 = record.readLine();
    std::string line3 = record.readLine(); // This should fail and return an empty string
    record.closeFile();

    // Assertions to verify the read lines
    assert(line1 == "First line");
    assert(line2 == "Second line");
    assert(line3 == ""); // End of file should return an empty string

    std::cout << "testReadLine passed!" << std::endl;
}

/**
 * @brief Tests the overloaded operators of the Record class.
 */
void testOperators() {
    Record record("testfile_operators.txt");

    // Set up the file with some content using operator<<
    record.openFile();
    record << "First line";
    record << "Second line";
    record.closeFile();

    // Test reading the lines using operator>>
    record.openFile();
    std::string line1, line2, line3;
    record >> line1;
    record >> line2;
    record >> line3; // This should fail and return an empty string
    record.closeFile();

    // Assertions to verify the read lines
    assert(line1 == "First line");
    assert(line2 == "Second line");
    assert(line3 == ""); // End of file should return an empty string

    std::cout << "testOperators passed!" << std::endl;
}

/**
 * @brief Main function to run the Record tests.
 * @return int Exit status.
 */
int main() {
    testReadLine();
    testOperators();
    return 0;
}
