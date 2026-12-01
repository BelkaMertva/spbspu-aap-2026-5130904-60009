#include <iostream> 
#include <limits>
namespace vezovsky {

constexpr int success = 0;
constexpr int error = 1;
constexpr int few = 2;

int count() {
    int current = 0;
    int prev = 0;
    int prevprev = 0;

    int count = 0;
    int sum = 0;
    int increase = 0;

    while (std::cin >> current && current != 0) {

        if (count == std::numeric_limits< int >::max()) {
            std::cerr << "Count overflow.\n";
            return error;
        }

        ++count;

        bool sum_fits = true;

        if (prev > 0 &&
            prevprev > std::numeric_limits< int >::max() - prev) {
            sum_fits = false;
        }

        if (prev < 0 &&
            prevprev < std::numeric_limits< int >::min() - prev) {
            sum_fits = false;
        }

        if (count >= 3 && sum_fits &&
            prevprev + prev == current) {

            if (sum == std::numeric_limits< int >::max()) {
                std::cerr << "Sum overflow.\n";
                return error;
            }

            ++sum;
        }

        if (count >= 2 && current > prev) {

            if (increase == std::numeric_limits< int >::max()) {
                std::cerr << "Increase overflow.\n";
                return error;
            }

            ++increase;
        }

        prevprev = prev;
        prev = current;
    }

    if (std::cin.fail() && !std::cin.eof()) {
        std::cerr << "Input error.\n";
        return error;
    }

    if (count < 3) {
        std::cerr << "Not enough data.\n";
        return few;
    }

    std::cout << sum << '\n';
    std::cout << increase << '\n';

    return success;
}
}
int main() 
{ 
  return vezovsky::count(); 
}
