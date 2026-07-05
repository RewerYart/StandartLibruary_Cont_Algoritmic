#pragma once

#include <iostream>
#include <string>

class Car
{
public:
    Car() = default;
    Car(int id, std::string name, int year, double engineVolume, double price);

    int getId() const;
    const std::string& getName() const;
    int getYear() const;
    double getEngineVolume() const;
    double getPrice() const;

    void setId(int id);
    void setName(const std::string& name);
    void setYear(int year);
    void setEngineVolume(double engineVolume);
    void setPrice(double price);

    std::string toFileLine() const;
    static Car fromFileLine(const std::string& line);

    friend std::ostream& operator<<(std::ostream& os, const Car& car);

private:
    int id_ = 0;
    std::string name_;
    int year_ = 0;
    double engineVolume_ = 0.0;
    double price_ = 0.0;
};
