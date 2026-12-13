
#include <fstream>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <filesystem>

#include "../parser/cpp_parser.tab.hpp"
#include "../parser/cpp_parser.h"
#include "../ast/cpp_ast.h"
#include "../symbol_table/cpp_symbol_table.h"
#include "../semantic/cpp_semantic.h"
#include "../tac/cpp_tac.h"

extern FILE *yyin;
extern CPPNode *cpp_root;

int yyparse(void);

namespace fs = std::filesystem;

int main(int argc, char *argv[]) {

    std::cout << "================================\n";
    std::cout << "       LEXORA C++ COMPILER\n";
    std::cout << "================================\n";

    if (argc < 2) {
        std::cout << "Usage: cpp_compiler.exe <source-file>\n";
        return 1;
    }

    fs::path source_path;

    try {
        source_path = fs::absolute(argv[1]);
    }
    catch (const fs::filesystem_error &error) {
        std::cerr << "Path Error: " << error.what() << '\n';
        return 1;
    }

    yyin = fopen(source_path.string().c_str(), "r");

    if (!yyin) {
        perror("Cannot open source file");
        return 1;
    }

    std::cout << "\n[1] Syntax Analysis\n";

    int parse_result = yyparse();

    fclose(yyin);

    if (parse_result != 0) {
        std::cout << "Syntax Analysis: FAILED\n";
        return 1;
    }

    std::cout << "Syntax Analysis: SUCCESS\n";

    std::cout << "\n[2] Abstract Syntax Tree\n";

    CPPASTNode *ast = cpp_ast_from_parser(cpp_root);

    if (ast) {
        cpp_ast_print(ast, 0);
    }

    std::cout << "\n[3] Symbol Table and Semantic Analysis\n";

    std::unique_ptr<CPPSymbolTable> symbol_table(
        new CPPSymbolTable()
    );

    if (!cpp_semantic_analyze(cpp_root, symbol_table.get())) {

        std::cout << "Semantic Analysis: FAILED\n";

        cpp_symbol_table_print(symbol_table.get());

        cpp_ast_free(ast);

        return 1;
    }

    std::cout << "Semantic Analysis: SUCCESS\n";

    cpp_symbol_table_print(symbol_table.get());

    std::cout << "\n[4] Three Address Code (TAC)\n";

    std::unique_ptr<CPPTACProgram> tac_program(
        new CPPTACProgram()
    );

    cpp_generate_tac(cpp_root, tac_program.get());

    cpp_tac_print(tac_program.get());

    cpp_ast_free(ast);

    std::cout << "\n[5] Native C++ Compilation\n";

    fs::path executable_path =
        source_path.parent_path() / "lexora_program.exe";

    std::string compile_command =
        "g++ -std=c++17 \"" +
        source_path.string() +
        "\" -o \"" +
        executable_path.string() +
        "\"";

    int compile_status = std::system(compile_command.c_str());

    if (compile_status != 0) {

        std::cout << "Native Compilation: FAILED\n";

        return 1;
    }

    std::cout << "Native Compilation: SUCCESS\n";

    std::cout << "\n[6] Program Execution\n";
    std::cout << "--------------------\n";

    std::string run_command =
        "\"" + executable_path.string() + "\"";

    int execution_status = std::system(run_command.c_str());

    std::cout << "\n\nExecution finished with status: "
              << execution_status << '\n';

    std::cout << "\n================================\n";
    std::cout << "Lexora Compilation Pipeline Completed\n";
    std::cout << "================================\n";

    return execution_status == 0 ? 0 : 1;
}
