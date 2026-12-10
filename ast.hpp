#pragma once

#include <iostream>
#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

struct ASTNode {
    virtual ~ASTNode() = default;
};

struct Expr : ASTNode {
    virtual void print(std::ostream& out) const = 0;
    ~Expr() override = default;
};

using ExprPtr = std::shared_ptr<Expr>;

struct Feature : ASTNode {
    virtual void print(std::ostream& out) const = 0;
    ~Feature() override = default;
};

struct Formal : ASTNode {
    Formal() = default;
    std::string name;
    std::string type;

    Formal(std::string name, std::string type)
        : name(std::move(name)), type(std::move(type)) {}
};

struct ClassDef : ASTNode {
    std::string name;
    std::string parent;
    std::vector<std::shared_ptr<Feature>> features;

    ClassDef(std::string name, std::string parent,
             std::vector<std::shared_ptr<Feature>> features = {})
        : name(std::move(name)), parent(std::move(parent)),
          features(std::move(features)) {}

    void print(std::ostream& out) const {
        out << "class " << name;
        if (parent != "Object") out << " inherits " << parent;
        out << " {\n";
        for (const auto& feature : features) {
            out << "    ";
            feature->print(out);
            out << ";\n";
        }
        out << "};\n";
    }
};

using ClassList = std::vector<std::shared_ptr<ClassDef>>;
using FeatureList = std::vector<std::shared_ptr<Feature>>;
using FormalList = std::vector<Formal>;
using ExprList = std::vector<ExprPtr>;

struct Program : ASTNode {
    ClassList classes;

    void print(std::ostream& out) const {
        for (const auto& klass : classes) klass->print(out);
    }
};

struct ProgramExpr : Expr {
    Program program;

    explicit ProgramExpr(Program program) : program(std::move(program)) {}
    void print(std::ostream& out) const override { program.print(out); }
};

struct Attribute : Feature {
    std::string name;
    std::string type;
    ExprPtr initializer;

    Attribute(std::string name, std::string type, ExprPtr initializer = nullptr)
        : name(std::move(name)), type(std::move(type)),
          initializer(std::move(initializer)) {}

    void print(std::ostream& out) const override {
        out << name << " : " << type;
        if (initializer) {
            out << " <- ";
            initializer->print(out);
        }
    }
};

struct Method : Feature {
    std::string name;
    std::string return_type;
    FormalList formals;
    ExprPtr body;

    Method(std::string name, std::string return_type,
           FormalList formals, ExprPtr body)
        : name(std::move(name)), return_type(std::move(return_type)),
          formals(std::move(formals)), body(std::move(body)) {}

    void print(std::ostream& out) const override {
        out << name << "(";
        for (std::size_t i = 0; i < formals.size(); ++i) {
            if (i) out << ", ";
            out << formals[i].name << " : " << formals[i].type;
        }
        out << ") : " << return_type << " { ";
        body->print(out);
        out << " }";
    }
};

struct Identifier : Expr {
    std::string name;
    explicit Identifier(std::string name) : name(std::move(name)) {}
    void print(std::ostream& out) const override { out << name; }
};

struct IntegerLiteral : Expr {
    int value;
    explicit IntegerLiteral(int value) : value(value) {}
    void print(std::ostream& out) const override { out << value; }
};

struct StringLiteral : Expr {
    std::string value;
    explicit StringLiteral(std::string value) : value(std::move(value)) {}
    void print(std::ostream& out) const override { out << '"' << value << '"'; }
};

struct BooleanLiteral : Expr {
    bool value;
    explicit BooleanLiteral(bool value) : value(value) {}
    void print(std::ostream& out) const override { out << (value ? "true" : "false"); }
};

struct Assignment : Expr {
    std::string name;
    ExprPtr value;
    Assignment(std::string name, ExprPtr value)
        : name(std::move(name)), value(std::move(value)) {}
    void print(std::ostream& out) const override {
        out << name << " <- ";
        value->print(out);
    }
};

enum class BinaryOperator { ADD, SUB, MUL, DIV, LT, LE, EQ };

struct BinaryExpr : Expr {
    BinaryOperator op;
    ExprPtr left;
    ExprPtr right;
    BinaryExpr(BinaryOperator op, ExprPtr left, ExprPtr right)
        : op(op), left(std::move(left)), right(std::move(right)) {}
    void print(std::ostream& out) const override {
        out << "(";
        left->print(out);
        switch (op) {
            case BinaryOperator::ADD: out << " + "; break;
            case BinaryOperator::SUB: out << " - "; break;
            case BinaryOperator::MUL: out << " * "; break;
            case BinaryOperator::DIV: out << " / "; break;
            case BinaryOperator::LT:  out << " < "; break;
            case BinaryOperator::LE:  out << " <= "; break;
            case BinaryOperator::EQ:  out << " = "; break;
        }
        right->print(out);
        out << ")";
    }
};

enum class UnaryOperator { NEGATE, NOT, ISVOID };

