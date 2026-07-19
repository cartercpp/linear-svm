#include <iostream>
#include <string>
#include <format>
#include <random>
#include <utility>
#include <vector>
#include "vec2d.h"

int main()
{
    constexpr int rows = 80,
                  columns = 120,
                  pointCount = (rows * columns) / 10;

    constexpr double minACT = 18,
                     maxACT = 36,
                     ACTThreshold = 30,
                     minSAT = 800,
                     maxSAT = 1600,
                     SATThreshold = 1300;

    std::random_device rd;
    std::uniform_real_distribution<double> ACTDist(minACT, maxACT),
                                           SATDist(minSAT, maxSAT);
    std::array<std::pair<double, double>, pointCount> points{};
    for (auto& [ACTRef, SATRef] : points)
    {
        ACTRef = ACTDist(rd);
        SATRef = SATDist(rd);
    }

    constexpr double C = pointCount;
    double learningRate = 0.01;

    std::pair<double, double> weight(0, 0);
    double bias = 0;

    for (int epoch = 0; epoch < 100'000; ++epoch)
    {
        std::pair<double, double> weightForce(0, 0);
        double biasForce = 0;

        for (const auto [ACT, SAT] : points)
        {
            const bool isGood = (ACT >= ACTThreshold) && (SAT >= SATThreshold);

            const double regularizedACT = (ACT - minACT) / (maxACT - minACT),
                         regularizedSAT = (SAT - minSAT) / (maxSAT - minSAT),
                         y = isGood ? 1 : -1;

            const std::pair<double, double> regularizedPoint{regularizedACT, regularizedSAT};

            if (const double functionalMargin = y * (weight * regularizedPoint + bias); functionalMargin < 1)
            {
                weightForce += -C * y * regularizedPoint / pointCount;
                biasForce += -C * y / pointCount;
            }
        }

        weightForce += weight;
        weight -= learningRate * weightForce;
        bias -= learningRate * biasForce;
        learningRate *= 0.9999;
    }

    std::vector<std::string> grid(rows, std::string(columns, ' '));
    for (const auto [ACT, SAT] : points)
    {
        const int column = static_cast<int>((ACT - minACT) / (maxACT - minACT) * (columns - 1));
        const int row = rows - 1 - static_cast<int>((SAT - minSAT) / (maxSAT - minSAT) * (rows - 1));
        grid[row][column] = 'o';
    }

    auto moveCursor = [](int row, int column)
    {
        std::cout << std::format("\033[{};{}H", row + 1, column + 1);
    };

    auto changeColor = [](int red, int green, int blue)
    {
        std::cout << std::format("\033[38;2;{};{};{}m", red, green, blue);
    };

    std::cout << "\033[?25l";
    std::cout << "\033[2J";

    moveCursor(0, 0);
    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            const double regularizedACT = (column + 0.0) / (columns - 1),
                         regularizedSAT = (rows - 1 - row + 0.0) / (rows - 1);

            const std::pair<double, double> regularizedPoint{regularizedACT, regularizedSAT};

            if (weight * regularizedPoint + bias > 0)
                changeColor(0, 255, 255);
            else
                changeColor(255, 0, 0);

            std::cout << grid[row][column];
        }
        std::cout << '\n';
    }

    std::cout << "\033[0m";
    std::cout << "\033[?25h";
}