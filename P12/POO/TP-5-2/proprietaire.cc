#include "proprietaire.h"

std::ostream &operator<<(std::ostream &os, proprietaire &p) {
  p.sortie(os);
  return os;
}

// ======== SORTIES =====
void proprietaire::sortie(std::ostream &os) {
  switch (type()) {
  case typeproprietaire::personne:
    os << std::string("Personne ");
    break;
  case typeproprietaire::societe:
    os << std::string("Societe ");
    break;
  case typeproprietaire::couple:
    os << std::string("Couple ");
    break;
  }
  os << std::string("\nAdresse : ") << _adresse << std::string("\nNom : ")
     << _nom;
}

void societe::sortie(std::ostream &os) {
  proprietaire::sortie(os);
  os << std::string("\nGérant : \n");
  _gerant->sortie(os);
}

void personne::sortie(std::ostream &os) {
  proprietaire::sortie(os);
  os << std::string("\nNaiss: ") << _datenaissance;
}

void couple::sortie(std::ostream &os) {
  proprietaire::sortie(os);
  os << std::string("\nCouple : \n");
  _personne1->sortie(os);
  _personne2->sortie(os);
}

// ======== FIN SORTIES =====

std::shared_ptr<proprietaire>
proprietaire::fabriquepersonne(std::string const &nom,
                               std::string const &adresse,
                               std::string const &naissance) {
  return std::shared_ptr<personne>(new personne(nom, adresse, naissance));
}

std::shared_ptr<proprietaire>
proprietaire::fabriquesociete(std::string const &nom,
                              std::string const &adresse,
                              std::shared_ptr<proprietaire> prop) {
  auto gerant = std::dynamic_pointer_cast<personne>(prop);
  if (gerant != nullptr) {
    return std::shared_ptr<societe>(new societe(nom, adresse, gerant));
  } else
    return nullptr;
}

std::shared_ptr<proprietaire>
proprietaire::fabriquecouple(std::shared_ptr<proprietaire> p1,
                             std::shared_ptr<proprietaire> p2) {
  auto cp1 = std::dynamic_pointer_cast<personne>(p1);
  auto cp2 = std::dynamic_pointer_cast<personne>(p2);
  if (cp1 != nullptr && cp2 != nullptr && cp1->adresse() == cp2->adresse()) {
    return std::shared_ptr<couple>(new couple(cp1->adresse(), cp1, cp2));
  } else
    return nullptr;
}
