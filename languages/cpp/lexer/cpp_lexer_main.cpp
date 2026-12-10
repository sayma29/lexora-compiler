
#include <iostream>
#include <cstdio>

#include "../parser/cpp_parser.tab.hpp"
#include "../parser/cpp_parser.h"
#include "../ast/cpp_ast.h"
#include "../symbol_table/cpp_symbol_table.h"
#include "../semantic/cpp_semantic.h"
#include "../tac/cpp_tac.h"

extern FILE *yyin;
extern CPPNode *cpp_root;
int yyparse(void);

int main(int argc, char *argv[]) {
    std::cout << "Lexora C++ Compiler\n";
    std::cout << "===================\n";

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source-file>\n";
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (!yyin) {
        perror("Cannot open source file");
        return 1;
    }

    std::cout << "\nSyntax Analysis\n";
    std::cout << "---------------\n";

    if (yyparse() != 0) {
        std::cout << "Syntax Analysis: FAILED\n";
        fclose(yyin);
        return 1;
    }

    fclose(yyin);
    std::cout << "Syntax Analysis: SUCCESS\n";

    std::cout << "\nAbstract Syntax Tree (AST)\n";
    std::cout << "-------------------------\n";

    CPPASTNode *ast = cpp_ast_from_parser(cpp_root);
    cpp_ast_print(ast, 0);

    CPPSymbolTable symbol_table;

    if (!cpp_semantic_analyze(cpp_root, &symbol_table)) {
        cpp_symbol_table_print(&symbol_table);
        std::cout << "\nTAC Generation skipped due to semantic errors.\n";
        cpp_ast_free(ast);
        return 1;
    }

    cpp_symbol_table_print(&symbol_table);

    CPPTACProgram tac_program;
    cpp_generate_tac(cpp_root, &tac_program);
    cpp_tac_print(&tac_program);

    cpp_ast_free(ast);

    std::cout << "\nLexora C++ compilation pipeline completed.\n";
    return 0;
}
