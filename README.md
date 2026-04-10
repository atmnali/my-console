Nexus Terminal (C++17)
A lightweight, custom-built terminal wrapper for Windows written in C++. This application provides a persistent shell environment that allows you to execute native Windows commands while maintaining session state.
🚀 Features
Native Command Support: Run any Windows command (dir, ipconfig, tasklist, netstat, etc.).
Persistent Directory Management: Unlike standard system() calls, this app tracks and maintains your current directory using std::filesystem.
Integrated Pipe Management: Uses _popen to capture and stream real-time output from the OS.
Built-in Commands: Includes custom logic for cd (Change Directory) and clear/cls.
🛠️ Requirements
OS: Windows 10 or 11
Compiler: MSVC (Visual Studio 2019/2022) or MinGW
Language Standard: C++17 or higher
📥 Installation & Setup
Open Visual Studio.
Create a new Empty Project (C++).
Add a new file named main.cpp and paste the source code.
Critical Step:
Right-click Project > Properties.
Navigate to Configuration Properties > General.
Set C++ Language Standard to ISO C++17 Standard (/std:c++17).
