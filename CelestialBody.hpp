// Copyright 2025 Marvens Barthelemy

#ifndef _HOME_UBUNTU_PS3B_CELESTIALBODY_HPP_
#define _HOME_UBUNTU_PS3B_CELESTIALBODY_HPP_

#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>

namespace NB {
class CelestialBody : public sf::Drawable {
 public:
  CelestialBody();

  sf::Vector2f position() const { return position_; }
  void position(sf::Vector2f position) { position_ = position; }

  sf::Vector2f velocity() const { return velocity_; }
  void velocity(sf::Vector2f velocity) { velocity_ = velocity; }

  double mass() const { return mass_; }
  void mass(float mass) { mass_ = mass; }

  std::string get_texture_filename() const { return texture_filename_; }
  const sf::Sprite& get_sprite() const;

  void set_acceleration(const sf::Vector2f& acc) { acceleration_ = acc; }
  sf::Vector2f get_acceleration() const { return acceleration_; }

  void update_position(double delta_time);
  void update_velocity(double delta_time);

  friend std::istream& operator>>(std::istream& input,
  CelestialBody& obj);
  friend std::ostream& operator<<(std::ostream& output,
  const CelestialBody& obj);
