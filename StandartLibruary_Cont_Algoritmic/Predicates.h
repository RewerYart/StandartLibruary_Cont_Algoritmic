#pragma once

#include <algorithm>
#include <cctype>
#include <string>

#include "Car.h"


struct NameContains
{
    std::string substring;

    bool operator()(const Car& car) const
    {
        const std::string& name = car.getName();
        auto it = std::search(
            name.begin(), name.end(),
            substring.begin(), substring.end(),
            [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); });
        return it != name.end();
    }
};

struct YearEquals
{
    int year = 0;

    bool operator()(const Car& car) const
    {
        return car.getYear() == year;
    }
};

struct EngineVolumeInRange
{
    double min = 0.0;
    double max = 0.0;

    bool operator()(const Car& car) const
    {
        return car.getEngineVolume() >= min && car.getEngineVolume() <= max;
    }
};

struct PriceInRange
{
    double min = 0.0;
    double max = 0.0;

    bool operator()(const Car& car) const
    {
        return car.getPrice() >= min && car.getPrice() <= max;
    }
};
