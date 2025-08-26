#include <fstream>
#include <iostream>
#include <string>
#include "code_generator.h"
#include "parser.h"
#include "tokenizer.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    try
    {

        string inputFileName = argv[1];
        string outputFileName("output.asm");

        ifstream inputFile(inputFileName);
        if (!inputFile.is_open())
        {
            cerr << "Error: Could not open input file: " << inputFileName << std::endl;
            return 1;
        }

        string source;
        string line;
        while (std::getline(inputFile, line))
        {
            source += line + "\n";
        }

        inputFile.close();
        //  std::cout<<"calling here3"<<std::endl;
        vector<Token> tokens = Tokenizer().Tokenize(source);
        Parser parser(tokens);
        //  std::cout<<"calling here2"<<std::endl;
        vector<FuncDecl> ast = parser.Parse();
        CodeGenerator generator;
        //    std::cout<<"calling here"<<std::endl;
        string assembly = generator.Generate(ast);
        //  cout << "Generated NASM 64-bit assembly\n";
        // Output the generated assembly code to a file
        ofstream outputFile(outputFileName);
        if (!outputFile.is_open())
        {
            cerr << "Error: Could not open output file: " << outputFileName << endl;
            return 1;
        }
        //  std::cout << assembly << std::endl;
        outputFile << assembly << endl;
        outputFile.close();

        // system("nasm -f win64 output.asm -o output.obj");
        system("nasm -f win64 -o output.obj output.asm");
        //     system("gcc output.obj -o output.exe");
        system("gcc output.obj -o output.exe -lkernel32 -lmsvcrt -Wl,--subsystem,console");
        system("cmd /c output.exe");
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}