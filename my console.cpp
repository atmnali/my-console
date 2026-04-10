#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <filesystem>

namespace fs = std::filesystem;

/**
 * NEXUS TERMINAL (Single-File C++17)
 * A persistent shell wrapper that executes Windows commands
 * and manages its own environment.
 */

void runCommand(const std::string& cmd) {
    // _popen opens a pipe to the Windows command processor (cmd.exe /c)
    // "r" mode reads the output stream back into our C++ app
    std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd.c_str(), "r"), _pclose);

    if (!pipe) {
        std::cerr << "Process Error: Failed to initialize pipe.\n";
        return;
    }

    std::array<char, 256> buffer;
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        std::cout << buffer.data();
    }
}

int main() {
    std::string input;

    std::cout << "--- NEXUS C++ TERMINAL [Windows Core] ---\n";
    std::cout << "Commands: 'exit', 'clear', or any Windows command (dir, ipconfig, etc.)\n\n";

    while (true) {
        // Dynamic prompt showing the actual current directory
        std::cout << fs::current_path().string() << " > ";
        if (!std::getline(std::cin, input) || input == "exit") break;
        if (input.empty()) continue;

        // 1. Internal Command: Clear
        if (input == "cls" || input == "clear") {
            system("cls");
            continue;
        }

        // 2. Internal Command: Change Directory (cd)
        // Must be handled internally because _popen creates a sub-process
        if (input.substr(0, 3) == "cd ") {
            std::string newPath = input.substr(3);
            try {
                fs::current_path(newPath);
            }
            catch (const std::exception& e) {
                std::cerr << "Directory Error: " << e.what() << "\n";
            }
            continue;
        }

        // 3. Native Windows Commands (dir, tasklist, netstat, etc.)
        runCommand(input);
    }

    return 0;
}
