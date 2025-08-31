#include "Application.h"

int main() {
    try {
        Application test;
        test.run();
    } catch (const std::exception &e) {
        std::cout << std::endl;
        std::cout << e.what() << std::endl;
    }
    return 0;
}