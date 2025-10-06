#include <iostream>

struct Animal {
  virtual ~Animal() = default;
  virtual void make_sound() const {
    std::cout << "Some generic animal sound\n";
  }
};

struct Dog : Animal {
  void make_sound() const override { std::cout << "Woof!\n"; }
};

struct Cat : Animal {
  void make_sound() const override { std::cout << "Meow!\n"; }
};

int main() {
  Animal* zoo[3] = {new Dog(), new Animal(), new Cat()};

  for (int i = 0; i < 3; ++i) {
    zoo[i]->make_sound();
  }

  for (int i = 0; i < 3; ++i) {
    delete zoo[i];
  }

  return 0;
}
