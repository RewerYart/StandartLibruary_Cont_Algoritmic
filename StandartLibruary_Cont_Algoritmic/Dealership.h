#pragma once

#include <algorithm>
#include <iterator>
#include <ostream>
#include <string>
#include <vector>

#include "Car.h"

class Dealership
{
public:
    explicit Dealership(std::string filePath);

    void load();
    void save() const;

    int add(Car car);
    bool remove(int id);
    bool edit(int id, const std::string& name, int year, double engineVolume, double price);

    template <typename Compare>
    void sortBy(Compare comp)
    {
        std::sort(cars_.begin(), cars_.end(), comp);
    }

    template <typename Predicate>
    std::vector<Car> findBy(Predicate pred) const
    {
        std::vector<Car> result;
        std::copy_if(cars_.begin(), cars_.end(), std::back_inserter(result), pred);
        return result;
    }

    void printAll(std::ostream& os) const;

    Car* findById(int id);
    const std::vector<Car>& all() const;
    bool empty() const;

private:
    std::string filePath_;
    std::vector<Car> cars_;
    int nextId_ = 1;
};
