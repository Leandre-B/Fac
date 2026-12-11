#include "proprietaire.h"
#include <iostream>
#include <vector>

int main() {
  std::vector<std::shared_ptr<proprietaire>> proprios;
  proprios.push_back(std::make_shared<personne>(personne("Jean", "Angers")));
  proprios.push_back(std::make_shared<personne>(personne("Noé", "Nantes")));
  /*proprios.push_back(std::make_shared<societe>(
      societe("SUPERSOC", "Cholet", std::make_shared<personne>(proprios[0]))));
  proprios.push_back(std::make_shared<couple>(
      couple("Saumur", std::make_shared<personne>(proprios[0]),
             std::make_shared<personne>(proprios[1]))));*/

  for (auto const &p : proprios) {
    std::cout << *p << "\n\n";
  }

  return 0;
}
