
%{
#include "driver.hpp"
#include <cstdlib>
#include <iostream>
#include <cstdio>
#include <string>

static int comment_depth = 0;

static void lex_error(Driver& drv, const char* message)
{
    drv.has_error = true;
    std::fprintf(stderr, "Lexical error (line %d): %s\\n",
                 yylineno, message);
}
%}

%option noyywrap yylineno noinput nounput nodefault

%x COMMENT

IDCHAR  [A-Za-z0-9_]

%%

 /* Comments */
"--".*                  ;

"(*"                    {
                            comment_depth = 1;
                            BEGIN(COMMENT);
                        }

"*)"                    {
                            lex_error(drv, "Unmatched *)");
                        }

<COMMENT>"(*"           {
                            comment_depth++;
                        }

<COMMENT>"*)"           {
                            if (--comment_depth == 0)
                                BEGIN(INITIAL);
                        }

<COMMENT>[^*(]+         ;
<COMMENT>[*(]           ;

<COMMENT><<EOF>>        {
                            lex_error(drv, "EOF in comment");
                            BEGIN(INITIAL);
                            return yy::parser::make_YYEOF();
                        }

 /* Strings */
\"([^\"\\\n]|\\(.|\n))*\" {
                            return yy::parser::make_STR_CONST(
                                std::string(yytext + 1, static_cast<std::size_t>(yyleng - 2))
                            );
                        }

\"([^\"\\\n]|\\(.|\n))* {
                            lex_error(drv, "Unterminated string constant");
                        }

 /* Keywords */
(?i:class)              return yy::parser::make_CLASS();
(?i:inherits)           return yy::parser::make_INHERITS();
(?i:if)                 return yy::parser::make_IF();
(?i:then)               return yy::parser::make_THEN();
(?i:else)               return yy::parser::make_ELSE();
(?i:fi)                 return yy::parser::make_FI();
(?i:while)              return yy::parser::make_WHILE();
(?i:loop)               return yy::parser::make_LOOP();
(?i:pool)               return yy::parser::make_POOL();
(?i:let)                return yy::parser::make_LET();
(?i:in)                 return yy::parser::make_IN();
(?i:case)               return yy::parser::make_CASE();
(?i:of)                 return yy::parser::make_OF();
(?i:esac)               return yy::parser::make_ESAC();
(?i:new)                return yy::parser::make_NEW();
(?i:isvoid)             return yy::parser::make_ISVOID();
(?i:not)                return yy::parser::make_NOT();

t(?i:rue)               return yy::parser::make_TRUE();
f(?i:alse)              return yy::parser::make_FALSE();

 /* Identifiers and constants */
[A-Z]{IDCHAR}*          return yy::parser::make_TYPE(std::string(yytext, yyleng));
[a-z]{IDCHAR}*          return yy::parser::make_ID(std::string(yytext, yyleng));
[0-9]+                  return yy::parser::make_INT_CONST(std::stoi(yytext));

 /* Operators with named tokens */
"<-"                    return yy::parser::make_ASSIGN();
"=>"                    return yy::parser::make_DARROW();
"<="                    return yy::parser::make_LE();
"@"                     return yy::parser::make_AT();

 /* Operators and punctuation declared as literal tokens */
[+\-*/<=~.(){}:;,]      {
                            return yy::parser::symbol_type(
                                static_cast<yy::parser::token_kind_type>(
                                    static_cast<unsigned char>(yytext[0])
                                )
                            );
                        }

 /* Whitespace */
[ \t\r\f\v]+            ;
\n                      ;

 /* Invalid characters */
.                       {
                            drv.has_error = true;
                            std::fprintf(stderr,
                                "Lexical error (line %d): invalid character '%c' (code %d)\\n",
                                yylineno, yytext[0],
                                (unsigned char)yytext[0]);
                        }

%%
