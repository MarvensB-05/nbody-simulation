// Copyright 2025 Marvens Barthelemy

#define BOOST_TEST_MODULE NBodySimulationTest

#include <iostream>
#include <sstream>
#include <memory>
#include <cmath>
#include <boost/test/included/unit_test.hpp>
#include "CelestialBody.hpp"
#include "Universe.hpp"

using NB::CelestialBody;
using NB::Universe;

BOOST_AUTO_TEST_CASE(test_formatting) {
    std::stringstream input_stream;
    input_stream
    << "1.3960e+11 0.0000e+00 0.0000e+00 2.9800e+04 5.9740e+24 earth.gif";

    CelestialBody body;
    input_stream >> body;

    std::stringstream output_stream;
    output_stream << body;

    std::string output_result = "1.396e+11 0 0 29800 5.974e+24 earth.gif";

    BOOST_CHECK_EQUAL(output_stream.str(), output_result);
}

BOOST_AUTO_TEST_CASE(test_no_acceleration) {
    std::shared_ptr<CelestialBody> body1 = std::make_shared<CelestialBody>();
    std::shared_ptr<CelestialBody> body2 = std::make_shared<CelestialBody>();

    body1->position(sf::Vector2f(0.0f, 0.0f));
    body1->velocity(sf::Vector2f(0.0f, 0.0f));
    body2->position(sf::Vector2f(1.0e11f, 0.0f));
    body2->velocity(sf::Vector2f(0.0f, 0.0f));
    body2->mass(0.0f);

    Universe universe;
    universe.add_body(body1);
    universe.add_body(body2);

    double time_step = 86400.0;
    universe.step(time_step);

    auto updated_body2 = universe.get_body(1);
    BOOST_CHECK_CLOSE(updated_body2->position().x, 1.0e11f, 0.001);
    BOOST_CHECK_CLOSE(updated_body2->position().y, 0.0f, 0.001);
    BOOST_CHECK_CLOSE(updated_body2->velocity().x, 0.0f, 0.001);
    BOOST_CHECK_CLOSE(updated_body2->velocity().y, 0.0f, 0.001);
}

BOOST_AUTO_TEST_CASE(test_antigrav) {
    std::shared_ptr<CelestialBody> body1 = std::make_shared<CelestialBody>();
    std::shared_ptr<CelestialBody> body2 = std::make_shared<CelestialBody>();

    body1->position(sf::Vector2f(0.0f, 0.0f));
    body1->velocity(sf::Vector2f(0.0f, 0.0f));
    body1->mass(1.989e30f);

    body2->position(sf::Vector2f(1.0e11f, 0.0f));
    body2->velocity(sf::Vector2f(0.0f, 0.0f));
    body2->mass(-5.97e24f);

    Universe universe;
    universe.add_body(body1);
    universe.add_body(body2);

    double G = 6.67430e-11;
    double dx = body2->position().x - body1->position().x;
    double dy = body2->position().y - body1->position().y;
    double distance = std::sqrt(dx * dx + dy * dy);

    double mass_product = body1->mass() * body2->mass();
    double force_magnitude = G * std::abs(mass_product) / (distance * distance);

    double fx = (mass_product < 0 ? 1 : -1) * force_magnitude * dx / distance;
    double fy = (mass_product < 0 ? 1 : -1) * force_magnitude * dy / distance;

    double ax = fx / std::abs(body2->mass());
    double ay = fy / std::abs(body2->mass());

    double time_step = 86400.0;
    sf::Vector2f new_vel = body2->velocity();
    new_vel.x += ax * time_step;
    new_vel.y += ay * time_step;
    body2->velocity(new_vel);

    sf::Vector2f new_pos = body2->position();
    new_pos.x += new_vel.x * time_step;
    new_pos.y += new_vel.y * time_step;
    body2->position(new_pos);

    BOOST_CHECK_GT(new_pos.x, 1.0e11f);

    BOOST_CHECK_GT(new_vel.x, 0.0f);

    universe.step(time_step);

    auto updated_body2 = universe.get_body(1);

    std::cout << "Antigrav test:" << std::endl;
    std::cout << "Manual velocity: "
    << new_vel.x << ", " << new_vel.y << std::endl;
    std::cout << "Simulation velocity: " << updated_body2->velocity().x << ", "
    << updated_body2->velocity().y << std::endl;

    BOOST_CHECK_GT(updated_body2->velocity().x, 0.0f);
}

