#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

#include "lexer.h"

using namespace std;

double primary(){
    Token number = ts.get();

    switch (number.type){
        case 'n':
        return number.value;

        case 'v': {
            Variable* found = Variable::isDeclared(number.name);
            if (!found) error("Variable not defined.");
            return found->value;
        }

        case '-':
            return -primary();

        case '(': {
            double exp = expression();
            Token close = ts.get();
            if (close.type != ')'){
                ts.unget(close);
                error("Missing closing brackets.");
            }
            return exp;
        }

        default:
            ts.unget(number);
            error("Wrong Primary.");
    }
}

double term(){
    double left = primary();

    while (true){
        Token op = ts.get();

        if (op.type == '*'){
            left *= primary();
        } else if (op.type == '/'){
            double right = primary();
            if (right == 0.0) error("Division by zero");
            left /= right;
        } else {
            ts.unget(op);
            return left;
        }

        if (op.type != '/' && op.type != '*'){
            error("Expected + or - in expression");
        }
    }
}

double expression(){
    double left = term();

    while (true){
        Token op = ts.get();

        if (op.type == '+'){
            left += term();
        } else if (op.type == '-'){
            left -= term();
        } else {
            ts.unget(op);
            return left;
        }
    }
}

double assignment(){
    Token left = ts.get();
    double value;

    if (left.type != variable) error("Name expected in assignment");

    string varName = left.name;

    if (ts.get().type != '=') error("'=' expected in declaration");

    value = expression();

    Variable(varName, value);

    return value;
}

double statement(){
    Token t = ts.get();
    double value;

    switch (t.type) {
    case let:
        value = assignment();
        break;
    default:
        ts.unget(t);
        value = expression();
        break;
    }

    Token semi_colon = ts.get();
    if (semi_colon.type != ';') {
        ts.unget(semi_colon);
        error("Missing ';'.");
    }
    return value;
}

void calculate(ostream& out){
    while (true){
        Token t = ts.get();
        if (t.type == end_of_input) return;
        ts.unget(t);
 
        try {
            double result = statement();
            out << "= " << result << '\n';
        } catch (const runtime_error& e){
            out << "= Error: " << e.what() << '\n';
            ts.ignore(';');
        }
    }
}