#pragma once

#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QtWidgets>
#include <iostream>

class calcul : public QWidget {
private:
  QLineEdit _operande1;
  QLineEdit _operande2;
  QComboBox _operateur;
  QLabel _resultat;
  QPushButton _calculer;
  QPushButton _quitter;

public:
  calcul()
      : _operande1("0", this), _operande2("0", this), _operateur(this),
        _resultat("           ", this), _calculer("=", this),
        _quitter("quitter", this) {

    _operateur.addItems(QStringList{"*", "+", "-", "/"});
    resize(600, 50);
    _operande1.move(10, 0);
    _operateur.move(120, 0);
    _operande2.move(160, 0);
    _calculer.move(290, 0);
    _resultat.move(370, 0);
    _quitter.move(480, 0);

    connect(&_quitter, &QPushButton::clicked, this, &calcul::close);
    connect(&_calculer, &QPushButton::clicked, this, &calcul::oncliccalculer);
    connect(&_operateur, &QComboBox::currentTextChanged, this,
            &calcul::oncliccalculer);

    connect(&_operande1, &QLineEdit::textChanged, this,
            &calcul::oncliccalculer);
    connect(&_operande2, &QLineEdit::textChanged, this,
            &calcul::oncliccalculer);
  };
  void oncliccalculer() {
    float a = _operande1.text().toStdString() == ""
                  ? 0
                  : std::stof(_operande1.text().toStdString());
    float b = _operande1.text().toStdString() == ""
                  ? 0
                  : std::stof(_operande2.text().toStdString());

    std::string op = _operateur.currentText().toStdString();
    if (op == "+")
      _resultat.setText(QString::fromStdString(std::to_string(a + b)));
    else if (op == "-")
      _resultat.setText(QString::fromStdString(std::to_string(a - b)));
    else if (op == "*")
      _resultat.setText(QString::fromStdString(std::to_string(a * b)));
    else if (op == "/")
      _resultat.setText(QString::fromStdString(std::to_string(a / b)));
  }
};
