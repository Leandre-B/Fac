#ifndef SCANNER_H
#define SCANNER_H

#if ! defined(yyFlexLexerOnce)
#include <FlexLexer.h>
#endif


class Scanner : public yyFlexLexer {
public:
    Scanner(std::istream & in, std::ostream & out) : yyFlexLexer(in, out) {
    }

    ~Scanner() {
    }

    virtual
    int yylex();


    // ajouter des variables/méthodes si besoin (exercice avec compteur de mots)
    unsigned int begin=0;
    unsigned int end=0;
    unsigned int nombres=0;
    unsigned int operateurs=0;
    unsigned int identificateurs=0;
    unsigned int chaines=0;

    void affichage(){
      std::cout << "Il y a : " << std::endl;
      std::cout << "\t" << begin << " begin" << std::endl;
      std::cout << "\t" << end << " end" << std::endl;
      std::cout << "\t" << nombres << " nombres" << std::endl;
      std::cout << "\t" << operateurs << " operateurs" << std::endl;
      std::cout << "\t" << identificateurs << " identificateurs" << std::endl;
      std::cout << "\t" << chaines << " chaines" << std::endl;
    }
};


#endif
