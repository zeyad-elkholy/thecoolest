%code requires {
    #include "ast.hpp"
    #include <cstdio>
    #include <string>
    struct Driver;
}

%code {
    #include "driver.hpp"

    yy::parser::symbol_type yylex(Driver& drv);
}
%language "c++"
%define api.namespace {yy}
%define api.parser.class {parser}
%define api.value.type variant
%define api.token.constructor
%define parse.error detailed

%parse-param { Driver& drv }
%lex-param { Driver& drv }

/* Keywords */
%token CLASS INHERITS
%token IF THEN ELSE FI
%token WHILE LOOP POOL
%token LET IN
%token CASE OF ESAC
%token NEW ISVOID NOT
%token TRUE FALSE

/* Identifiers and literals */
%token TYPE ID
%token INT_CONST STR_CONST

/* Operators */
%token ASSIGN       /* <- */
%token DARROW       /* => */
%token LE           /* <= */
%token AT           /* @ */

/* Operator precedence */
%right ASSIGN
%right NOT
%nonassoc '<' LE '='
%left '+' '-'
%left '*' '/'
%right ISVOID
%right '~'
%left AT
%left '.'

%start program

%%

/* program ::= [class;]+ */
program:
      class_list
    ;

class_list:
      class_def ';'
    | class_list class_def ';'
    ;

/* class ::= class TYPE [inherits TYPE] { [feature;]* } */
class_def:
      CLASS TYPE inherits '{' feature_list '}'
    ;

inherits:
      INHERITS TYPE
    | /* empty */
    ;

/* [feature;]* */
feature_list:
      /* empty */
    | feature_list feature ';'
    ;

/* feature definitions */
feature:
      ID '(' opt_formals ')' ':' TYPE '{' expr '}'
    | ID ':' TYPE opt_init
    ;

opt_init:
      ASSIGN expr
    | /* empty */
    ;

/* formal ::= ID : TYPE */
opt_formals:
      /* empty */
    | formal_list
    ;

formal_list:
      formal
    | formal_list ',' formal
    ;

formal:
      ID ':' TYPE
    ;

/* Expressions */
expr:
      ID ASSIGN expr %prec ASSIGN

    | expr AT TYPE '.' ID '(' opt_expr_list ')' %prec AT

    | expr '.' ID '(' opt_expr_list ')' %prec '.'

    | expr '+' expr
    | expr '-' expr
    | expr '*' expr
    | expr '/' expr

    | expr '<' expr
    | expr LE expr
    | expr '=' expr

    | block %prec '.'

    | '~' expr %prec '~'

    | '(' expr ')' %prec '.'

    | NEW TYPE
    | ID '(' opt_expr_list ')'

    | IF expr THEN expr ELSE expr FI
    | WHILE expr LOOP expr POOL
    | LET let_list IN expr
    | CASE expr OF case_expr_list ESAC

    | ISVOID expr %prec ISVOID
    | NOT expr %prec NOT

    | TRUE
    | FALSE
    | INT_CONST
    | STR_CONST
    | ID
    ;
/* Block expressions: [expr;]+ */
block:
    '{' block_exprs '}'
    ;

block_exprs:
      expr ';'
    | block_exprs expr ';'
    ;
/* Optional expression list */
opt_expr_list:
      /* empty */
    | expr_list
    ;

expr_list:
      expr
    | expr_list ',' expr
    ;

/* Case: [ID:TYPE => expr;]+ */
case_expr_list:
      case_branch
    | case_expr_list case_branch
    ;

case_branch:
    ID ':' TYPE DARROW expr ';'
    ;

/* Let: ID:TYPE [<- expr] [, ID:TYPE [<- expr]]* */
let_list:
      let_bind
    | let_list ',' let_bind
    ;

let_bind:
      ID ':' TYPE opt_init
    ;

%%
  
int main(int argc, char* argv[])
{
    try {
        Driver drv;

        if (argc > 1) {
            drv.open_file(argv[1]);
        }

        int result = drv.parse_next();

        drv.close_file();

        return result;
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
void yy::parser::error(const std::string& message)
{
    drv.has_error = true;

    std::fprintf(
        stderr,
        "Syntax error: %s\n",
        message.c_str()
    );
}
