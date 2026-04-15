// Copyright 2025 Marvens Barthelemy

#include "CelestialBody.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <SFML/Graphics.hpp>

namespace NB {

CelestialBody::CelestialBody() :
position_({0.0f, 0.0f}), velocity_({0.0f, 0.0f}),
acceleration_({0.0f, 0.0f}), mass_(0.0f) {}

void CelestialBody::draw(sf::RenderTarget& target,
sf::RenderStates states) const {
    if (texture_asset_.getSize().x > 0 && texture_asset_.getSize().y > 0) {
        target.draw(sprite_, states);
    } else {
        sf::CircleShape default_shape(10.0f);
        default_shape.setPosition(position_);
        default_shape.setOrigin(10.0f, 10.0f);
        default_shape.setFillColor(sf::Color::Red);
        target.draw(default_shape, states);
    }
}

void CelestialBody::update_position(double delta_time) {
    sf::Vector2f new_pos;
    new_pos.x = position_.x + velocity_.x * static_cast<float>(delta_time);
    new_pos.y = position_.y + velocity_.y * static_cast<float>(delta_time);
    position(new_pos);
}

void CelestialBody::update_velocity(double delta_time) {
    sf::Vector2f new_vel;
    new_vel.x = velocity_.x + acceleration_.x * static_cast<float>(delta_time);
    new_vel.y = velocity_.y + acceleration_.y * static_cast<float>(delta_time);
    velocity(new_vel);
}

std::istream& operator>>(std::istream& input, CelestialBody& obj) {
    float x_pos, y_pos, x_vel, y_vel, mass_val;
    std::string texture_name;

    input >> x_pos >> y_pos >> x_vel >> y_vel >> mass_val >> texture_name;
    obj.position({x_pos, y_pos});
    obj.velocity({x_vel, y_vel});
    obj.mass(mass_val);

    obj.texture_filename_ = texture_name;

    std::string full_path = "nbody/nbody/" + texture_name;

    bool loaded = false;

    if (obj.texture_asset_.loadFromFile(full_path)) {
        loaded = true;
    } else if (obj.texture_asset_.loadFromFile(texture_name)) {
        loaded = true;
    } else if (obj.texture_asset_.loadFromFile("images/" + texture_name)) {
        loaded = true;
    }

    if (!loaded) {
        std::cerr << "Unable to access texture: " << texture_name << std::endl;
        sf::Image img;
        img.create(1, 1, sf::Color::White);
        obj.texture_asset_.loadFromImage(img);
    }

    obj.sprite_.setTexture(obj.texture_asset_);
    obj.sprite_.setPosition(x_pos, y_pos);

    sf::FloatRect bounds = obj.sprite_.getLocalBounds();
    obj.sprite_.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);

    return input;
}

std::ostream& operator<<(std::ostream& output,
const CelestialBody& obj) {
    output << std::scientific << std::setprecision(3)
    << obj.position().x << " ";
    if (obj.position().y == 0.0f) {
        output << "0 ";
    } else {
        output << std::scientific << std::setprecision(3)
        << obj.position().y << " ";
    }
    if (obj.velocity().x == 0.0f) {
        output << "0 ";
    } else {
        output << std::fixed << std::setprecision(0) << obj.velocity().x << " ";
    }

    output << std::fixed << std::setprecision(0) << obj.velocity().y << " ";

    output << std::scientific << std::setprecision(3) << obj.mass() << " ";

    output << obj.get_texture_filename();

    return output;
}

const sf::Sprite& CelestialBody::get_sprite() const {
    return sprite_;
}

}  // namespace NB
