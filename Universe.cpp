// Copyright 2025 Marvens Barthelemy

#include "Universe.hpp"
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <cmath>
#include <memory>

namespace NB {

Universe::Universe() : universe_radius_(0) {}

Universe::Universe(const std::string& filename) {
    std::ifstream input_file(filename);
    if (input_file) {
        size_t body_count;
        input_file >> body_count >> universe_radius_;
        std::cout << "Assembled " << body_count <<
        " Celestial bodies; radius of the universe = "
        << universe_radius_ << std::endl;

        celestial_bodies_.resize(body_count);
        for (size_t i = 0; i < body_count; ++i) {
            celestial_bodies_[i] = std::make_shared<CelestialBody>();
            input_file >> *celestial_bodies_[i];
            std::cout << "Assembled body at (" <<
            celestial_bodies_[i]->position().x << ", "
                      << celestial_bodies_[i]->position().y << ")" << std::endl;
        }
    } else {
        std::cerr << "Failed to access file: " << filename << std::endl;
    }
}

std::istream& operator>>(std::istream& input, Universe& universe) {
    size_t body_count;
    input >> body_count >> universe.universe_radius_;

    universe.celestial_bodies_.resize(body_count);
    for (size_t i = 0; i < body_count; ++i) {
        universe.celestial_bodies_[i] = std::make_shared<CelestialBody>();
        input >> *universe.celestial_bodies_[i];
    }
    return input;
}

std::ostream& operator<<(std::ostream& output, const Universe& universe) {
    output << universe.celestial_bodies_.size()
    << " " << universe.universe_radius_ << "\n";
    for (const auto& body : universe.celestial_bodies_) {
        output << *body << "\n";
    }
    return output;
}

sf::Vector2f Universe::calculate_force
(const std::shared_ptr<CelestialBody>& body1,
const std::shared_ptr<CelestialBody>& body2) const {
    double dx = static_cast<double>(body2->position().x - body1->position().x);
    double dy = static_cast<double>(body2->position().y - body1->position().y);

    double distance = std::sqrt(dx * dx + dy * dy);
    if (distance < 1e-10) {
        return sf::Vector2f(0.0f, 0.0f);
    }

    double mass_product = body1->mass() * body2->mass();
    double force_magnitude = G * std::abs(mass_product) / (distance * distance);

    double force_x = force_magnitude * (dx / distance);
    double force_y = force_magnitude * (dy / distance);

    if (mass_product < 0) {
        force_x = -force_x;
        force_y = -force_y;
    }

    return sf::Vector2f(static_cast<float>(force_x),
    static_cast<float>(force_y));
}

void Universe::step(double seconds) {
    if (celestial_bodies_.empty()) {
        return;
    }

    // Step 1: Calculate net forces and accelerations for each body
    for (const auto& body : celestial_bodies_) {
        sf::Vector2f net_force(0.0f, 0.0f);

        for (const auto& other_body : celestial_bodies_) {
            if (body != other_body) {
                sf::Vector2f force = calculate_force(body, other_body);
                net_force.x += force.x;
                net_force.y += force.y;
            }
        }

        float mass = body->mass();
        if (std::abs(mass) > 1e-10) {  // Avoid division by zero
            sf::Vector2f acceleration(net_force.x / std::abs(mass),
            net_force.y / std::abs(mass));
            body->set_acceleration(acceleration);
        } else {
            body->set_acceleration({0.0f, 0.0f});
        }
    }

    // Step 2: Update velocities using the calculated accelerations
    for (const auto& body : celestial_bodies_) {
        body->update_velocity(seconds);
    }

    // Step 3: Update positions using the updated velocities
    for (const auto& body : celestial_bodies_) {
        body->update_position(seconds);
    }
}

void Universe::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (universe_radius_ <= 0) {
        return;
    }

    sf::Vector2u window_size = target.getSize();
    float center_x = static_cast<float>(window_size.x / 2.0);
    float center_y = static_cast<float>(window_size.y / 2.0);

    float scale = static_cast<float>(window_size.x / 2.0 / universe_radius_);

    for (const auto& body : celestial_bodies_) {
        if (!body) continue;

        sf::Vector2f pos = body->position();

        float screen_x = center_x + (pos.x * scale);
        float screen_y = center_y + (pos.y * scale);

        sf::Sprite sprite = body->get_sprite();
        sprite.setPosition(screen_x, screen_y);

        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

        target.draw(sprite, states);
    }
}

}  // namespace NB
