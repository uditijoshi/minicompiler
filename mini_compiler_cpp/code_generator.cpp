#include "code_generator.h"
#include <iostream>
#include <sstream>

string CodeGenerator::EscapeString(const string &s)
{
    string escaped("");
    for (char c : s)
    {
        if (c == '\\')
            escaped += "\\\\";
        else if (c == '\"')
            escaped += "\\\"";
        else if (c == '\n')
            escaped += "\\n";
        else
            escaped += c;
    }
    return escaped;
}

string CodeGenerator::GenerateExprValue(const BinaryExpr &val)
{
    //   std::cout << "calling generate expr value" << std::endl;
    double leftNum = get<NumberLiteral>(val.left).value;
    double rightNum = get<NumberLiteral>(val.right).value;
    string code = "mov rax, " + to_string((int64_t)leftNum) + "\n";
    if (val.op == "+")
    {
        code += "add rax, " + to_string((int64_t)(rightNum)) + "\n";
    }
    else if (val.op == "-")
    {
        code += "sub rax, " + to_string((int64_t)(rightNum)) + "\n";
    }
    else if (val.op == "*")
    {
        code += "imul rax, " + to_string((int64_t)(rightNum)) + "\n";
    }
    else if (val.op == "/")
    {
        const string right = to_string((int64_t)(rightNum));
        if (right == "0")
        {
            throw runtime_error("Invalid divisor.");
        }
        code += "mov rbx, " + right + "\n";
        code += "xor rdx, rdx\n";
        code += "idiv rbx\n";
    }
    return code;
}

string CodeGenerator::GenerateValue(const Value &val, string &labelOut)
{
    // std::cout << "calling generate value" << std::endl;
    if (holds_alternative<NumberLiteral>(val))
    {
        double num = get<NumberLiteral>(val).value;
        // std::cout << "number " << num << std::endl;
        return "    mov rax, " + to_string((int64_t)num) + "\n";
    }
    else if (holds_alternative<StringLiteral>(val))
    {
        string str = get<StringLiteral>(val).value;
        // std::cout << "string " << str << std::endl;
        string label = "str_" + to_string(mStringCounter++);
        labelOut = label;
        mStringLiterals.push_back(str);
        return "    lea rax, [rel " + label + "]\n";
    }
    else if (holds_alternative<Identifier>(val))
    {
        string var = get<Identifier>(val).name;
        // std::cout << "identifier " << var << std::endl;
        return "    mov rax, [rel var_" + var + "]\n";
    }
    throw runtime_error("Unknown value type");
}

string CodeGenerator::Generate(const vector<FuncDecl> &functions)
{
    stringstream ss;
    ss << "section .text\n";
    ss << "extern printf\n";
    ss << "extern ExitProcess\n";
    ss << "global main\n\n";

    for (const auto &func : functions)
    {
        //        std::cout<<"hereBRO "<<func.name.name<<std::endl;
        // Prologue
        if (func.name.name == "main")
        {
            ss << "main:\n";
            ss << "    push rbp\n";
            ss << "    mov rbp, rsp\n";
            ss << "    sub rsp, 32\n"; // shadow space
        }
        for (const auto &func : func.body)
        {
            if (holds_alternative<PrintStmt>(func.stmt))
            {
                const PrintStmt &print = get<PrintStmt>(func.stmt);
                if (print.args.empty())
                    continue;

                Value format = print.args[0];
                if (!holds_alternative<StringLiteral>(format))
                    throw runtime_error("First argument to printf must be a format string");

                string fmt = get<StringLiteral>(format).value;
                string fmtLabel = "str_fmt_" + to_string(mStringLiterals.size());
                mStringLiterals.push_back(fmt);
                ss << "    lea rcx, [rel " << fmtLabel << "]\n"; // Format string in RCX

                vector<string> regs = {"rdx", "r8", "r9"};
                size_t argIndex = 1;
                for (size_t i = 0; i < print.args.size() - 1 && i < regs.size(); ++i, ++argIndex)
                {
                    string tempLabel;
                    ss << GenerateValue(print.args[argIndex], tempLabel);
                    ss << "    mov " << regs[i] << ", rax\n"; // Load argument into correct register
                    if (!tempLabel.empty())
                        mStringLiterals.push_back(get<StringLiteral>(print.args[argIndex]).value);
                }
                ss << "    xor eax, eax\n"; // Clear eax as no floating-point args
                ss << "    call printf\n";
            }
            else if (holds_alternative<VarDecl>(func.stmt))
            {
                const VarDecl &var = get<VarDecl>(func.stmt);
                string varName = var.name.name;
                string label;
                string code;
                if (holds_alternative<BinaryExpr>(var.value))
                {
                    code = GenerateExprValue(get<BinaryExpr>(var.value));
                }
                else
                {
                    code = GenerateValue(get<Value>(var.value), label);
                }
                ss << code;
                ss << "    mov [rel var_" << varName << "], rax\n"; // Store value in variable
                mVariables[varName] = 1;
            }
        }
        if (func.name.name == "main")
        {
            ss << "    xor ecx, ecx\n"; // Exit code 0
            ss << "    call ExitProcess\n";
        }
    }

    // .data section
    stringstream data;
    data << "section .data\n";
    int strId = 0;
    for (const string &s : mStringLiterals)
    {
        data << "str_fmt_" << strId++ << ": db \"" << EscapeString(s) << "\", 0\n";
    }
    // data << "format_string: db \"%s\", 10, 0\n";  // Format for strings
    // data << "format_number: db \"%ld\", 10, 0\n"; // Format for long numbers (64-bit)

    for (const auto &pair : mVariables)
    {
        data << "var_" << pair.first << ": dq 0\n"; // Declare variables
    }

    return data.str() + ss.str();
}