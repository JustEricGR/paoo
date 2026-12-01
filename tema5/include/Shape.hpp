#include <iostream>
#include <string>

namespace forme {

// Interfata: are doar functii pur virtuale
class IPrintable {
    public:
    virtual void print() const = 0;
    virtual ~IPrintable() {}
};

// Clasa abstracta: area() e pur virtuala, name() e doar virtuala
class Shape : public IPrintable {
    public:
    virtual double area() const = 0;//functie pur virtuala
    virtual std::string name() const;//functie virtuala
    void print() const override;
    virtual ~Shape();
};

class Circle : public Shape {
    private:
    double m_radius;

    public:
    Circle(double radius);
    double area() const override;
    std::string name() const override;
    ~Circle();
};

class Rectangle : public Shape {
    private:
    double m_width;
    double m_height;

    public:
    Rectangle(double width, double height);
    double area() const override;
    std::string name() const override;
    ~Rectangle();
};

}
