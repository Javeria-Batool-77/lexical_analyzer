#include "Lexer.h"

#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char* argv[]) {
    std::string inputPath = argc > 1 ? argv[1] : "input.txt";
    std::string outputPath = argc > 2 ? argv[2] : "output.txt";

    std::ifstream in(inputPath);
    if (!in.is_open()) {
        std::cerr << "Failed to open input file: " << inputPath << std::endl;
        return 1;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string source = buffer.str();
    in.close();

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::ofstream out(outputPath);
    if (!out.is_open()) {
        std::cerr << "Failed to open output file: " << outputPath << std::endl;
        return 1;
    }

    for (const auto& tok : tokens) {
        out << tok.lexeme << "\t\t" << tokenTypeName(tok.type)
            << "\t\t" << tok.line << ":" << tok.column << "\n";
    }

    std::cout << "Tokenization complete. Output written to " << outputPath << std::endl;
    return 0;
}
