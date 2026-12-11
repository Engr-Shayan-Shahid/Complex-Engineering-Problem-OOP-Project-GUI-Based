# Smart Building Energy Management System

An object-oriented C++17 simulation of a building's electricity use. A building has rooms, rooms have devices (lights, fans, air conditioners, heaters), and the program calculates power, energy and cost, checks room comfort, and optimizes consumption. It comes with a console menu and an animated SFML graphical app.

## Features
- Device hierarchy with inheritance and polymorphism (`ElectricalDevice` and four derived classes)
- Power, energy (kWh) and cost calculation per device, room and building
- Comfort-range check for every room
- Priority-based optimization: lights and fans are lowered to saving levels, AC and heaters stay manual
- Baseline vs optimized comparison (4.68 % saving on the sample building)
- Save, load and export through text files, with validation of every record
- Input validation and exception handling, with no STL containers (raw arrays and `new`/`delete[]`)
- SFML 3.0.2 GUI: 2560x1440 scaled window, dark and light blue-white themes, animated buttons, charts and devices

## Build
Console:
    g++ -std=c++17 main.cpp room.cpp Building.cpp -o main.exe

GUI (needs SFML 3.0.2):
    g++ -std=c++17 gui_main.cpp room.cpp Building.cpp -o gui_app.exe -lsfml-graphics -lsfml-window -lsfml-system

Run from the folder that contains `building.txt` and `devices.txt`.

## Tech
C++17, SFML 3.0.2

## Course
OOP CEP (CL1004/CS1004), FAST NUCES Islamabad, Fall 2026
