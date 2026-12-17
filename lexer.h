#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

using namespace std;

const char number = 'n';
const char variable = 'v';
const char let = 'l';
const char end_of_input = 'q';

double expression();
double assignment();
double statement();
double primary();
double term();

[[noreturn]] void error(const string& s){
    throw runtime_error(s);
}

struct Token {
    char type;
    double value;
    string name;
    public:
    Token(char type);
    Token(double value);
    Token(string name);
};

Token::Token(char type) : type(type), value(0.0){}

Token::Token(double value) : type(number), value(value){}

Token::Token(string name) : type(variable), name(name){}

struct TokenStream{
    istream* ist;
    Token buffer;
    bool isFull;
    
    public:
    TokenStream(istream& ist);
    Token get();
    void unget(Token t);
    void ignore(char c);
};

TokenStream::TokenStream(istream& ist) : ist(&ist), buffer('\0'), isFull(false){}

Token TokenStream::get(){
    if (isFull){
        isFull = false;
        return buffer;
    } else {
        char t;
        if (!(*ist >> t)) return Token(end_of_input);
        switch(t){
            case '(':
            case ')':
            case '=':
            case ';':
            case '+':
            case '-':
            case '/':
            case '*':
            return Token(t);
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
            double num;
            (*ist).unget();
            (*ist) >> num;
            return Token(num);  
            default:
            if (isalpha(t)){
                string s;
                s += t;
                while( (*ist).get(t) && (isalpha(t) || isdigit(t)) ) s += t;
                if (ist->good()) ist->unget();
                if (s == "let") return Token('l');
                return Token(s);
            }
            error("Bad token");
        }
    }
}

void TokenStream::unget(Token t) {
    buffer = t;
    isFull = true;
}

void TokenStream::ignore(char c) {
    if (isFull && (c == buffer.type)){
        isFull = false;
        return;
    }

    isFull = false;
    char b;

    while ( (*ist) >> b ){
        if (b == c) return;
    }
}

TokenStream ts(cin);

struct Variable{
    string name;
    double value;
    static vector<Variable> vars;

    Variable(string name, double value);
    static Variable* isDeclared(const string& var_name);
};

Variable::Variable(string name, double value) : name(name), value(value){ if (!isDeclared(name)) vars.push_back(*this); }

vector<Variable> Variable::vars;

Variable* Variable::isDeclared(const string& var_name){
    for (auto it = vars.begin(); it != vars.end(); ++it){
        if (it->name == var_name){
            return &(*it);
        }
    }
    return nullptr;
}