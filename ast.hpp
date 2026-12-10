
#pragma once

#include <memory>
#include <string>
#include <vector>

// =====================================================
// Base AST node definitions
// =====================================================

struct ASTNode {
    virtual ~ASTNode() = default;
};

// Every expression is represented by a shared pointer.
struct Expr : ASTNode {
    virtual ~Expr() = default;
};

using ExprPtr = std::shared_ptr<Expr>;

// =====================================================
// Program structure
// =====================================================

struct Program : ASTNode {
    std::vector<std::shared_ptr<struct ClassDef>> classes;
};

struct ClassDef : ASTNode {
    std::string name;
    std::string parent;
    std::vector<std::shared_ptr<struct Feature>> features;

    ClassDef(
        const std::string& name,
        const std::string& parent
    ) : name(name), parent(parent) {}
};

// =====================================================
// Features: Attributes and Methods
// =====================================================

struct Feature : ASTNode {
    virtual ~Feature() = default;
};

struct Attribute : Feature {
    std::string name;
    std::string type;
    ExprPtr initializer;

    Attribute(
        const std::string& name,
        const std::string& type,
        ExprPtr initializer = nullptr
    ) : name(name), type(type),
        initializer(std::move(initializer)) {}
};

struct Formal : ASTNode {
    std::string name;
    std::string type;

    Formal(
        const std::string& name,
        const std::string& type
    ) : name(name), type(type) {}
};

struct Method : Feature {
    std::string name;
    std::string return_type;
    std::vector<Formal> formals;
    ExprPtr body;

    Method(
        const std::string& name,
        const std::string& return_type,
        std::vector<Formal> formals,
        ExprPtr body
    ) : name(name),
        return_type(return_type),
        formals(std::move(formals)),
        body(std::move(body)) {}
};

// =====================================================
// Basic expressions
// =====================================================

struct Identifier : Expr {
    std::string name;

    explicit Identifier(const std::string& name)
        : name(name) {}
};

struct IntegerLiteral : Expr {
    int value;

    explicit IntegerLiteral(int value)
        : value(value) {}
};

struct StringLiteral : Expr {
    std::string value;

    explicit StringLiteral(const std::string& value)
        : value(value) {}
};

struct BooleanLiteral : Expr {
    bool value;

    explicit BooleanLiteral(bool value)
        : value(value) {}
};

// =====================================================
// Assignment
// =====================================================

struct Assignment : Expr {
    std::string name;
    ExprPtr value;

    Assignment(
        const std::string& name,
        ExprPtr value
    ) : name(name), value(std::move(value)) {}
};

// =====================================================
// Binary operations
// =====================================================

enum class BinaryOperator {
    ADD,
    SUB,
    MUL,
    DIV,
    LT,
    LE,
    EQ
};

struct BinaryExpr : Expr {
    BinaryOperator op;
    ExprPtr left;
    ExprPtr right;

    BinaryExpr(
        BinaryOperator op,
        ExprPtr left,
        ExprPtr right
    ) : op(op),
        left(std::move(left)),
        right(std::move(right)) {}
};

// =====================================================
// Unary operations
// =====================================================

enum class UnaryOperator {
    NEGATE,
    NOT,
    ISVOID
};

struct UnaryExpr : Expr {
    UnaryOperator op;
    ExprPtr operand;

    UnaryExpr(
        UnaryOperator op,
        ExprPtr operand
    ) : op(op), operand(std::move(operand)) {}
};

// =====================================================
// Conditional expression
// =====================================================

struct IfExpr : Expr {
    ExprPtr condition;
    ExprPtr then_branch;
    ExprPtr else_branch;

    IfExpr(
        ExprPtr condition,
        ExprPtr then_branch,
        ExprPtr else_branch
    ) : condition(std::move(condition)),
        then_branch(std::move(then_branch)),
        else_branch(std::move(else_branch)) {}
};

// =====================================================
// While loop
// =====================================================

struct WhileExpr : Expr {
    ExprPtr condition;
    ExprPtr body;

    WhileExpr(
        ExprPtr condition,
        ExprPtr body
    ) : condition(std::move(condition)),
        body(std::move(body)) {}
};

// =====================================================
// Blocks
// =====================================================

struct BlockExpr : Expr {
    std::vector<ExprPtr> expressions;
};

// =====================================================
// Object creation
// =====================================================

struct NewExpr : Expr {
    std::string type;

    explicit NewExpr(const std::string& type)
        : type(type) {}
};

// =====================================================
// Method dispatch
// =====================================================

struct DispatchExpr : Expr {
    ExprPtr object;
    std::string method;
    std::vector<ExprPtr> arguments;

    DispatchExpr(
        ExprPtr object,
        const std::string& method,
        std::vector<ExprPtr> arguments
    ) : object(std::move(object)),
        method(method),
        arguments(std::move(arguments)) {}
};

struct StaticDispatchExpr : Expr {
    ExprPtr object;
    std::string dispatch_type;
    std::string method;
    std::vector<ExprPtr> arguments;

    StaticDispatchExpr(
        ExprPtr object,
        const std::string& dispatch_type,
        const std::string& method,
        std::vector<ExprPtr> arguments
    ) : object(std::move(object)),
        dispatch_type(dispatch_type),
        method(method),
        arguments(std::move(arguments)) {}
};

struct SelfDispatchExpr : Expr {
    std::string method;
    std::vector<ExprPtr> arguments;

    SelfDispatchExpr(
        const std::string& method,
        std::vector<ExprPtr> arguments
    ) : method(method),
        arguments(std::move(arguments)) {}
};

// =====================================================
// Let expression
// =====================================================

struct LetBinding : ASTNode {
    std::string name;
    std::string type;
    ExprPtr initializer;

    LetBinding(
        const std::string& name,
        const std::string& type,
        ExprPtr initializer = nullptr
    ) : name(name),
        type(type),
        initializer(std::move(initializer)) {}
};

struct LetExpr : Expr {
    std::vector<LetBinding> bindings;
    ExprPtr body;

    LetExpr(
        std::vector<LetBinding> bindings,
        ExprPtr body
    ) : bindings(std::move(bindings)),
        body(std::move(body)) {}
};

// =====================================================
// Case expression
// =====================================================

struct CaseBranch : ASTNode {
    std::string name;
    std::string type;
    ExprPtr body;

    CaseBranch(
        const std::string& name,
        const std::string& type,
        ExprPtr body
    ) : name(name),
        type(type),
        body(std::move(body)) {}
};

struct CaseExpr : Expr {
    ExprPtr expression;
    std::vector<CaseBranch> branches;

    CaseExpr(
        ExprPtr expression,
        std::vector<CaseBranch> branches
    ) : expression(std::move(expression)),
        branches(std::move(branches)) {}
};

