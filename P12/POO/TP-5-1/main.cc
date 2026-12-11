#include <iostream>

#include "echiquier.hh"


void dpl(echiquier const & echi) {
  for(auto const & p : echi._pieces) {
    p->getcouleur() == couleur::blanc ? std::cout<<(p->symbole()+std::string("B ")) : std::cout<<(p->symbole()+std::string("N "));
    std::cout<<"("<<p->getposition().x()<<","<<p->getposition().y()<<") : ";
    for(auto const & d : p->deplacementspossibles())
      std::cout<<"("<<d.x()<<","<<d.y()<<") ";
    std::cout<<"\n";
  }
}

int main() {

  echiquier echi;
  // echi.depart();

  // std::ofstream of("save.txt");
  // echi.sauvegarde(of);
  // of.close();
  std::ifstream ifstr("../save.txt");
  echi.chargement(ifstr);

  std::cout<<"\n\n"; echi.affichage(std::cout); std::cout<<"\n\n";
  dpl(echi);

  for(;;) {
    int xs, ys, xd, yd;
    std::cout<<"source x y : "; std::cin>>xs>>ys;
    std::cout<<"depart x y : "; std::cin>>xd>>yd;

    if(!echi.deplacer(position(xs, ys), position(xd, yd))) {
      std::cout<<"Impossible\n";
    }else {

      dpl(echi);
      std::cout<<"\n\n"; echi.affichage(std::cout); std::cout<<"\n\n";
    }

  }

  return 0;
}
