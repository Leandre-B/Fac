#pragma once

#include <memory>
#include <string>

enum class typeproprietaire { personne, societe, couple };

class proprietaire {
private:
  std::string _nom;
  std::string _adresse;

public:
  proprietaire(std::string const &nom, std::string const &adresse)
      : _nom(nom), _adresse(adresse) {}
  proprietaire(proprietaire const &p) = delete;

  std::string const &nom() const { return _nom; }
  std::string const &adresse() const { return _adresse; }
  virtual typeproprietaire type() const = 0;
  std::string etiquetteexpedition() const { return _nom + " " + _adresse; }

  virtual void sortie(std::ostream &os);

  static std::shared_ptr<proprietaire>
  fabriquepersonne(std::string const &nom, std::string const &adresse,
                   std::string const &naissance);
  static std::shared_ptr<proprietaire>
  fabriquesociete(std::string const &nom, std::string const &adresse,
                  std::shared_ptr<proprietaire> prop);

  static std::shared_ptr<proprietaire>
  fabriquecouple(std::shared_ptr<proprietaire> p1,
                 std::shared_ptr<proprietaire> p2);
};
std::ostream &operator<<(std::ostream &os, proprietaire &p);

class personne : public proprietaire {
  friend proprietaire;

private:
  std::string _datenaissance;

  personne(std::string const &nom, std::string const &adresse,
           std::string const &datenaissance)
      : proprietaire(nom, adresse), _datenaissance(datenaissance) {}
  typeproprietaire type() const override { return typeproprietaire::personne; }

public:
  void sortie(std::ostream &os) override;
};

class societe : public proprietaire {
  friend proprietaire;

private:
  std::shared_ptr<personne> _gerant;

  societe(std::string const &nom, std::string const &adresse,
          std::shared_ptr<personne> const &gerant)
      : proprietaire(nom, adresse), _gerant(gerant) {}

  typeproprietaire type() const override { return typeproprietaire::societe; }
  void sortie(std::ostream &os) override;
};

class couple : public proprietaire {
  friend proprietaire;

private:
  std::shared_ptr<personne> _personne1;
  std::shared_ptr<personne> _personne2;

  couple(std::string const &adresse, std::shared_ptr<personne> const &p1,
         std::shared_ptr<personne> const &p2)
      : proprietaire(p1->nom() + " " + p2->nom(), adresse), _personne1(p1),
        _personne2(p2) {}

  typeproprietaire type() const override { return typeproprietaire::couple; }
  void sortie(std::ostream &os) override;
};
