#include "ConsoleUI.h"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

#include "Comparators.h"
#include "Predicates.h"

namespace
{
    constexpr int MIN_YEAR = 1900;
    constexpr int MAX_YEAR = 2100;
}

ConsoleUI::ConsoleUI(Dealership& dealership) : dealership_(dealership)
{
}

std::string ConsoleUI::readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {

        std::cout << "\nInput closed, exiting.\n";
        std::exit(0);
    }
    return line;
}

bool ConsoleUI::tryParseInt(const std::string& s, int& out)
{
    if (s.empty())
        return false;
    try
    {
        size_t pos = 0;
        out = std::stoi(s, &pos);
        return pos == s.size();
    }
    catch (...)
    {
        return false;
    }
}

bool ConsoleUI::tryParseDouble(const std::string& s, double& out)
{
    if (s.empty())
        return false;
    try
    {
        size_t pos = 0;
        out = std::stod(s, &pos);
        return pos == s.size();
    }
    catch (...)
    {
        return false;
    }
}

std::string ConsoleUI::formatDouble(double value)
{

    std::ostringstream oss;
    oss << value;
    return oss.str();
}

int ConsoleUI::readInt(const std::string& prompt)
{
    while (true)
    {
        int value;
        if (tryParseInt(readLine(prompt), value))
            return value;
        std::cout << "Please enter a valid whole number.\n";
    }
}

int ConsoleUI::readIntInRange(const std::string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        int value = readInt(prompt);
        if (value >= minValue && value <= maxValue)
            return value;
        std::cout << "Please enter a number between " << minValue << " and " << maxValue << ".\n";
    }
}

double ConsoleUI::readPositiveDouble(const std::string& prompt)
{
    while (true)
    {
        double value;
        if (tryParseDouble(readLine(prompt), value) && value > 0.0)
            return value;
        std::cout << "Please enter a positive number.\n";
    }
}

std::string ConsoleUI::readNonEmptyLine(const std::string& prompt)
{
    while (true)
    {
        std::string line = readLine(prompt);
        if (!line.empty() && line.find(';') == std::string::npos)
            return line;
        std::cout << "Value must not be empty and must not contain ';'.\n";
    }
}

std::string ConsoleUI::readLineOrDefault(const std::string& prompt, const std::string& currentValue)
{
    while (true)
    {
        std::string line = readLine(prompt);
        if (line.empty())
            return currentValue;
        if (line.find(';') == std::string::npos)
            return line;
        std::cout << "Value must not contain ';'.\n";
    }
}

int ConsoleUI::readIntOrDefaultInRange(const std::string& prompt, int currentValue, int minValue, int maxValue)
{
    while (true)
    {
        std::string line = readLine(prompt);
        if (line.empty())
            return currentValue;

        int value;
        if (tryParseInt(line, value) && value >= minValue && value <= maxValue)
            return value;
        std::cout << "Please enter a number between " << minValue << " and " << maxValue << ".\n";
    }
}

double ConsoleUI::readPositiveDoubleOrDefault(const std::string& prompt, double currentValue)
{
    while (true)
    {
        std::string line = readLine(prompt);
        if (line.empty())
            return currentValue;

        double value;
        if (tryParseDouble(line, value) && value > 0.0)
            return value;
        std::cout << "Please enter a positive number.\n";
    }
}

void ConsoleUI::showMainMenu() const
{
    std::cout << "\n==== Car Dealership ====\n"
              << "1. Add car\n"
              << "2. Edit car\n"
              << "3. Delete car\n"
              << "4. Print all cars\n"
              << "5. Sort cars\n"
              << "6. Search cars\n"
              << "0. Exit\n";
}

void ConsoleUI::handleAdd()
{
    std::cout << "\n-- Add car --\n";
    std::string name = readNonEmptyLine("Name: ");
    int year = readIntInRange("Year (1900-2100): ", MIN_YEAR, MAX_YEAR);
    double engineVolume = readPositiveDouble("Engine volume (liters): ");
    double price = readPositiveDouble("Price: ");

    int id = dealership_.add(Car(0, name, year, engineVolume, price));
    std::cout << "Car added with id #" << id << ".\n";
}

