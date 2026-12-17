#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

#include "lexer.h"
#include "parser.h"

using namespace std;

/*
 Recursive Descent Parser for calculations
 With variable declarations and assignments
*/

// Examples
// let x = 12345
// 4 + (4 * (3 + 5));
// (4 + (4 * 3));
// x - 1000;

// Parser Grammer:
// {} - None, one, or more.
// | - Or
// <a-0> - Range 
//
// Primary = double | Variable | "(" Expression ")" | "-" Primary | "-" Variable
// Term = Primary {("/"|"*") Primary}
// Expression = Term {("-"|"+") Term}
// Statement = Expression; | "let" Variable = Expression;  

int main(int argc, char** argv){
    for (int i = 1; i < argc; ++i){
        vector<string> results;
        string file;
        char* ptr = argv[i];
        
        while (*ptr != '\0'){
            file += *ptr;
            ++ptr;
        }

        ifstream ifs(file);

        if (!ifs){
            cout << "File " << file << " could not be opended.";
            continue; 
        }

        string outName = file;
        size_t dot = outName.rfind('.');
        if (dot != string::npos){
            outName = outName.substr(0, dot);
        }
        outName += "_out.txt";


        ofstream ofs(outName);
        if (!ofs){
            cout << "File " << outName << " could not be created.\n";
            continue;
        }
        
        Variable::vars = vector<Variable>{};
        ts = TokenStream(ifs);

        calculate(ofs);
    }
    return 0;
}