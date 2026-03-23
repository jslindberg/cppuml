#!/bin/bash

args_array=("TreeParserVisitor" \
	"TreeParserConsumer" \
	"TreeParserAction" \
	"UMLConfig" \
	"UMLExporter"
)

for arg in "$@"; do
	args_array+=("$arg")
done

diagrammed_classes=$(IFS=,; echo "${args_array[*]}")

echo First Test "===================================================================================================="
../build/cppuml --diagram=class \
	--draw-comments \
	--include-location-comments \
	--enable-autonumber \
	--classes=$diagrammed_classes \
	--functions=VisitCXXRecordDecl \
	--output=self_diagram.txt \
	--skip-std-objects \
	--no-draw-function=UMLConfig,llvm,clang \
	--no-descend-function=log4cxx \
	--max-descent=2 \
	--scale-diagram=0.75 \
	--ignore-macro=LOG4CXX \
	--public-only \
	../src/*.cpp \
	-- -I ../inc \
	-I ../../../../Documents/TestUMLOutput \
	-I /usr/lib/llvm-18/include \
	-std=gnu++2b \
	-fparse-all-comments \
	-debug

echo Second Test "===================================================================================================="
../build/cppuml --parentchild=TreeParserInheritance.txt=TreeParserVisitor,TreeParserConsumer,TreeParserAction \
	--class=TreeParserVisitor.txt=TreeParserVisitor \
	--class=NamespaceList.txt=NamespaceList,TreeParserVisitor \
	--sequence=ExportSequence.txt=UMLExporter::writeUML \
	--draw-comments \
	--include-location-comments \
	--include-typedef-comments \
	--enable-autonumber \
	--classes=UMLConfig \
	--skip-std-objects \
	--no-draw-function=UMLConfig,llvm,clang \
	--no-descend-function=log4cxx \
	--no-operation-block=clang::RecursiveASTVisitor,UMLConfig \
	--max-descent=2 \
	--scale-diagram=0.75 \
	--ignore-macro=LOG4CXX \
	--public-only \
	../src/*.cpp \
	-- -I ../inc \
	-I ../../../../Documents/TestUMLOutput \
	-I /usr/lib/llvm-18/include \
	-std=gnu++2b \
	-fparse-all-comments \
	-debug
