#include "bibliotheque.hh"
#include <iostream>

int main() {
  bibliotheque bib;
  bib.ajout(livre("l1", "t1", false, 142));
  bib.ajout(livre("l2", "t2", true, 124));
  bib.ajout(video("v1", "tv1", t_support::BluRay));
  bib.ajout(video("v1", "tv1", t_support::BluRay3D));
  bib.ajout(video("v1", "tv1", t_support::BluRay3D));
  bib.ajout(video("v1", "tv1", t_support::BluRay3D));
  bib.ajout(video("v1", "tv1", t_support::BluRay3D));
  bib.ajout(video("v1", "tv1", t_support::BluRay3D));
  bib.ajout(periodique("p1", "tp1", 102301, 99999999));

  // for (auto &doc : bib.documents()) {
  //   std::cout << doc << "\n";
  // }
  for (size_t i = 0; i != bib.end(); i++) {
    std::cout << bib[i] << "\n";
  }
  std::cout << bib.nombrevideo(t_support::BluRay3D) << "\n";

  bibliotheque bib2(bib);

  for (size_t i = 0; i != bib2.end(); i++) {
    std::cout << bib2[i] << "\n";
  }
  std::cout << bib2.nombrevideo(t_support::BluRay3D) << "\n";

  return 0;
}
