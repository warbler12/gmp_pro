// FSBB Windows SIL entry point. Program execution starts and ends here.

#include <iostream>
#include <stdlib.h>
#include <gmp_core.hpp>

int main()
{
    std::cout << "FSBB Windows SIL started.\n";

    gmp_base_entry();
}
