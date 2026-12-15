#include "proprietaire.h"
#include <iostream>
#include <vector>

int main() {
  std::vector<std::shared_ptr<proprietaire>> proprios;
  proprios.push_back(std::make_shared<personne>("Jean", "Angers", "1998"));
  proprios.push_back(std::make_shared<personne>("Noé", "Nantes", "1994"));
  proprios.push_back(std::make_shared<societe>(
      societe("SUPERSOC", "Cholet", std::dynamic_pointer_cast<personne>(proprios[0]))));
  proprios.push_back(std::make_shared<couple>(
      couple("Saumur", std::dynamic_pointer_cast<personne>(proprios[0]),
             std::dynamic_pointer_cast<personne>(proprios[1]))));

  for (auto const &p : proprios) {
    std::cout << *p << "\n\n";
  }

  return 0;
}
