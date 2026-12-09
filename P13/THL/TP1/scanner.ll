%{
#include "scanner.hh"

#define YY_NO_UNISTD_H

%}

%option c++
%option yyclass="Scanner"
%option noyywrap

%%
begin   {
    begin++;
}

end     {
    end++;
}

[0-9]{0,3}([ ][0-9]{3})*(,[0-9]+)?   {
    std::cout<<"\nnombre : "<<YYText();
    nombres++;
}

\+|\-|\*|(\*\*)      {
    std::cout<<"\nopérateurs : "<<YYText();
    operateurs++;
}

[a-zA-Z]+([a-zA-Z]*[1-9]*)*      {
    std::cout<<"\nidentificateur : "<<"\""<<YYText()<<"\"";
    identificateurs++;
}

\"([[:print:]]|[àèìòùÀÈÌÒÙáéíóúýÁÉÍÓÚÝâêîôûÂÊÎÔÛãñõÃÑÕäëïöüÿÄËÏÖÜŸçÇßØøÅåÆæœ]|(\\\"))*\"   {
    std::cout<<"\nchaine : "<<"\""<<YYText()<<"\"";
    chaines++;

}

.   {

}
%%

int main( int argc, char* argv[] ) 
{
    Scanner* lexer = new Scanner(std::cin, std::cout);
    while(lexer->yylex() != 0);
    
    // placer son code ici pour effectuer des actions après le parsing du fichier
    
    lexer->affichage();

    return 0;
}
