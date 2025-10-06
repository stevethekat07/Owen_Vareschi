#include <cmath>
#include <iostream>
#include <vector>

struct Shape {
  virtual ~Shape() = default;

  virtual double area() const = 0;
  virtual double perimeter() const = 0;

  virtual void display_info() const {
    std::cout << "Area: " << area() << ", Perimeter: " << perimeter() << "\n";
  }
};

struct Rectangle : Shape {
  double width, height;

  Rectangle(double w, double h) : width(w), height(h) {}

  double area() const override { return width * height; }

  double perimeter() const override { return 2 * (width + height); }
};

struct Circle : Shape {
  double radius;

  Circle(double r) : radius(r) {}

  double area() const override { return M_PI * radius * radius; }

  double perimeter() const override { return 2 * M_PI * radius; }
};

int main() {
  std::vector<Shape*> shapes;
  shapes.push_back(new Rectangle(4, 5));
  shapes.push_back(new Circle(2));

  for (Shape* s : shapes) {
    s->display_info();
  }

  for (Shape* s : shapes) {
    delete s;
  }

  return 0;
}
