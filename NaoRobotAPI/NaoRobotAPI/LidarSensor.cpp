#include "LidarSensor.h"
#include <stdexcept>

/**
 * @brief Constructs a LidarSensor instance.
 */
LidarSensor::LidarSensor(FestoRobotAPI* robotAPI)
    : FestoRobotSensorInterface(robotAPI), ranges(nullptr), rangeNumber(0) {}

/**
 * @brief Destructor for cleaning up resources.
 */
LidarSensor::~LidarSensor()
{
    if (ranges != nullptr)
    {
        delete[] ranges;
    }
}

/**
 * @brief Updates the Lidar sensor data.
 * 
 * Retrieves the number of data points from the Lidar sensor, resizes the internal
 * array if needed, and populates it with the latest range values.
 */
void LidarSensor::update()
{
    int count = robotAPI->getLidarRangeNumber();
    if (count <= 0)
    {
        if (ranges != nullptr)
        {
            delete[] ranges;
            ranges = nullptr;
        }
        rangeNumber = 0;
        return;
    }

    if (rangeNumber != count)
    {
        if (ranges != nullptr)
        {
            delete[] ranges;
            ranges = nullptr;
        }
        rangeNumber = count;
        ranges = new double[rangeNumber];
    }

    float* tempData = new float[rangeNumber];
    robotAPI->getLidarRange(tempData);

    for (int i = 0; i < rangeNumber; i++)
    {
        ranges[i] = static_cast<double>(tempData[i]);
    }

    delete[] tempData;
}

/**
 * @brief Gets the Lidar distance at a specific index.
 * @param index Index of the range data.
 * @return The range value at the specified index.
 * @throws std::out_of_range If the index is out of bounds.
 */
double LidarSensor::getRange(int index) const
{
    if (index < 0 || index >= rangeNumber)
    {
        throw std::out_of_range("Index out of range");
    }
    return ranges[index];
}

/**
 * @brief Finds the maximum distance and its corresponding index.
 * @param indexRef Reference to store the index of the maximum distance.
 * @return The maximum distance value.
 */
double LidarSensor::getMax(int& indexRef) const
{
    if (rangeNumber == 0)
    {
        indexRef = -1;
        return 0.0;
    }
    double maxVal = ranges[0];
    int maxIndex = 0;
    for (int i = 1; i < rangeNumber; i++)
    {
        if (ranges[i] > maxVal)
        {
            maxVal = ranges[i];
            maxIndex = i;
        }
    }
    indexRef = maxIndex;
    return maxVal;
}

/**
 * @brief Finds the minimum distance and its corresponding index.
 * @param indexRef Reference to store the index of the minimum distance.
 * @return The minimum distance value.
 */
double LidarSensor::getMin(int& indexRef) const
{
    if (rangeNumber == 0)
    {
        indexRef = -1;
        return 0.0;
    }
    double minVal = ranges[0];
    int minIndex = 0;
    for (int i = 1; i < rangeNumber; i++)
    {
        if (ranges[i] < minVal)
        {
            minVal = ranges[i];
            minIndex = i;
        }
    }
    indexRef = minIndex;
    return minVal;
}

/**
 * @brief Accesses range values using array notation.
 * @param i Index of the range data.
 * @return The range value at the specified index.
 */
double LidarSensor::operator[](int i) const
{
    return getRange(i);
}

/**
 * @brief Gets the angle corresponding to a specific index.
 * @param i Index of the range data.
 * @return The angle in degrees for the specified index (-120 to 120 degrees).
 * @throws std::out_of_range If the index is out of bounds.
 */
double LidarSensor::getAngle(int i) const
{
    if (rangeNumber <= 1)
    {
        return 0.0;
    }

    if (i < 0 || i >= rangeNumber)
    {
        throw std::out_of_range("Index out of range in getAngle");
    }

    double step = 240.0 / (rangeNumber - 1);
    return -120.0 + (i * step);
}

/**
 * @brief Gets the total number of range points.
 * @return The number of range points.
 */
int LidarSensor::getRangeNumber() const
{
    return rangeNumber;
}

/**
 * @brief Retrieves the type of the sensor.
 */
std::string LidarSensor::getSensorType() const
{
    return "Lidar";
}

/**
 * @brief Retrieves the sensor value at a specific index.
 */
double LidarSensor::getSensorValue(int index) const
{
    return getRange(index);
}