#pragma once

#include "position.hh"
#include <vector>

enum class explosions_type {
  h,
  b,
  g,
  d,
  hb,
  hg,
  hd,
  bg,
  bd,
  gd,
  hbg,
  hbd,
  hgd,
  bdg,
  hbgd,
  all,
  simple,
  aucune
};

class explosions {
protected:
  position _taille;
  std::vector<explosions_type> _explosions;

public:
  explosions(position const &taille)
      : _taille(taille), _explosions(std::vector(taille.y() * taille.x(),
                                                 explosions_type::aucune)) {};

  void vider() {
    for (auto &e : _explosions)
      e = explosions_type::aucune;
  }

  void ajouter(position const &pos, explosions_type const &ex) {
    _explosions[pos.x() + pos.y() * _taille.x()] = ex;
  }

  bool contient_explosion(position const &pos) const {
    return _explosions[pos.x() + pos.y() * _taille.x()] !=
           explosions_type::aucune;
  }

  explosions_type const &acces(position const &pos) const {
    return _explosions[pos.x() + pos.y() * _taille.x()];
  }
};
