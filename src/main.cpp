#include <iostream>
#include <string>
#include "../include/ConsoleApp.hpp"
#include "../include/Exceptions.hpp"
#include "../include/SimulatorApp.hpp"

int main(int argc, char* argv[]) {
    try {
        // If the user passed --cli or -c, run terminal mode
        if (argc > 1 && (std::string(argv[1]) == "--cli" || std::string(argv[1]) == "-c")) {
            ConsoleApp console;
            return console.run();
        }

        // Default: launch the full 3D interactive Raylib application
        SimulatorApp app;
        app.run();
        return 0;
    } catch (const CubeException& e) {
        std::cerr << "Cube error: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << "\n";
        return 2;
    }
}
