// Copyright 2025 Marvens Barthelemy

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "Universe.hpp"
#include <SFML/Graphics.hpp>

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) {
            std::cerr << "Usage: " << argv[0] << " <T> <dt>" << std::endl;
            return 1;
        }

        double total_time;
        double time_step;

        try {
            total_time = std::stod(argv[1]);
            time_step = std::stod(argv[2]);

            if (total_time < 0 || time_step <= 0) {
                throw std::invalid_argument("Time values must be positive");
            }
        } catch (const std::exception& e) {
        std::cerr << "Error parsing time arguments: "
        << e.what() << std::endl;
        std::cerr << "Both <T> and <dt> must be valid positive numbers"
        << std::endl;
        return 1;
        }

    sf::RenderWindow simulation_window(sf::VideoMode(800, 600),
    "N-Body Simulation");
    NB::Universe universe;

        if (!(std::cin >> universe)) {
            std::cerr << "Error reading universe data from standard input"
            << std::endl;
            return 1;
        }

        double elapsed_time = 0.0;

        sf::Font font;
        bool font_loaded = false;
        if (font.loadFromFile
        ("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        font_loaded = true;
        } else if (font.loadFromFile
        ("/usr/share/fonts/liberation/LiberationSans-Regular.ttf")) {
        font_loaded = true;
        } else if (font.loadFromFile("arial.ttf")) {
        font_loaded = true;
        } else {
        std::cerr << "Warning: Could not load any font for time display"
        << std::endl;
        }

        sf::Text time_text;
        if (font_loaded) {
            time_text.setFont(font);
            time_text.setCharacterSize(20);
            time_text.setFillColor(sf::Color::White);
            time_text.setPosition(10, 10);
        }

        sf::Clock clock;
        while (simulation_window.isOpen() && elapsed_time < total_time) {
            sf::Event event;
            while (simulation_window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    simulation_window.close();
                }
            }

            universe.step(time_step);
            elapsed_time += time_step;

            if (font_loaded) {
            time_text.setString("Time: " + std::to_string(elapsed_time) + " s");
            }

            simulation_window.clear(sf::Color::Black);
            simulation_window.draw(universe);

            if (font_loaded) {
                simulation_window.draw(time_text);
            }

            simulation_window.display();
        }

        std::cout << universe;

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown error occurred" << std::endl;
        return 1;
    }
}
