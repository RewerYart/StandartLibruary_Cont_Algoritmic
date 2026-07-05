#pragma once

#include <string>

#include "Dealership.h"

class ConsoleUI
{
public:
    explicit ConsoleUI(Dealership& dealership);

    void run();

private:
    void showMainMenu() const;
    void handleAdd();
    void handleEdit();
    void handleDelete();
    void handlePrintAll() const;
    void handleSort();
    void handleSearch();

    static std::string readLine(const std::string& prompt);
    static bool tryParseInt(const std::string& s, int& out);
    static bool tryParseDouble(const std::string& s, double& out);
    static std::string formatDouble(double value);

    static int readInt(const std::string& prompt);
    static int readIntInRange(const std::string& prompt, int minValue, int maxValue);
    static double readPositiveDouble(const std::string& prompt);
    static std::string readNonEmptyLine(const std::string& prompt);

    static std::string readLineOrDefault(const std::string& prompt, const std::string& currentValue);
    static int readIntOrDefaultInRange(const std::string& prompt, int currentValue, int minValue, int maxValue);
    static double readPositiveDoubleOrDefault(const std::string& prompt, double currentValue);

    Dealership& dealership_;
};
