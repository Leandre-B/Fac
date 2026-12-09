#pragma once
#include "position.hh"
#include <iostream>

using identifiant = unsigned int;

class entite {
public:
  entite() : _identifiant(_identifiant_cpt++) {};
  virtual entite *clone() const = 0;

  identifiant id() const { return _identifiant; }

  virtual char symbole() const = 0;

  virtual void sortie(std::ostream &flux) const {
    flux << _identifiant << " " << symbole();
  }

  virtual ~entite() = default;

private:
  static identifiant _identifiant_cpt;
  identifiant _identifiant;
};

// BONUS
enum class bonus_type {
  amelioration_portee,
  amelioration_nombre,
  vie_supplementaire
};

class bonus : public entite {
public:
  bonus(bonus_type const &bonus) : entite(), _bonus_type(bonus) {};
  virtual entite *clone() const override { return new bonus(*this); }

  bonus_type const &type() const { return _bonus_type; };

  char symbole() const override {
    switch (_bonus_type) {
    case bonus_type::amelioration_portee:
      return 'P';
    case bonus_type::amelioration_nombre:
      return 'N';
    case bonus_type::vie_supplementaire:
      return 'V';
    }
    return ' '; // jamais atteind
  }

private:
  bonus_type _bonus_type;
};

// BOMBES

class bombe : public entite {
public:
  enum class bombe_etat { decompte, explosion };
  virtual entite *clone() const override { return new bombe(*this); }

  bombe(coord largeur)
      : entite(), _bombe_etat(bombe_etat::decompte), _decompte(10),
        _largeur(largeur) {}

  bombe_etat const &etat() const { return _bombe_etat; }
  coord largeur() const { return _largeur; }
  coord decompte() const { return _decompte; }

  char symbole() const override {
    switch (_bombe_etat) {
    case bombe_etat::decompte:
      return 'B';
    case bombe_etat::explosion:
      return 'E';
    }
    return ' '; // JAMAIS ATTEIND
  }

  void sortie(std::ostream &flux) const override {
    entite::sortie(flux);
    flux << " " << _largeur << " " << _decompte;
  }

  void exploser() {
    _bombe_etat = bombe_etat::explosion;
    _decompte = 2 * _largeur;
  }

  bool etat_suivant() {
    switch (_bombe_etat) {
    case bombe_etat::decompte:
      if (_decompte > 0)
        --_decompte;
      if (_decompte == 0)
        exploser();
      break;
    case bombe_etat::explosion:
      if (_decompte > 0)
        --_decompte;
      break;
    }
    return _decompte == 0;
  }

  void modifier_decompte(int const &d) { _decompte = d; }

private:
  bombe_etat _bombe_etat;
  coord _decompte;
  coord _largeur;
};

// OBSTACLE

class obstacle : public entite {
public:
  obstacle() : entite() {};
  virtual entite *clone() const override { return new obstacle(*this); }
  char symbole() const override { return '#'; }

private:
};

std::ostream &operator<<(std::ostream &os, entite const &e);
