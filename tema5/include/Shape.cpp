#include "Shape.hpp"

namespace forme {

std::string Shape::name() const {
    return "Forma";
}

void Shape::print() const {
    std::cout << name() << " cu aria " << area() << "\n";
}

Shape::~Shape() {
    std::cout << "[Destructor] Shape\n";
}

Circle::Circle(double radius) : m_radius(radius) {}

double Circle::area() const {
    return 3.14159 * m_radius * m_radius;
}

std::string Circle::name() const {
    return "Cerc";
}

Circle::~Circle() {
    std::cout << "[Destructor] Circle\n";
}

Rectangle::Rectangle(double width, double height) : m_width(width), m_height(height) {}

double Rectangle::area() const {
    return m_width * m_height;
}

std::string Rectangle::name() const {
    return "Dreptunghi";
}

Rectangle::~Rectangle() {
    std::cout << "[Destructor] Rectangle\n";
}

}
