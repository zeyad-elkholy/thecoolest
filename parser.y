%code requires {
    #include "ast.hpp"
    #include <cstdio>
    #include <string>
    struct Driver;
}

%code {
    #include "driver.hpp"
    #include <utility>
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

%token CLASS INHERITS
%token IF THEN ELSE FI
%token WHILE LOOP POOL
%token LET IN
%token CASE OF ESAC
%token NEW ISVOID NOT
%token TRUE FALSE

%token <std::string> TYPE ID
%token <int> INT_CONST
%token <std::string> STR_CONST

%token ASSIGN DARROW LE AT

%right ASSIGN
%right NOT
%nonassoc '<' LE '='
%left '+' '-'
%left '*' '/'
%right ISVOID
%right '~'
%left AT
%left '.'

%type <ClassList> class_list
%type <std::shared_ptr<ClassDef>> class_def
%type <std::string> inherits
%type <FeatureList> feature_list
%type <std::shared_ptr<Feature>> feature
%type <ExprPtr> opt_init expr block
%type <FormalList> opt_formals formal_list
%type <Formal> formal
%type <ExprList> opt_expr_list expr_list block_exprs
%type <CaseList> case_expr_list
%type <CaseBranch> case_branch
%type <LetList> let_list
%type <LetBinding> let_bind

%start program

%%

program:
      class_list
      {
          Program p;
          p.classes = std::move($1);
          drv.root = std::make_shared<ProgramExpr>(std::move(p));
      }
    ;

class_list:
      class_def ';'
      {
          $$ = ClassList{$1};
      }
    | class_list class_def ';'
      {
          $1.push_back($2);
          $$ = std::move($1);
      }
    ;

class_def:
      CLASS TYPE inherits '{' feature_list '}'
      {
          $$ = std::make_shared<ClassDef>($2, $3, std::move($5));
      }
    ;

inherits:
      INHERITS TYPE { $$ = $2; }
    | %empty       { $$ = "Object"; }
    ;

feature_list:
      %empty
      {
          $$ = FeatureList{};
      }
    | feature_list feature ';'
      {
          $1.push_back($2);
          $$ = std::move($1);
      }
    ;

feature:
      ID '(' opt_formals ')' ':' TYPE '{' expr '}'
      {
          $$ = std::make_shared<Method>($1, $6, std::move($3), $8);
      }
    | ID ':' TYPE opt_init
      {
          $$ = std::make_shared<Attribute>($1, $3, $4);
      }
    ;

opt_init:
      ASSIGN expr { $$ = $2; }
    | %empty      { $$ = nullptr; }
    ;

opt_formals:
      %empty      { $$ = FormalList{}; }
    | formal_list { $$ = std::move($1); }
    ;

formal_list:
      formal
      {
          $$ = FormalList{$1};
      }
    | formal_list ',' formal
      {
          $1.push_back($3);
          $$ = std::move($1);
      }
    ;

formal:
      ID ':' TYPE { $$ = Formal($1, $3); }
    ;

expr:
      ID ASSIGN expr %prec ASSIGN
      {
          $$ = std::make_shared<Assignment>($1, $3);
      }
    | expr AT TYPE '.' ID '(' opt_expr_list ')' %prec AT
      {
          $$ = std::make_shared<StaticDispatchExpr>($1, $3, $5, std::move($7));
      }
    | expr '.' ID '(' opt_expr_list ')' %prec '.'
      {
          $$ = std::make_shared<DispatchExpr>($1, $3, std::move($5));
      }
    | expr '+' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::ADD, $1, $3);
      }
    | expr '-' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::SUB, $1, $3);
      }
    | expr '*' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::MUL, $1, $3);
      }
    | expr '/' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::DIV, $1, $3);
      }
    | expr '<' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::LT, $1, $3);
      }
    | expr LE expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::LE, $1, $3);
      }
    | expr '=' expr
      {
          $$ = std::make_shared<BinaryExpr>(BinaryOperator::EQ, $1, $3);
      }
    | block %prec '.'
      {
          $$ = $1;
      }
    | '~' expr %prec '~'
      {
          $$ = std::make_shared<UnaryExpr>(UnaryOperator::NEGATE, $2);
      }
    | '(' expr ')' %prec '.'
      {
          $$ = $2;
      }
    | NEW TYPE
      {
          $$ = std::make_shared<NewExpr>($2);
      }
    | ID '(' opt_expr_list ')'
      {
          $$ = std::make_shared<SelfDispatchExpr>($1, std::move($3));
      }
    | IF expr THEN expr ELSE expr FI
      {
          $$ = std::make_shared<IfExpr>($2, $4, $6);
      }
    | WHILE expr LOOP expr POOL
      {
          $$ = std::make_shared<WhileExpr>($2, $4);
      }
    | LET let_list IN expr
      {
          $$ = std::make_shared<LetExpr>(std::move($2), $4);
      }
    | CASE expr OF case_expr_list ESAC
      {
          $$ = std::make_shared<CaseExpr>($2, std::move($4));
      }
    | ISVOID expr %prec ISVOID
      {
          $$ = std::make_shared<UnaryExpr>(UnaryOperator::ISVOID, $2);
      }
    | NOT expr %prec NOT
      {
          $$ = std::make_shared<UnaryExpr>(UnaryOperator::NOT, $2);
      }
    | TRUE
      {
          $$ = std::make_shared<BooleanLiteral>(true);
      }
    | FALSE
      {
          $$ = std::make_shared<BooleanLiteral>(false);
      }
    | INT_CONST
      {
          $$ = std::make_shared<IntegerLiteral>($1);
      }
    | STR_CONST
      {
          $$ = std::make_shared<StringLiteral>($1);
      }
    | ID
      {
          $$ = std::make_shared<Identifier>($1);
      }
    ;

block:
      '{' block_exprs '}'
      {
          $$ = std::make_shared<BlockExpr>(std::move($2));
      }
    ;

block_exprs:
      expr ';'
      {
          $$ = ExprList{$1};
      }
    | block_exprs expr ';'
      {
          $1.push_back($2);
          $$ = std::move($1);
      }
    ;

opt_expr_list:
      %empty    { $$ = ExprList{}; }
    | expr_list { $$ = std::move($1); }
    ;

expr_list:
      expr
      {
          $$ = ExprList{$1};
      }
    | expr_list ',' expr
      {
          $1.push_back($3);
          $$ = std::move($1);
      }
    ;

case_expr_list:
      case_branch
      {
          $$ = CaseList{$1};
      }
    | case_expr_list case_branch
      {
          $1.push_back($2);
          $$ = std::move($1);
      }
    ;

case_branch:
      ID ':' TYPE DARROW expr ';'
      {
          $$ = CaseBranch($1, $3, $5);
      }
    ;

let_list:
      let_bind
      {
          $$ = LetList{$1};
      }
    | let_list ',' let_bind
      {
          $1.push_back($3);
          $$ = std::move($1);
      }
    ;

let_bind:
      ID ':' TYPE opt_init
      {
          $$ = LetBinding($1, $3, $4);
      }
    ;

%%

void yy::parser::error(const std::string& message)
{
    drv.has_error = true;
    std::fprintf(stderr, "Syntax error: %s\n", message.c_str());
}
