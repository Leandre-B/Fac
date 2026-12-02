#include "position.hh"

std::ostream &operator<<(std::ostream &os, position const &p) {
  os << "(" << p.x() << "," << p.y() << ")";
  return os;
}
