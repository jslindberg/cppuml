#!/bin/bash

detect_native_cppuml() {
	platform="$(uname -s)"
	case "$platform" in
		Darwin)
			expected_format="Mach-O"
			preferred_dir="../build-macos"
			;;
		Linux)
			expected_format="ELF"
			preferred_dir="../build-linux"
			;;
		*)
			echo "Unsupported platform: $platform" >&2
			return 1
			;;
	esac

	for candidate in \
		"$preferred_dir/cppuml" \
		../build/cppuml \
		../build-macos/cppuml \
		../build-linux/cppuml
	do
		if [ -f "$candidate" ] && file "$candidate" 2>/dev/null | grep -q "$expected_format"; then
			printf '%s\n' "$candidate"
			return 0
		fi
	done

	echo "No native cppuml executable found for $platform" >&2
	return 1
}

CPPUML_BIN="$(detect_native_cppuml)"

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
"$CPPUML_BIN" --diagram=class \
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
	-I ../support/UMLMetamodel \
	-I /usr/lib/llvm-18/include \
	-std=gnu++2b \
	-fparse-all-comments \
	-debug

echo Second Test "===================================================================================================="
"$CPPUML_BIN" --parentchild=TreeParserInheritance.txt=TreeParserVisitor,TreeParserConsumer,TreeParserAction \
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
	--no-operation-block=clang::RecursiveASTVisitor \
	--max-descent=2 \
	--scale-diagram=0.75 \
	--ignore-macro=LOG4CXX \
	../src/*.cpp \
	-- -I ../inc \
	-I ../support/UMLMetamodel \
	-I /usr/lib/llvm-18/include \
	-std=gnu++2b \
	-fparse-all-comments \
	-debug
