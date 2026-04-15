# 🌌 N-Body Simulation

## 🚀 Project Overview

A high-performance physics simulation that models the gravitational interactions between multiple celestial bodies using the N-body problem. The system computes real-time orbital motion using Newtonian mechanics and numerical integration techniques.

The project emphasizes efficient computation, object-oriented design, and modular C++ architecture, with optional visualization using SFML.

---

## 🎯 Key Highlights

- Built a scalable physics engine simulating multi-body gravitational systems  
- Implemented numerical integration to approximate continuous motion over time  
- Designed modular C++ architecture using separate classes for Universe and Celestial Bodies  
- Integrated SFML for real-time visualization of orbital paths  
- Managed dependencies and build system using Makefiles  

---

## 🧠 Technical Concepts Demonstrated

- Newton’s Law of Universal Gravitation  
- Vector-based physics simulation  
- Discrete time-step numerical integration  
- Object-Oriented Programming in C++  
- Memory management and performance optimization  
- Build automation using Makefiles  

---

## ⚙️ Engineering Practices

- Modular design with separation of concerns (Universe vs CelestialBody)  
- Scalable architecture allowing easy addition of new bodies  
- Efficient iterative computation per simulation frame  
- Automated build system using GNU Make  
- External library integration (SFML, Boost)  

---

## 🛠️ Tech Stack

- C++20  
- SFML (Graphics, Windowing, System, Audio)  
- Boost Unit Testing Framework  
- GNU Make  
- Linux Development Environment  

---

## 📂 Project Structure

```plaintext id="proj-structure"
main.cpp
Universe.cpp / Universe.hpp
CelestialBody.cpp / CelestialBody.hpp
Makefile
test.cpp
