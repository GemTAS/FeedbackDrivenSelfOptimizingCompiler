#!/bin/bash
echo "Building Compiler..."
g++ -std=c++17 src/main.cpp src/frontend/lexer.cpp src/frontend/parser.cpp src/frontend/ast.cpp src/ir/ir_builder.cpp src/ir/ir_node.cpp src/ir/ir_printer.cpp src/backend/codegen.cpp src/backend/optimizer.cpp -o compiler.exe

echo "Running Compiler on sample.lang..."
./compiler.exe sample.lang

echo "Compiling generated C code with Profiler Runtime..."
gcc output.c src/runtime/profiler_runtime.c -Isrc/runtime -o sample.exe

echo "Running Compiled Sample..."
./sample.exe

echo "Profile output (profile.txt):"
cat profile.txt
