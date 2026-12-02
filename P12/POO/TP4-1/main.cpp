#include "piece.hh"
#include <iostream>

int main() {
  cavalier r(position(7, 6), couleur::noir);
  std::vector<std::vector<char>> plateau(8, std::vector<char>(8, ' '));
  for (auto const &d : r.deplacementspossibles()) {
    plateau[d.y()][d.x()] = r.symbole();
  }
  for (auto const &ligne : plateau) {
    for (auto const &cell : ligne) {
      std::cout << cell << " ";
    }
    std::cout << "\n";
  }
  return 0;
}
