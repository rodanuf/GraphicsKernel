#include "Application.hpp"

#include <iostream>
#include <exception>
#include <cstdlib>

int main()
{
    try
    {
        Application app;
        app.Run();

        return EXIT_SUCCESS;
    }
    catch (const std::exception &e)
    {
        std::cerr << "[Fatal error] "
                    << e.what()
                    << std::endl;

        return EXIT_FAILURE;
    }
    return 0;
}