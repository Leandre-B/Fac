#pragma once
#include "proprietaire.h"
#include <algorithm>
#include <vector>

class compte {
protected:
  static unsigned int _numero_cpt;
  unsigned int _numero;
  std::shared_ptr<proprietaire> _proprietaire;
  float _montant;

public:
  compte(std::shared_ptr<proprietaire> const &p, float montant)
      : _proprietaire(p), _montant(montant), _numero(++_numero_cpt) {};

  std::shared_ptr<proprietaire> const &getProprietaire() const {
    return _proprietaire;
  }

  unsigned int numero() const { return _numero; }

  virtual bool verser(float especes) {
    _montant += especes;
    return true;
  }

  virtual bool retirer(float especes) {
    _montant -= especes;
    return true;
  }

  virtual bool virer(compte &destinataire, float montant) {
    float facture = destinataire._proprietaire == _proprietaire ? 0 : 1;
    if (retirer(montant + facture)) {
      destinataire.verser(montant);
      return true;
    }
    return false;
  }
};

class comptecourant : public compte {
private:
  float _decouvert;

public:
  comptecourant(std::shared_ptr<proprietaire> const &p, float montant)
      : compte(p, montant), _decouvert(0) {}
  void modifierdecouvert(float decouvert) { _decouvert = decouvert; }

  bool retirer(float especes) override {
    if (_montant - especes < _decouvert)
      return false;
    return compte::retirer(especes);
  }

  bool virer(compte &destinataire, float montant) override {
    float facture = destinataire.getProprietaire() == _proprietaire ? 0 : 1;

    if (_montant - montant - facture < _decouvert)
      return false;
    else
      return compte::virer(destinataire, montant);
  }
};

class ldd : public compte {
private:
  static float _taux;

public:
  ldd(std::shared_ptr<proprietaire> const &p, float montant)
      : compte(p, montant) {}

  bool verser(float especes) override {
    if (_montant + especes > 12000.0)
      return compte::verser(especes);
    return false;
  }

  bool retirer(float especes) override {
    if (_montant - especes < 15.0)
      return false;
    return compte::retirer(especes);
  }

  bool virer(compte &destinataire, float montant) override {
    float facture = destinataire.getProprietaire() == _proprietaire ? 0 : 1;

    if (_montant - montant - facture < 15.0)
      return false;
    else
      return compte::virer(destinataire, montant);
  }

  static void modifiertaux(float taux) { _taux = taux; }
  void appliquerinterets() { _montant *= _taux; }
};

class lep : public ldd {

public:
  lep(std::shared_ptr<proprietaire> const &p, float montant) : ldd(p, montant) {
    modifiertaux(1.25);
  }

  bool verser(float especes) override {
    if (_montant + especes > 7700.0)
      return compte::verser(especes);
    return false;
  }

  bool retirer(float especes) override {
    if (_montant - especes < 30.0)
      return false;
    return compte::retirer(especes);
  }

  bool virer(compte &destinataire, float montant) override {
    float facture = destinataire.getProprietaire() == _proprietaire ? 0 : 1;

    if (_montant - montant - facture < 15.0)
      return false;
    else
      return compte::virer(destinataire, montant);
  }
};

class banque {
private:
  std::vector<std::shared_ptr<proprietaire>> _proprietaire;
  std::vector<std::shared_ptr<compte>> _comptes;

public:
  banque(banque const &b) = delete;
  banque() = default;

  void ajouterproprietaire(std::shared_ptr<proprietaire> const &p) {
    _proprietaire.push_back(p);
  }
  void ajoutercompte(std::shared_ptr<compte> const &c) {
    _comptes.push_back(c);
  }

  void appliquerinterets() {
    std::for_each(_comptes.begin(), _comptes.end(), [](auto &c) {
      auto c_remu = std::static_pointer_cast<ldd>(c);
      if (c_remu != nullptr)
        c_remu->appliquerinterets();
    });
  }

  std::shared_ptr<proprietaire> chercheproprietaire(std::string const &nom) {
    if (nom == "")
      return nullptr;

    auto it = std::find_if(
        _proprietaire.begin(), _proprietaire.end(),
        [nom](auto &p) { return (p->nom().find(nom) != std::string::npos); });
    return (it == _proprietaire.end() ? nullptr : *it);
  }

  /*
  std::vector<unsigned int>
  comptes_numero(std::shared_ptr<proprietaire> const &p) {
    std::vector<unsigned int> numeros_compte;
    std::for_each(
        _comptes.begin(), _comptes.end(), [p, numeros_compte](auto const &c) {
          auto cpl = std::static_pointer_cast<couple>(c);
          if (cpl != nullptr) {
            // TODO : check si nom appartient a couple
          } else if (c.getProprietaire() == p) { // societe ou personne
            numeros_compte.push_back(c.numero());
          }
        });
    return numeros_compte;
  }
  */
};
