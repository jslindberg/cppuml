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

../build/cppuml --diagram=class \
	--draw-comments \
	--include-location-comments \
	--enable-autonumber \
	--class=$diagrammed_classes \
	--function=VisitCXXRecordDecl \
	-o=self_diagram.txt \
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
	-fparse-all-comments

