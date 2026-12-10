#pragma once
// #include "ast.hpp"
#include "parser.hpp"
#include <cstdio>
#include <stdexcept>
#include <string>

extern FILE* yyin;

#define YY_DECL yy::parser::symbol_type yylex(Driver& drv)
YY_DECL;

struct Driver {
    ExprPtr root;
    std::string filename;
    bool has_error = false;

    void open_file(const std::string& path) {
        filename = path;
        FILE* file = std::fopen(path.c_str(), "r");
        if (!file) {
            throw std::runtime_error("Could not open file: " + path);
        }
        yyin = file;
    }

    int parse_next() {
        yy::parser parser(*this);
        return parser.parse();
    }

    void close_file() {
        if (yyin && yyin != stdin) {
            std::fclose(yyin);
            yyin = stdin;
        }
    }
};


yy::parser::symbol_type yylex(Driver& drv);
