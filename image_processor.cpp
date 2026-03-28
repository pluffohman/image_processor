#include <exception>
#include <iostream>

#include "controller/controller.h"

int main(int argc, char** argv) {
    try {
        Controller controller;
        controller.Run(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}