#include "entite.hh"
#include "iostream"

identifiant entite::_identifiant_cpt = 0;

std::ostream &operator<<(std::ostream &os, entite const &e) {
  e.sortie(os);
  return os;
}
