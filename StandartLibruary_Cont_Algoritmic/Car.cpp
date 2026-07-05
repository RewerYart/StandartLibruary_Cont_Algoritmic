#include "Car.h"

#include <sstream>
#include <stdexcept>

Car::Car(int id, std::string name, int year, double engineVolume, double price)
    : id_(id), name_(std::move(name)), year_(year), engineVolume_(engineVolume), price_(price)
{
}

int Car::getId() const { return id_; }
const std::string& Car::getName() const { return name_; }
int Car::getYear() const { return year_; }
double Car::getEngineVolume() const { return engineVolume_; }
double Car::getPrice() const { return price_; }

void Car::setId(int id) { id_ = id; }
void Car::setName(const std::string& name) { name_ = name; }
void Car::setYear(int year) { year_ = year; }
void Car::setEngineVolume(double engineVolume) { engineVolume_ = engineVolume; }
void Car::setPrice(double price) { price_ = price; }

std::string Car::toFileLine() const
{
    std::ostringstream oss;
    oss << id_ << ';' << name_ << ';' << year_ << ';' << engineVolume_ << ';' << price_;
    return oss.str();
}

Car Car::fromFileLine(const std::string& line)
{
    std::istringstream iss(line);
    std::string idStr, name, yearStr, engineVolumeStr, priceStr;

    if (!std::getline(iss, idStr, ';') ||
        !std::getline(iss, name, ';') ||
        !std::getline(iss, yearStr, ';') ||
        !std::getline(iss, engineVolumeStr, ';') ||
        !std::getline(iss, priceStr, ';'))
    {
        throw std::runtime_error("Malformed car record: " + line);
    }

    return Car(std::stoi(idStr), name, std::stoi(yearStr), std::stod(engineVolumeStr), std::stod(priceStr));
}

std::ostream& operator<<(std::ostream& os, const Car& car)
{
    os << "#" << car.id_ << " | " << car.name_
       << " | year: " << car.year_
       << " | engine: " << car.engineVolume_ << "L"
       << " | price: $" << car.price_;
    return os;
}
