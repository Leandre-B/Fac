#include "banque.h"
#include <iostream>

int main() {
  banque b;
  b.ajouterproprietaire(
      proprietaire::fabriquepersonne("Jean", "Angers", "1992"));
  b.ajouterproprietaire(
      proprietaire::fabriquepersonne("Joël", "Angers", "1990"));
  b.ajouterproprietaire(proprietaire::fabriquesociete(
      "SUPERSOC", "Cholet", b.chercheproprietaire("Jean")));
  b.ajouterproprietaire(proprietaire::fabriquecouple(
      b.chercheproprietaire("Jean"), b.chercheproprietaire("Joël")));
  b.ajoutercompte(std::shared_ptr<comptecourant>(
      new comptecourant(b.chercheproprietaire("Jean"), 540.1)));
  b.ajoutercompte(
      std::shared_ptr<ldd>(new ldd(b.chercheproprietaire("Joël"), 500.1)));

  b.ajoutercompte(std::shared_ptr<lep>(
      new lep(b.chercheproprietaire("Jean Joël"), 9000.1)));

  std::cout << *b.chercheproprietaire("Jean") << "\n";
  b.appliquerinterets();

  return 0;
}
