#include "driver.hpp"

#include <cstdio>
#include <exception>
#include <iostream>

int main(int argc, char** argv)
{
    try {
        Driver drv;

        if (argc > 1) {
            drv.open_file(argv[1]);
        }

        const int result = drv.parse_next();
        drv.close_file();

        if (result != 0 || drv.has_error) return 1;

        if (drv.root) {
            drv.root->print(std::cout);
        }
        return 0;
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
