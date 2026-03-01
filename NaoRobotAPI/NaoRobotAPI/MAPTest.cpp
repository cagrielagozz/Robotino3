#include "MAP.h"
#include "Point.h"
#include <iostream>

/**
 * @brief Tests the insertPoint method of the MAP class.
 */
void testInsertPoint() {
    MAP map;
    Point p(2, 3);
    map.insertPoint(p);
    if (map.getGrid(2, 3) == 1) {
        std::cout << "testInsertPoint passed." << std::endl;
    }
    else {
        std::cout << "testInsertPoint failed." << std::endl;
    }
}

/**
 * @brief Tests the getGrid method of the MAP class.
 */
void testGetGrid() {
    MAP map;
    map.setGrid(1, 1, 5);
    if (map.getGrid(1, 1) == 5) {
        std::cout << "testGetGrid passed." << std::endl;
    }
    else {
        std::cout << "testGetGrid failed." << std::endl;
    }
}

/**
 * @brief Tests the setGrid method of the MAP class.
 */
void testSetGrid() {
    MAP map;
    map.setGrid(1, 1, 5);
    if (map.getGrid(1, 1) == 5) {
        std::cout << "testSetGrid passed." << std::endl;
    }
    else {
        std::cout << "testSetGrid failed." << std::endl;
    }
}

/**
 * @brief Tests the clearMap method of the MAP class.
 */
void testClearMap() {
    MAP map;
    map.setGrid(1, 1, 5);
    map.clearMap();
    if (map.getGrid(1, 1) == 0) {
        std::cout << "testClearMap passed." << std::endl;
    }
    else {
        std::cout << "testClearMap failed." << std::endl;
    }
}

/**
 * @brief Tests the printInfo method of the MAP class.
 */
void testPrintInfo() {
    MAP map;
    map.printInfo();
    std::cout << "testPrintInfo passed (manual verification required)." << std::endl;
}

/**
 * @brief Tests the showMap method of the MAP class.
 */
void testShowMap() {
    MAP map;
    map.showMap();
    std::cout << "testShowMap passed (manual verification required)." << std::endl;
}

/**
 * @brief Tests the getNumberX method of the MAP class.
 */
void testGetNumberX() {
    MAP map;
    if (map.getNumberX() == 18) {
        std::cout << "testGetNumberX passed." << std::endl;
    }
    else {
        std::cout << "testGetNumberX failed." << std::endl;
    }
}

/**
 * @brief Tests the getNumberY method of the MAP class.
 */
void testGetNumberY() {
    MAP map;
    if (map.getNumberY() == 15) {
        std::cout << "testGetNumberY passed." << std::endl;
    }
    else {
        std::cout << "testGetNumberY failed." << std::endl;
    }
}

/**
 * @brief Tests the addGridSize method of the MAP class.
 */
void testAddGridSize() {
    MAP map;
    if (map.addGridSize() == 5) {
        std::cout << "testAddGridSize passed." << std::endl;
    }
    else {
        std::cout << "testAddGridSize failed." << std::endl;
    }
}

/**
 * @brief Tests the setGridSize method of the MAP class.
 */
void testSetGridSize() {
    MAP map;
    map.setGridSize(10);
    if (map.addGridSize() == 10) {
        std::cout << "testSetGridSize passed." << std::endl;
    }
    else {
        std::cout << "testSetGridSize failed." << std::endl;
    }
}

/**
 * @brief Main function to run the MAP tests.
 * @return int Exit status.
 */
int main() {
    testInsertPoint();
    testGetGrid();
    testSetGrid();
    testClearMap();
    testPrintInfo();
    testShowMap();
    testGetNumberX();
    testGetNumberY();
    testAddGridSize();
    testSetGridSize();
    return 0;
}
