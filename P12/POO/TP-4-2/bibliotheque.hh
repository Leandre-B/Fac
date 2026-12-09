#pragma once

#include <iostream>
#include <string>
#include <vector>

// === DOCUMENT
class document {
private:
  std::string _nom;
  std::string _titre;

public:
  document(const std::string &nom, const std::string &titre)
      : _nom(nom), _titre(titre) {}

  virtual bool empruntable() const { return false; }
  virtual float cout() const = 0;

  virtual void sortie(std::ostream &os) const {
    os << _titre << ", " << _nom << ", ";
    empruntable() ? os << "empruntable, " : os << "non empruntable, ";
    os << cout();
  };

  virtual document *clone() const = 0;
};

// DOCUMENT ECRIT
class documentecrit : public document {
private:
  int _pages;

public:
  documentecrit(const std::string &nom, const std::string &titre, int pages)
      : document(nom, titre), _pages(pages) {}
  float cout() const override { return 0.5 * _pages; }

  virtual void sortie(std::ostream &os) const override {
    document::sortie(os);
    os << ", " << _pages;
  };
};

// === LIVRE
class livre : public documentecrit {
private:
  bool _empruntable;

public:
  livre(const std::string &nom, const std::string &titre, bool empruntable,
        int pages)
      : documentecrit(nom, titre, pages), _empruntable(empruntable) {}

  bool empruntable() const override { return _empruntable; };

  virtual void sortie(std::ostream &os) const override {
    os << "Livre : ";
    documentecrit::sortie(os);
  };

  virtual document *clone() const override { return new livre(*this); }
};

// === PERIODIQUE
class periodique : public documentecrit {
private:
  unsigned int _numero;

public:
  periodique(const std::string &nom, const std::string &titre, int pages,
             unsigned int numero)
      : documentecrit(nom, titre, pages), _numero(numero) {}

  virtual void sortie(std::ostream &os) const override {
    os << "Périodique : ";
    documentecrit::sortie(os);
    os << ", " << _numero;
  };

  virtual document *clone() const override { return new periodique(*this); }
};

// === VIDEO
enum class t_support { DVD, BluRay, BluRay3D };
class video : public document {
private:
  t_support _support;

public:
  video(const std::string &nom, const std::string &titre,
        const t_support &support)
      : document(nom, titre), _support(support) {}

  float cout() const override { return 70.0; }

  t_support const &support() const { return _support; }

  virtual void sortie(std::ostream &os) const override {
    os << "Vidéo : ";
    document::sortie(os);
    os << ", ";
    switch (_support) {
    case t_support::BluRay:
      os << "Blu-Ray";
      break;
    case t_support::DVD:
      os << "DVD";
      break;
    case t_support::BluRay3D:
      os << "Blu-BluRay-3D";
      break;
    }
  };

  virtual document *clone() const override { return new video(*this); }
};

class bibliotheque {
private:
  std::vector<document *> _documents;

public:
  bibliotheque() {};
  bibliotheque(bibliotheque const &b) {
    for (auto const &doc : b._documents) {
      _documents.push_back(doc->clone());
    }
  }

  void ajout(document const &d) { _documents.push_back(d.clone()); }

  unsigned int nombrevideo(t_support const &support) {
    unsigned int cpt = 0;
    for (auto const &doc : _documents) {
      auto cast = dynamic_cast<video const *>(doc);
      if (cast && cast->support() == support) {
        ++cpt;
      }
    }
    return cpt;
  }

  document const &operator[](size_t i) const { return *_documents[i]; }
  size_t begin() const { return 0; }
  size_t end() const { return _documents.size(); }
};

std::ostream &operator<<(std::ostream &os, document &d);
std::ostream &operator<<(std::ostream &os, document const &d);
