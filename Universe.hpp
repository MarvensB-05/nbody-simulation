// Copyright 2025 Marvens Barthelemy

#ifndef  _HOME_UBUNTU_PS3B_UNIVERSE_HPP_
#define  _HOME_UBUNTU_PS3B_UNIVERSE_HPP_

#include <vector>
#include <string>
#include <memory>
#include <SFML/Graphics.hpp>
#include "CelestialBody.hpp"

namespace NB {

class Universe : public sf::Drawable {
 public:
    static constexpr double G = 6.67430e-11;
    Universe();
    explicit Universe(const std::string& filename);

    void step(double seconds);

    std::shared_ptr<CelestialBody>& get_body(size_t index) {
        if (index < celestial_bodies_.size()) {
            return celestial_bodies_[index];
        }
        throw std::out_of_range("Index out of range");
    }

    const std::shared_ptr<CelestialBody>& get_body(size_t index) const {
        if (index < celestial_bodies_.size()) {
            return celestial_bodies_[index];
        }
        throw std::out_of_range("Index out of range");
    }

    size_t get_body_count() const {
        return celestial_bodies_.size();
    }

    void add_body(std::shared_ptr<CelestialBody> body) {
        celestial_bodies_.push_back(body);
    }
    friend std::istream& operator>>(std::istream& input, Universe& universe);
    friend std::ostream& operator<<(std::ostream& output,
    const Universe& universe);

 private:
    sf::Vector2f calculate_force(const std::shared_ptr<CelestialBody>& body1,
    const std::shared_ptr<CelestialBody>& body2)
    const;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::vector<std::shared_ptr<CelestialBody>> celestial_bodies_;
    double universe_radius_;
};

}  // namespace NB

#endif  // _HOME_UBUNTU_PS3B_UNIVERSE_HPP_
