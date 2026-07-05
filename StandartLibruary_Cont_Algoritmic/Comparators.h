#pragma once

#include "Car.h"

struct CompareByName
{
    bool ascending = true;

    bool operator()(const Car& a, const Car& b) const
    {
        return ascending ? a.getName() < b.getName() : a.getName() > b.getName();
    }
};

struct CompareByYear
{
    bool ascending = true;

    bool operator()(const Car& a, const Car& b) const
    {
        return ascending ? a.getYear() < b.getYear() : a.getYear() > b.getYear();
    }
};

struct CompareByEngineVolume
{
    bool ascending = true;

    bool operator()(const Car& a, const Car& b) const
    {
        return ascending ? a.getEngineVolume() < b.getEngineVolume() : a.getEngineVolume() > b.getEngineVolume();
    }
};

struct CompareByPrice
{
    bool ascending = true;

    bool operator()(const Car& a, const Car& b) const
    {
        return ascending ? a.getPrice() < b.getPrice() : a.getPrice() > b.getPrice();
    }
};
