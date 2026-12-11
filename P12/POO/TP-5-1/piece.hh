#pragma once
#include "position.hh"
#include <vector>
#include <memory>

enum class couleur { noir, blanc };

class piece {
protected:
  position _position;
  couleur _couleur;
  int _valeur;
  char _symbole;

public:
  piece(position const &p, couleur const &c, int v, char s)
      : _position(p), _couleur(c), _valeur(v), _symbole(s) {}

  virtual std::unique_ptr<piece> clone() const =0;

  virtual std::vector<position> deplacementspossibles() const = 0;

  bool accepterposition(position const &p) const {
    for (auto const &p_possible : deplacementspossibles()) {
      if (p_possible == p)
        return true;
    }
    return false;
  }

  bool deplacer(position const &destination) {
    if (accepterposition(destination)) {
      _position = destination;
      return true;
    }
    return false;
  }

  char symbole() const { return _symbole; }
  int valeur() const {return _valeur;}
  couleur const & getcouleur() const {return _couleur;}
  position const & getposition() const {return _position;}
};

class pion : public piece {
public:
  pion(position const &p, couleur const &c) : piece(p, c, 1, 'P') {};
  virtual std::unique_ptr<piece> clone() const override {return std::make_unique<pion>(*this);}

  std::vector<position> deplacementspossibles() const override {
    std::vector<position> positions;
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    int dir = _couleur == couleur::noir ? 1 : -1;
    int start = _couleur == couleur::noir ? 1 : 6;
    if (x == start)
      positions.push_back(position(x, y + dir * 2));
    positions.push_back(position(x, y + dir));

    return positions;
  }
};

class cavalier : public piece {
public:
  cavalier(position const &p, couleur const &c) : piece(p, c, 3, 'C') {};
  virtual std::unique_ptr<piece> clone() const override {return std::make_unique<cavalier>(*this);}

  std::vector<position> deplacementspossibles() const override {
    std::vector<position> dpl;
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    std::vector<position> pps{position(x + 2, y - 1), position(x - 2, y + 1),
                              position(x + 2, y + 1), position(x - 2, y - 1),
                              position(x + 1, y + 2), position(x + 1, y - 2),
                              position(x - 1, y + 2), position(x - 1, y - 2)};
    for (auto const &pp : pps) {
      if (pp.estvalide())
        dpl.push_back(pp);
    }
    return dpl;
  }
};

class dame : public piece {
public:
  dame(position const &p, couleur const &c) : piece(p, c, 9, 'D') {};
  virtual std::unique_ptr<piece> clone() const override {return std::make_unique<dame>(*this);}

  std::vector<position> deplacementspossibles() const override {
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    std::vector<position> positions;
    for (int i = 0; i < 8; ++i) {
      positions.push_back(position(i, y));
      positions.push_back(position(x, i));

      position p(x - i, y - i);
      if (p.estvalide())
        positions.push_back(p);

      p.setx(x + i);
      p.sety(y + i);
      if (p.estvalide())
        positions.push_back(p);

      p.setx(x + i);
      p.sety(y - i);
      if (p.estvalide())
        positions.push_back(p);

      p.setx(x - i);
      p.sety(y + i);
      if (p.estvalide())
        positions.push_back(p);
    }
    for (int i = -1; i <= 1; i += 2) {
      for (int j = -1; j <= 1; j += 2) {
        position p(x + i, y + j);
        if (p.estvalide())
          positions.push_back(p);
      }
    }
    return positions;
  }
};

class roi : public piece {
public:
  roi(position const &p, couleur const &c) : piece(p, c, 20, 'R') {};
  virtual std::unique_ptr<piece> clone() const override {return std::make_unique<roi>(*this);}

  std::vector<position> deplacementspossibles() const override {
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    std::vector<position> positions;
    for (int i = -1; i <= 1; ++i) {
      for (int j = -1; j <= 1; ++j) {
        position p(x + i, y + j);
        if (p.estvalide())
          positions.push_back(p);
      }
    }
    return positions;
  }
};

/*
class tour : public piece {
public:
  tour(position const &p, couleur const &c) : piece(p, c, 9, 'T') {};
  std::vector<position> deplacementspossibles() const override {
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    std::vector<position> positions;
    for (int i = 0; i < 8; ++i) {
      positions.push_back(position(i, y));
      positions.push_back(position(x, i));
    }
    return positions;
  }
};

class fou : public piece {
public:
  std::vector<position> deplacementspossibles() const override {
    coordonnee x = _position.x();
    coordonnee y = _position.y();
    std::vector<position> positions;
    for (int i = 0; i < 8; ++i) {
      position p(x - i, y - i);
      if (p.estvalide())

        positions.push_back(p);

      p.setx(x + i);
      p.sety(y + i);
      if (p.estvalide())

        positions.push_back(p);

      p.setx(x + 1);
      p.sety(y - i);
      if (p.estvalide())

        positions.push_back(p);

      p.setx(x - 1);
      p.sety(y + i);
      if (p.estvalide())

        positions.push_back(p);
    }
    return positions;
  }
};
*/
