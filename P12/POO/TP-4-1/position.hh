#pragma once
#include <iostream>

using coordonnee = int;

class position {
private:
  coordonnee _x;
  coordonnee _y;

public:
  position(coordonnee x, coordonnee y) : _x(x), _y(y) {};
  position(position const &p) : position(p._x, p._y) {};

  position operator=(position const &p) {
    if (this != &p) {
      _x = p._x;
      _y = p._y;
    }
    return *this;
  }

  bool operator==(position const &p) const { return p._x == _x && p._y == _y; }
  bool operator!=(position const &p) const { return p._x != _x || p._y != _y; }

  coordonnee x() const { return _x; }
  coordonnee y() const { return _y; }
  void setx(coordonnee x) { _x = x; }
  void sety(coordonnee y) { _y = y; }
  bool estvalide() const { return _x >= 0 && _x < 8 && _y >= 0 && _y < 8; }
};
std::ostream &operator<<(std::ostream &os, position const &p);
