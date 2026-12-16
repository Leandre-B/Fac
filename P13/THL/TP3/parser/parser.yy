%skeleton "lalr1.cc"
%require "3.0"

%defines
%define api.parser.class { Parser }
%define api.value.type variant
%define parse.assert

%locations

%code requires{
    #include "contexte.hh"
    #include "expressionBinaire.hh"
    #include "expressionUnaire.hh"
    #include "constante.hh"
    #include "variable.hh"
    #include "bloc.hh"
    #include "affectation.hh"
    #include "affichage.hh"
    #include "Si.hh"

    class Scanner;
    class Driver;
}

%parse-param { Scanner &scanner }
%parse-param { Driver &driver }

%code{
    #include <iostream>
    #include <string>
    #include <cmath>
    
    #include "scanner.hh"
    #include "driver.hh"

    #undef  yylex
    #define yylex scanner.yylex
}

%token NL
%token END
%token PRINT
%token SI
%token ALORS
%token SINON

%token AND;
%token OR;
%token XOR;
%token NOT;
%token LESS;
%token GREATER;
%token LESS_EQUAL;
%token GREATER_EQUAL;
%token EQUAL;
%token NOT_EQUAL;

%token <double> NUMBER
%token <std::string> IDENT


%type <ListeInstructions> lignes
%type <InstructionPtr> instruction
%type <ExpressionPtr> operation
%type <InstructionPtr> affichage
%type <InstructionPtr> affectation
%type <InstructionPtr> condition




%left AND OR
%left EQUAL NOT_EQUAL
%left LESS LESS_EQUAL GREATER GREATER_EQUAL

%left '+' '-'
%left '*' '/'
%right '^'
%precedence NEG
%precedence RAC

%precedence PREC_NOT

%%

programme:
    lignes END NL {
    driver.initProgram(std::make_shared<Bloc>($1));
        YYACCEPT;
    }

lignes:
    %empty {
        $$ = ListeInstructions{};
    }
    | lignes NL {
        $$ = std::move($1);
    }
    | lignes instruction NL {
        $1.push_back(std::move($2));
        $$ = std::move($1);
    }
;

instruction:
    affectation {
        $$ = std::move($1);
    }
    | affichage {
        $$ = std::move($1);
    }
    | condition {
        $$ = std::move($1);
    }

condition:
    SI '(' operation ')' ALORS instruction SINON instruction {
        $$ = std::make_shared<Si>($3, $6, $8);
    }

affectation:
    IDENT '=' operation {
        $$ = std::make_shared<Affectation>($1, $3);
    }

affichage:
    PRINT operation {
        $$ = std::make_shared<Affichage>($2);
    }


operation:
    NUMBER {
        $$ = std::make_shared<Constante>($1);
    }
    | IDENT {
        $$ = std::make_shared<Variable>($1);
    }
    | '(' operation ')' {
        $$ = $2;
    }
    | operation '+' operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::plus);
    }
    | operation '-' operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::moins);
    }
    | operation '*' operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::multiplie);
    }
    | operation '/' operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::divise);
    }
    | '-' operation %prec NEG {
        $$ = std::make_shared<ExpressionUnaire>($2, OperateurUnaire::neg);
    }
    | RAC operation {
        if ($2 < 0) {
            error(@2, "racine carré d'un nombre négatif");
            YYERROR;
        }
        $$ = std::make_shared<ExpressionUnaire>($2, OperateurUnaire::rac);
    }
    | operation '^' operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::pow);
    }
    | operation AND operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::AND);
    }
    | operation OR operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::OR);
    }
    | operation XOR operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::XOR);
    }
    | NOT operation %prec PREC_NOT {
        $$ = std::make_shared<ExpressionUnaire>($2, OperateurUnaire::NOT);
    }
    | operation LESS operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::LESS);
    }
    | operation GREATER operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::GREATER);
    }
    | operation LESS_EQUAL operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::LESS_EQUAL);
    }
    | operation GREATER_EQUAL operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::GREATER_EQUAL);
    }
    | operation EQUAL operation {
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::EQUAL);
    }
    | operation NOT_EQUAL operation %prec NEG{
        $$ = std::make_shared<ExpressionBinaire>($1, $3, OperateurBinaire::NOT_EQUAL);
    }
    


%%

void yy::Parser::error( const location_type &l, const std::string & err_msg) {
    std::cerr << "Erreur : " << l << ", " << err_msg << std::endl;
}
