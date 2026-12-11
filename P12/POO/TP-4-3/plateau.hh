#pragma once

#include "entite.hh"
#include "explosions.hh"

#include <iostream>
#include <vector>
class plateau {
public:
  plateau(position const &taille)
      : _taille(taille), _entites(taille.x() * taille.y(), nullptr),
        _explosions(taille) {};

  bool ajouter(entite const &e, position const &p) {
    if (!positioncorrecte(p))
      return false;

    if (_entites[p.x() + p.y() * _taille.x()] != nullptr)
      return false;

    _entites[p.x() + p.y() * _taille.x()] = e.clone();
    return true;
  }

  entite *&acces(position const &p) {
    return _entites[p.x() + p.y() * _taille.x()];
  }

  explosions const & acces_explosions() {
    return _explosions;
  }

  void sortie_flux(std::ostream &flux) const {
    for (auto const &e : _entites) {
      std::cout << e << "\n";
    }
  }

  void sortie_graphique(std::ostream &flux) const {
    for (int y = 0; y < _taille.y(); ++y) {
      for (int x = 0; x < _taille.x(); ++x) {
        if (_entites[x + y * _taille.x()] != nullptr)
          std::cout << _entites[x + y * _taille.x()]->symbole();
        else if (_explosions.contient_explosion(position(x, y))) {
          std::cout << "*";
        } else
          std::cout << " ";
      }
      std::cout << "\n";
    }
  }

  void etat_suivant() {
    _explosions.vider();

    for(size_t i = 0; i<_entites.size(); ++i) {
      auto pp = dynamic_cast<produitperissable const *>(p);
      if (pp != nullptr)
    }

    for (auto bombe = _bombes.begin(); bombe != _bombes.end();) {
      auto etat = bombe->etat_suivant();
      if (etat) {
        bombe = _bombes.erase(bombe);
      } else {
        if (bombe->etat() == bombe::bombe_etat::explosion) {
          bombe->sortie_flux(std::cout);
          std::cout << "\n";
          std::vector<std::vector<coord>> vect = {
              {1, 0}, {-1, 0}, {0, 1}, {0, -1}};
          for (auto const &v : vect) {
            bool obs = false;
            for (coord rayon =
                     std::max(1, bombe->largeur() - bombe->decompte());
                 rayon < 2 * bombe->largeur() - bombe->decompte(); ++rayon) {
              coord x = bombe->pos().x() + rayon * v[0];
              coord y = bombe->pos().y() + rayon * v[1];
              bool exist = false;
              if (_explosions.contient_explosion(position(x, y)))
                exist = true;

              if (exist)
                break;
              for (auto const &obstacles : _obstacles) {
                if (obstacles.pos() == (position(x, y))) {
                  obs = true;
                }
              }
              for (auto bonus = _bonus.begin(); bonus != _bonus.end();) {
                if (bonus->pos() == (position(x, y))) {
                  bonus = _bonus.erase(bonus);
                } else {
                  ++bonus;
                }
              }
              for (auto &b : _bombes) {
                if (b.pos() == (position(x, y)) && b.pos() != (bombe->pos())) {
                  if (b.etat() == bombe::bombe_etat::decompte)
                    b.exploser();
                  obs = true;
                }
              }
              // TODO gérer direction des explosions
              if (!obs)
                _explosions.ajouter(position(x, y), explosions_type::simple);
            }
          }
        }
        ++bombe;
      }
    }
  }

  ~plateau() {
    for (auto &e : _entites) {
      delete e;
    }
  }

private:
  position _taille;
  std::vector<entite *> _entites;
  explosions _explosions;

  bool positioncorrecte(position const &p) {
    return (p.x() >= 0 && p.x() <= _taille.x() && p.y() >= 0 &&
            p.y() <= _taille.y());
  }
};

std::ostream &operator<<(std::ostream &os, plateau const &p) {
  p.sortie_graphique(os);
  return os;
}