void ConsoleUI::handleEdit()
{
    if (dealership_.empty())
    {
        std::cout << "The dealership has no cars to edit.\n";
        return;
    }

    std::cout << "\n-- Edit car --\n";
    dealership_.printAll(std::cout);
    int id = readInt("Enter id to edit (0 to cancel): ");
    if (id == 0)
        return;

    Car* car = dealership_.findById(id);
    if (!car)
    {
        std::cout << "No car with id #" << id << " found.\n";
        return;
    }

    std::cout << "Leave a field empty and press Enter to keep its current value.\n";
    std::string name = readLineOrDefault("Name [" + car->getName() + "]: ", car->getName());
    int year = readIntOrDefaultInRange("Year [" + std::to_string(car->getYear()) + "]: ", car->getYear(), MIN_YEAR, MAX_YEAR);
    double engineVolume = readPositiveDoubleOrDefault(
        "Engine volume [" + formatDouble(car->getEngineVolume()) + "]: ", car->getEngineVolume());
    double price = readPositiveDoubleOrDefault("Price [" + formatDouble(car->getPrice()) + "]: ", car->getPrice());

    dealership_.edit(id, name, year, engineVolume, price);
    std::cout << "Car #" << id << " updated.\n";
}

void ConsoleUI::handleDelete()
{
    if (dealership_.empty())
    {
        std::cout << "The dealership has no cars to delete.\n";
        return;
    }

    std::cout << "\n-- Delete car --\n";
    dealership_.printAll(std::cout);
    int id = readInt("Enter id to delete (0 to cancel): ");
    if (id == 0)
        return;

    if (dealership_.remove(id))
        std::cout << "Car #" << id << " deleted.\n";
    else
        std::cout << "No car with id #" << id << " found.\n";
}

void ConsoleUI::handlePrintAll() const
{
    std::cout << "\n-- All cars --\n";
    dealership_.printAll(std::cout);
}

void ConsoleUI::handleSort()
{
    std::cout << "\n-- Sort cars --\n"
              << "1. Name\n"
              << "2. Year\n"
              << "3. Engine volume\n"
              << "4. Price\n"
              << "0. Back\n";
    int field = readIntInRange("Choice: ", 0, 4);
    if (field == 0)
        return;

    std::cout << "1. Ascending\n2. Descending\n";
    int direction = readIntInRange("Choice: ", 1, 2);
    bool ascending = (direction == 1);

    switch (field)
    {
    case 1:
        dealership_.sortBy(CompareByName{ ascending });
        break;
    case 2:
        dealership_.sortBy(CompareByYear{ ascending });
        break;
    case 3:
        dealership_.sortBy(CompareByEngineVolume{ ascending });
        break;
    case 4:
        dealership_.sortBy(CompareByPrice{ ascending });
        break;
    default:
        break;
    }

    std::cout << "Sorted.\n";
    dealership_.printAll(std::cout);
}

void ConsoleUI::handleSearch()
{
    std::cout << "\n-- Search cars --\n"
              << "1. Name (substring)\n"
              << "2. Year (exact)\n"
              << "3. Engine volume (range)\n"
              << "4. Price (range)\n"
              << "0. Back\n";
    int criterion = readIntInRange("Choice: ", 0, 4);
    if (criterion == 0)
        return;

    std::vector<Car> results;
    switch (criterion)
    {
    case 1:
    {
        std::string substring = readNonEmptyLine("Substring: ");
        results = dealership_.findBy(NameContains{ substring });
        break;
    }
    case 2:
    {
        int year = readIntInRange("Year: ", MIN_YEAR, MAX_YEAR);
        results = dealership_.findBy(YearEquals{ year });
        break;
    }
    case 3:
    {
        double minVal = readPositiveDouble("Minimum engine volume: ");
        double maxVal = readPositiveDouble("Maximum engine volume: ");
        results = dealership_.findBy(EngineVolumeInRange{ minVal, maxVal });
        break;
    }
    case 4:
    {
        double minVal = readPositiveDouble("Minimum price: ");
        double maxVal = readPositiveDouble("Maximum price: ");
        results = dealership_.findBy(PriceInRange{ minVal, maxVal });
        break;
    }
    default:
        break;
    }

    std::cout << "\nFound " << results.size() << " car(s):\n";
    for (auto it = results.cbegin(); it != results.cend(); ++it)
    {
        std::cout << *it << '\n';
    }
}

void ConsoleUI::run()
{
    while (true)
    {
        showMainMenu();
        int choice = readIntInRange("Choice: ", 0, 6);

        switch (choice)
        {
        case 0:
            std::cout << "Goodbye!\n";
            return;
        case 1:
            handleAdd();
            break;
        case 2:
            handleEdit();
            break;
        case 3:
            handleDelete();
            break;
        case 4:
            handlePrintAll();
            break;
        case 5:
            handleSort();
            break;
        case 6:
            handleSearch();
            break;
        default:
            break;
        }
    }
}
