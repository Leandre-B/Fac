#pragma once
#include "piece.hh"
#include "vector"
#include <algorithm>
#include <fstream>
#include <memory>

class echiquier {

public:
  std::vector<std::unique_ptr<piece>> _pieces;
  echiquier() = default;

  echiquier(echiquier const &e) {
    for (auto const &piece : e._pieces)
      _pieces.push_back(piece->clone());
  }

  echiquier operator=(echiquier const &e) {
    for (auto const &piece : e._pieces)
      _pieces.push_back(piece->clone());
    return *this;
  }

  void chargement(std::ifstream &ifstr) {
    while (ifstr.good()) {
      int x = -1, y = -1;
      char symb, c;
      ifstr >> x;
      ifstr >> y;
      ifstr >> symb;
      ifstr >> c;
      if (!ifstr.good())
        continue;
      couleur coul = c == 'N' ? couleur::noir : couleur::blanc;
      switch (symb) {
      case 'P':
        ajout(std::make_unique<pion>(position(x, y), coul));
        break;
      case 'C':
        ajout(std::make_unique<cavalier>(position(x, y), coul));
        break;
      case 'D':
        ajout(std::make_unique<dame>(position(x, y), coul));
        break;
      case 'R':
        ajout(std::make_unique<roi>(position(x, y), coul));
        break;
      default:
        break;
      }
    }
  }

  void sauvegarde(std::ofstream &of) const { of << tostring(); }

  std::string tostring() const {
    std::string str = "";
    for (auto const &p : _pieces) {
      str += std::to_string(p->getposition().x()) + std::string(" ") +
             std::to_string(p->getposition().y()) + std::string(" ");
      str += p->getcouleur() == couleur::blanc
                 ? (p->symbole() + std::string(" B"))
                 : (p->symbole() + std::string(" N"));
      str += "\n";
    }
    return str;
  }

  void affichage(std::ostream &os) const {
    // for(size_t y = 0; y<8; ++y) os <<" "<<y<<" ";
    // os << "\n";
    for (size_t y = 0; y < 8; ++y) {
      // os << y <<" ";
      for (size_t x = 0; x < 8; ++x) {
        bool exist = false;
        for (auto const &p : _pieces) {
          if (p->getposition() == position(x, y)) {
            p->getcouleur() == couleur::blanc
                ? os << (p->symbole() + std::string("B "))
                : os << (p->symbole() + std::string("N "));
            exist = true;
          }
        }
        if (!exist)
          os << "   ";
      }
      os << "\n";
    }
  }

  void depart() {
    ajout(std::make_unique<pion>(position(0, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(1, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(2, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(3, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(4, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(5, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(6, 1), couleur::noir));
    ajout(std::make_unique<pion>(position(7, 1), couleur::noir));

    ajout(std::make_unique<pion>(position(1, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(0, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(2, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(3, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(4, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(5, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(6, 6), couleur::blanc));
    ajout(std::make_unique<pion>(position(7, 6), couleur::blanc));

    ajout(std::make_unique<cavalier>(position(1, 0), couleur::noir));
    ajout(std::make_unique<cavalier>(position(6, 0), couleur::noir));
    ajout(std::make_unique<cavalier>(position(1, 7), couleur::blanc));
    ajout(std::make_unique<cavalier>(position(6, 7), couleur::blanc));

    ajout(std::make_unique<dame>(position(3, 0), couleur::noir));
    ajout(std::make_unique<dame>(position(3, 7), couleur::blanc));

    ajout(std::make_unique<roi>(position(4, 0), couleur::noir));
    ajout(std::make_unique<roi>(position(4, 7), couleur::blanc));
  }

  void ajout(std::unique_ptr<piece> p) { _pieces.push_back(std::move(p)); }

  int valeur(couleur const &c) {
    int tot = 0;
    for (auto const &p : _pieces) {
      tot += p->valeur();
    }
    return tot;
  }

  bool deplacer(position const &source, position const &destination) {
    const auto it_s = std::find_if(_pieces.begin(), _pieces.end(),
                                   [source](std::unique_ptr<piece> const &pp) {
                                     return pp->getposition() == source;
                                   });
    if (it_s != _pieces.end()) {
      const auto it_d =
          std::find_if(_pieces.begin(), _pieces.end(),
                       [destination](std::unique_ptr<piece> const &pp) {
                         return pp->getposition() == destination;
                       });
      if (it_d != _pieces.end()) {
        if (it_s->get()->getcouleur() != it_d->get()->getcouleur()) {
          if (it_s->get()->deplacer(destination)) {
            _pieces.erase(it_d);
            return true;
          }
        }
        return false;
      }
      return it_s->get()->deplacer(destination);
    }
    return false;
  }
};
