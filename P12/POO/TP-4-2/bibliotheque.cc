#include "bibliotheque.hh"

std::ostream &operator<<(std::ostream &os, document &d) {
  d.sortie(os);
  return os;
}
std::ostream &operator<<(std::ostream &os, document const &d) {
  d.sortie(os);
  return os;
}
