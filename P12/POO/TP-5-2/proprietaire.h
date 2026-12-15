#pragma once

#include <memory>
#include <string>

enum class typeproprietaire { personne, societe, couple };

class proprietaire {
protected:
  std::string _nom;
  std::string _adresse;

public:
  proprietaire(std::string const &nom, std::string const &adresse)
      : _nom(nom), _adresse(adresse) {}

  std::string const &nom() const { return _nom; }
  std::string const &adresse() const { return _adresse; }
  virtual typeproprietaire type() const = 0;
  std::string etiquetteexpedition() const { return _nom + " " + _adresse; }

  virtual void sortie(std::ostream &os) {
    switch (type()) {
    case typeproprietaire::personne:
      os << std::string("Personne ");
      break;
    case typeproprietaire::societe:
      os << std::string("Societe ");
      break;
    case typeproprietaire::couple:
      os << std::string("Couple ");
      break;
    }
    os << std::string("\nAdresse : ") << _adresse << std::string("\nNom : ")
       << _nom;
  }
};
std::ostream &operator<<(std::ostream &os, proprietaire &p);

class personne : public proprietaire {
private:
  std::string _datenaissance;

public:
  personne(std::string const &nom, std::string const &adresse, std::string const & datenaissance)
      : proprietaire(nom, adresse), _datenaissance(datenaissance) {}
  typeproprietaire type() const override { return typeproprietaire::personne; }
  void sortie(std::ostream &os) override {
    proprietaire::sortie(os);
    os << std::string("\nNaiss: ") << _datenaissance;
  }
};

class societe : public proprietaire {
private:
  std::shared_ptr<personne> _gerant;

public:
  societe(std::string const &nom, std::string const &adresse,
          std::shared_ptr<personne> const &gerant)
      : proprietaire(nom, adresse), _gerant(gerant) {}

  typeproprietaire type() const override { return typeproprietaire::societe; }
  void sortie(std::ostream &os) override {
    proprietaire::sortie(os);
    os << std::string("\nGérant : \n");
    _gerant->sortie(os);
  }
};

class couple : public proprietaire {
private:
  std::shared_ptr<personne> _personne1;
  std::shared_ptr<personne> _personne2;

public:
  couple(std::string const &adresse, std::shared_ptr<personne> const &p1,
         std::shared_ptr<personne> const &p2)
      : proprietaire(p1->nom() + " " + p2->nom(), adresse), _personne1(p1),
        _personne2(p2) {}

  typeproprietaire type() const override { return typeproprietaire::couple; }
  void sortie(std::ostream &os) override {
    proprietaire::sortie(os);
    os << std::string("\nCouple : ");
    _personne1->sortie(os);
    _personne2->sortie(os);
  }
};
