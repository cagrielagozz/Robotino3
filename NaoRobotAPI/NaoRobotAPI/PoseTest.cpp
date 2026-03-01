#include "Pose.h"
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14
#endif

int main() {
    // Test 1: Default constructor
    Pose p1;
    std::cout << "Test 1 - Default Constructor: "
        << ((p1.getX() == 0.0 && p1.getY() == 0.0 && p1.getTh() == 0.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 2: Parameterized constructor
    Pose p2(5.0, 3.0, 45.0);
    std::cout << "Test 2 - Parameterized Constructor: "
        << ((p2.getX() == 5.0 && p2.getY() == 3.0 && p2.getTh() == 45.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 3: getX(), getY(), getTh()
    std::cout << "Test 3 - getX(), getY(), getTh(): "
        << ((p2.getX() == 5.0 && p2.getY() == 3.0 && p2.getTh() == 45.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 4: setX(), setY(), setTh()
    p1.setX(1.0);
    p1.setY(2.0);
    p1.setTh(90.0);
    std::cout << "Test 4 - setX(), setY(), setTh(): "
        << ((p1.getX() == 1.0 && p1.getY() == 2.0 && p1.getTh() == 90.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 5: operator==
    Pose p3(1.0, 2.0, 90.0);
    std::cout << "Test 5 - operator==: "
        << ((p1 == p3) ? "Passed" : "Failed")
        << std::endl;

    // Test 6: operator+
    Pose p4 = p1 + p2;
    std::cout << "Test 6 - operator+: "
        << ((p4.getX() == 6.0 && p4.getY() == 5.0 && p4.getTh() == 135.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 7: operator-
    Pose p5 = p2 - p1;
    std::cout << "Test 7 - operator-: "
        << ((std::abs(p5.getX() - 4.0) < 1e-9 &&
            std::abs(p5.getY() - 1.0) < 1e-9 &&
            std::abs(p5.getTh() - (-45.0)) < 1e-9)
            ? "Passed"
            : "Failed")
        << std::endl;

    // Test 8: operator+=
    p1 += p2;
    std::cout << "Test 8 - operator+=: "
        << ((p1.getX() == 6.0 && p1.getY() == 5.0 && p1.getTh() == 135.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 9: operator-=
    p1 -= p2;
    std::cout << "Test 9 - operator-=: "
        << ((p1.getX() == 1.0 && p1.getY() == 2.0 && p1.getTh() == 90.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 10: operator<
    std::cout << "Test 10 - operator<: "
        << ((p1 < p2) ? "Passed" : "Failed")
        << std::endl;

    // Test 11: getPose()
    double x, y, th;
    p2.getPose(x, y, th);
    std::cout << "Test 11 - getPose(): "
        << ((x == 5.0 && y == 3.0 && th == 45.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 12: setPose()
    p1.setPose(10.0, 20.0, 180.0);
    std::cout << "Test 12 - setPose(): "
        << ((p1.getX() == 10.0 && p1.getY() == 20.0 && p1.getTh() == 180.0) ? "Passed" : "Failed")
        << std::endl;

    // Test 13: findDistanceTo()
    double dist = p1.findDistanceTo(p2);
    std::cout << "Test 13 - findDistanceTo(): "
        << ((std::abs(dist - std::sqrt(std::pow(10.0 - 5.0, 2) + std::pow(20.0 - 3.0, 2))) < 1e-9) ? "Passed" : "Failed")
        << std::endl;

    // Test 14: findAngleTo()
    double angle = p1.findAngleTo(p2);
    std::cout << "Test 14 - findAngleTo(): "
        << ((std::abs(angle - std::atan2(3.0 - 20.0, 5.0 - 10.0) * (180.0 / M_PI)) < 1e-9) ? "Passed" : "Failed")
        << std::endl;

    return 0;
}
