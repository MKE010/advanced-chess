#include "../views/MenuSystem.h"
#include <iostream>

int main() {
    try {
        MenuSystem menu;
        menu.run();
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}