BOOST_AUTO_TEST_CASE(test_inverted) {
    std::shared_ptr<CelestialBody> body1 = std::make_shared<CelestialBody>();
    std::shared_ptr<CelestialBody> body2 = std::make_shared<CelestialBody>();

    body1->position(sf::Vector2f(0.0f, 0.0f));
    body1->velocity(sf::Vector2f(0.0f, 0.0f));
    body1->mass(-1.989e30f);

    body2->position(sf::Vector2f(1.0e11f, 0.0f));
    body2->velocity(sf::Vector2f(0.0f, 0.0f));
    body2->mass(5.97e24f);

    sf::Vector2f initial_pos = body2->position();

    double time_step = 86400.0 * 10;

    body2->velocity(sf::Vector2f(0.0f, 1000.0f));

    Universe universe;
    universe.add_body(body1);
    universe.add_body(body2);

    universe.step(time_step);

    auto updated_body2 = universe.get_body(1);

    std::cout << "Inverted gravity test:"
    << std::endl;
    std::cout << "Initial position: "
    << initial_pos.x << ", " << initial_pos.y << std::endl;
    std::cout << "Updated position: " << updated_body2->position().x << ", "
              << updated_body2->position().y << std::endl;
    std::cout << "Initial velocity: 0, 1000" << std::endl;
    std::cout << "Updated velocity: " << updated_body2->velocity().x << ", "
              << updated_body2->velocity().y << std::endl;
    BOOST_CHECK_GT(updated_body2->velocity().x,
    0.0f);
    double initial_distance = std::sqrt(
    initial_pos.x * initial_pos.x + initial_pos.y * initial_pos.y);
    double final_distance = std::sqrt(
        updated_body2->position().x * updated_body2->position().x +
        updated_body2->position().y * updated_body2->position().y);
    BOOST_CHECK_GT(final_distance, initial_distance);
}

BOOST_AUTO_TEST_CASE(test_fixed_deltas) {
    std::shared_ptr<CelestialBody> body1 = std::make_shared<CelestialBody>();
    std::shared_ptr<CelestialBody> body2 = std::make_shared<CelestialBody>();

    body1->position(sf::Vector2f(0.0f, 0.0f));
    body1->velocity(sf::Vector2f(0.0f, 0.0f));
    body1->mass(1.989e30f);

    body2->position(sf::Vector2f(1.496e11f, 0.0f));
    body2->velocity(sf::Vector2f(0.0f, 2.98e4f));
    body2->mass(5.972e24f);

    Universe universe;
    universe.add_body(body1);
    universe.add_body(body2);

    double time_step = 3600.0;
    universe.step(time_step);

    auto updated_body2 = universe.get_body(1);

    float expected_y = 2.98e4f * 3600.0f;

    BOOST_CHECK_CLOSE(updated_body2->position().y, expected_y, 10.0);

    BOOST_CHECK_NE(updated_body2->position().x, 1.496e11f);
}

BOOST_AUTO_TEST_CASE(test_leapfrog) {
    std::stringstream ss;

    ss << "2 3.0e+11\n";
    ss << "0.0 0.0 0.0 0.0 1.989e30 sun.gif\n";
    ss << "1.496e11 0.0 0.0 2.98e4 5.972e24 earth.gif\n";

    Universe universe;
    ss >> universe;

    auto calc_energy = [](const Universe& universe) -> double {
        const double G = 6.67e-11;
        double total_energy = 0.0;

        for (size_t i = 0; i < universe.get_body_count(); i++) {
            auto body = universe.get_body(i);
            sf::Vector2f vel = body->velocity();
            double v_squared = vel.x * vel.x + vel.y * vel.y;
            double kinetic = 0.5 * body->mass() * v_squared;
            total_energy += kinetic;
        }

        for (size_t i = 0; i < universe.get_body_count(); i++) {
            for (size_t j = i + 1; j < universe.get_body_count(); j++) {
                auto body1 = universe.get_body(i);
                auto body2 = universe.get_body(j);

                sf::Vector2f pos1 = body1->position();
                sf::Vector2f pos2 = body2->position();

                double dx = pos2.x - pos1.x;
                double dy = pos2.y - pos1.y;
                double r = std::sqrt(dx*dx + dy*dy);

                if (r > 1e-10) {
                    double potential = -G * body1->mass() * body2->mass() / r;
                    total_energy += potential;
                }
            }
        }

        return total_energy;
    };

    double initial_energy = calc_energy(universe);
    BOOST_REQUIRE(std::abs(initial_energy) > 1e-10);

    double time_step = 3600.0;
    for (int i = 0; i < 24; i++) {
        universe.step(time_step);
    }

    double final_energy = calc_energy(universe);

    BOOST_REQUIRE(!std::isnan(initial_energy));
    BOOST_REQUIRE(!std::isnan(final_energy));
    BOOST_REQUIRE(!std::isinf(initial_energy));
    BOOST_REQUIRE(!std::isinf(final_energy));

    double energy_ratio = final_energy / initial_energy;
    BOOST_CHECK_CLOSE(energy_ratio, 1.0, 5.0);

    std::cout << "Initial energy: " << initial_energy << std::endl;
    std::cout << "Final energy: " << final_energy << std::endl;
    std::cout << "Ratio: " << energy_ratio << std::endl;
}  // namespace NB
