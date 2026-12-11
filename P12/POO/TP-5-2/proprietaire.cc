#include "proprietaire.h"

std::ostream &operator<<(std::ostream &os, proprietaire &p) {
  p.sortie(os);
  return os;
}
