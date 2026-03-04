//
// Calculate the date of Easter Sunday.
//
// (c) Dave Gorst 2026
//
// Formula from
//  Calendrical Calculations (Millenium edition) paga 121
//  ISBN 0 521 77752 6
//
// "Epact" means the number of days a solar year exceeds a lunar year.
// Easter Sunday falls on the first Sunday after the Paschal moon (https://en.wikipedia.org/wiki/Ecclesiastical_full_moon)
// Note : This uses C++20 std::chrono so may not work with older compilers.

#include <iostream>
#include <chrono>

using namespace std::chrono;

static int get_adjusted_epact (const int shifted_epact, const int gregorian_year)
{
    return ((shifted_epact==0) || ((shifted_epact == 1) && ((gregorian_year % 19) < 10))) ? shifted_epact + 1 : shifted_epact;
}

static sys_days get_paschal_moon (const int gregorian_year)
{
    const int century = (gregorian_year / 100) + 1;
    const int shifted_epact = ((14 + 11 * (gregorian_year % 19)) - abs ((3 * century) / 4) + abs ((5 + 8 * century) / 25)) % 30;
    sys_days result { year{gregorian_year}/April/19 };

    result -= days {get_adjusted_epact(shifted_epact, gregorian_year)};

    return result;
}

static sys_days get_easter_sunday (const int gregorian_year)
{
    sys_days result = get_paschal_moon (gregorian_year);

    std::cout << "Paschal moon in " << gregorian_year << " will be on " << result << std::endl;

    while (result != Sunday) result += days {1};

    return result;
}

int main()
{
    sys_days result;

    for (int year = 1999; year < 2040; year++)
    {
        result = get_easter_sunday (year);

        std::cout << "Easter sunday in " << year << " will be on " << result << std::endl;
    }

    return 0;
}
