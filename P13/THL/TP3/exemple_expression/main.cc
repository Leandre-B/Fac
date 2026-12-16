#include "parser.hpp"
#include "scanner.hh"
#include "driver.hh"

#include <iostream>
#include <fstream>

#include <cstring>

int main( int  argc, char* argv[]) {
    Driver * driver = new Driver;
    Scanner * scanner = new Scanner(std::cin, std::cout);
    yy::Parser * parser = new yy::Parser(*scanner, *driver);

    const int resultCode = parser->parse();

    if (resultCode != 0) {
        return resultCode;
    }

    try {
        driver->executer();
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur d'exécution : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}