#include "Dealership.h"

#include <fstream>

Dealership::Dealership(std::string filePath) : filePath_(std::move(filePath))
{
}

void Dealership::load()
{
    cars_.clear();
    std::ifstream in(filePath_);
    if (!in.is_open())
        return;

    std::string line;
    int maxId = 0;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        Car car = Car::fromFileLine(line);
        maxId = std::max(maxId, car.getId());
        cars_.push_back(std::move(car));
    }
    nextId_ = maxId + 1;
}

void Dealership::save() const
{
    std::ofstream out(filePath_, std::ios::trunc);
    for (auto it = cars_.cbegin(); it != cars_.cend(); ++it)
    {
        out << it->toFileLine() << '\n';
    }
}

int Dealership::add(Car car)
{
    car.setId(nextId_++);
    cars_.push_back(car);
    save();
    return car.getId();
}

bool Dealership::remove(int id)
{
    auto newEnd = std::remove_if(cars_.begin(), cars_.end(),
        [id](const Car& c) { return c.getId() == id; });
    if (newEnd == cars_.end())
        return false;

    cars_.erase(newEnd, cars_.end());
    save();
    return true;
}

bool Dealership::edit(int id, const std::string& name, int year, double engineVolume, double price)
{
    Car* car = findById(id);
    if (!car)
        return false;

    car->setName(name);
    car->setYear(year);
    car->setEngineVolume(engineVolume);
    car->setPrice(price);
    save();
    return true;
}

void Dealership::printAll(std::ostream& os) const
{
    if (cars_.empty())
    {
        os << "(no cars in the dealership)\n";
        return;
    }

    for (auto it = cars_.cbegin(); it != cars_.cend(); ++it)
    {
        os << *it << '\n';
    }
}

Car* Dealership::findById(int id)
{
    auto it = std::find_if(cars_.begin(), cars_.end(),
        [id](const Car& c) { return c.getId() == id; });
    return it != cars_.end() ? &(*it) : nullptr;
}

const std::vector<Car>& Dealership::all() const
{
    return cars_;
}

bool Dealership::empty() const
{
    return cars_.empty();
}