struct UnaryExpr : Expr {
    UnaryOperator op;
    ExprPtr operand;
    UnaryExpr(UnaryOperator op, ExprPtr operand)
        : op(op), operand(std::move(operand)) {}
    void print(std::ostream& out) const override {
        if (op == UnaryOperator::NEGATE) out << "~";
        else if (op == UnaryOperator::NOT) out << "not ";
        else out << "isvoid ";
        operand->print(out);
    }
};

struct IfExpr : Expr {
    ExprPtr condition, then_branch, else_branch;
    IfExpr(ExprPtr condition, ExprPtr then_branch, ExprPtr else_branch)
        : condition(std::move(condition)), then_branch(std::move(then_branch)),
          else_branch(std::move(else_branch)) {}
    void print(std::ostream& out) const override {
        out << "if "; condition->print(out);
        out << " then "; then_branch->print(out);
        out << " else "; else_branch->print(out);
        out << " fi";
    }
};

struct WhileExpr : Expr {
    ExprPtr condition, body;
    WhileExpr(ExprPtr condition, ExprPtr body)
        : condition(std::move(condition)), body(std::move(body)) {}
    void print(std::ostream& out) const override {
        out << "while "; condition->print(out);
        out << " loop "; body->print(out);
        out << " pool";
    }
};

struct BlockExpr : Expr {
    ExprList expressions;
    explicit BlockExpr(ExprList expressions) : expressions(std::move(expressions)) {}
    void print(std::ostream& out) const override {
        out << "{ ";
        for (const auto& expression : expressions) {
            expression->print(out);
            out << "; ";
        }
        out << "}";
    }
};

struct NewExpr : Expr {
    std::string type;
    explicit NewExpr(std::string type) : type(std::move(type)) {}
    void print(std::ostream& out) const override { out << "new " << type; }
};

struct DispatchExpr : Expr {
    ExprPtr object;
    std::string method;
    ExprList arguments;
    DispatchExpr(ExprPtr object, std::string method, ExprList arguments)
        : object(std::move(object)), method(std::move(method)),
          arguments(std::move(arguments)) {}
    void print(std::ostream& out) const override {
        object->print(out); out << "." << method << "(";
        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (i) out << ", ";
            arguments[i]->print(out);
        }
        out << ")";
    }
};

struct StaticDispatchExpr : Expr {
    ExprPtr object;
    std::string dispatch_type, method;
    ExprList arguments;
    StaticDispatchExpr(ExprPtr object, std::string dispatch_type,
                       std::string method, ExprList arguments)
        : object(std::move(object)), dispatch_type(std::move(dispatch_type)),
          method(std::move(method)), arguments(std::move(arguments)) {}
    void print(std::ostream& out) const override {
        object->print(out); out << "@" << dispatch_type << "." << method << "(";
        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (i) out << ", ";
            arguments[i]->print(out);
        }
        out << ")";
    }
};

struct SelfDispatchExpr : Expr {
    std::string method;
    ExprList arguments;
    SelfDispatchExpr(std::string method, ExprList arguments)
        : method(std::move(method)), arguments(std::move(arguments)) {}
    void print(std::ostream& out) const override {
        out << method << "(";
        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (i) out << ", ";
            arguments[i]->print(out);
        }
        out << ")";
    }
};

struct LetBinding : ASTNode {
    LetBinding() = default;
    std::string name, type;
    ExprPtr initializer;
    LetBinding(std::string name, std::string type, ExprPtr initializer = nullptr)
        : name(std::move(name)), type(std::move(type)),
          initializer(std::move(initializer)) {}
};

using LetList = std::vector<LetBinding>;

struct LetExpr : Expr {
    LetList bindings;
    ExprPtr body;
    LetExpr(LetList bindings, ExprPtr body)
        : bindings(std::move(bindings)), body(std::move(body)) {}
    void print(std::ostream& out) const override {
        out << "let ";
        for (std::size_t i = 0; i < bindings.size(); ++i) {
            if (i) out << ", ";
            out << bindings[i].name << " : " << bindings[i].type;
            if (bindings[i].initializer) {
                out << " <- ";
                bindings[i].initializer->print(out);
            }
        }
        out << " in ";
        body->print(out);
    }
};

struct CaseBranch : ASTNode {
    CaseBranch() = default;
    std::string name, type;
    ExprPtr body;
    CaseBranch(std::string name, std::string type, ExprPtr body)
        : name(std::move(name)), type(std::move(type)), body(std::move(body)) {}
};

using CaseList = std::vector<CaseBranch>;

struct CaseExpr : Expr {
    ExprPtr expression;
    CaseList branches;
    CaseExpr(ExprPtr expression, CaseList branches)
        : expression(std::move(expression)), branches(std::move(branches)) {}
    void print(std::ostream& out) const override {
        out << "case "; expression->print(out); out << " of ";
        for (const auto& branch : branches) {
            out << branch.name << " : " << branch.type << " => ";
            branch.body->print(out);
            out << "; ";
        }
        out << "esac";
    }
};
