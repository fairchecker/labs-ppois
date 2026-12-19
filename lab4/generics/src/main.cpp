#include <iostream>

#include "generics/console_app.hpp"

int main() {
    return generics::ConsoleApp{}.Run(std::cin, std::cout);
}
