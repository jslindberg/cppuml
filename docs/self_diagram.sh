#!/bin/bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

detect_native_cppuml() {
	platform="$(uname -s)"
	case "$platform" in
		Darwin)
			expected_format="Mach-O"
			preferred_dir="$PROJECT_ROOT/build-macos"
			;;
		Linux)
			expected_format="ELF"
			preferred_dir="$PROJECT_ROOT/build-linux"
			;;
		*)
			echo "Unsupported platform: $platform" >&2
			return 1
			;;
	esac

	for candidate in \
		"$preferred_dir/cppuml" \
		"$PROJECT_ROOT/build/cppuml" \
		"$PROJECT_ROOT/build-macos/cppuml" \
		"$PROJECT_ROOT/build-linux/cppuml"
	do
		if [ -f "$candidate" ] && file "$candidate" 2>/dev/null | grep -q "$expected_format"; then
			printf '%s\n' "$candidate"
			return 0
		fi
	done

	echo "No native cppuml executable found for $platform" >&2
	return 1
}

detect_llvm_prefix() {
	local brew_candidates=()
	local brew_cmd prefix

	if [ "$(uname -s)" = "Darwin" ] && [ "$(uname -m)" = "arm64" ] && [ -x /opt/homebrew/bin/brew ]; then
		brew_candidates+=(/opt/homebrew/bin/brew)
	fi

	if [ -x /usr/local/bin/brew ]; then
		brew_candidates+=(/usr/local/bin/brew)
	fi

	brew_candidates+=(brew)

	for brew_cmd in "${brew_candidates[@]}"; do
		for candidate in llvm@21 llvm; do
			if prefix="$("$brew_cmd" --prefix "$candidate" 2>/dev/null)"; then
				printf '%s\n' "$prefix"
				return 0
			fi
		done
	done

	echo "No supported Homebrew LLVM installation found (tried llvm@21, llvm)." >&2
	return 1
}

validate_llvm_architecture() {
	local llvm_prefix="$1"
	local machine_arch llvm_arch

	machine_arch="$(uname -m)"

	if [ "$(uname -s)" != "Darwin" ] || [ "$machine_arch" != "arm64" ]; then
		return 0
	fi

	llvm_arch="$(file "$llvm_prefix/bin/clang" 2>/dev/null | awk '{print $NF}')"

	if [ "$llvm_arch" != "arm64" ]; then
		echo "Refusing to use non-native LLVM toolchain on Apple Silicon: $llvm_prefix/bin/clang is $llvm_arch." >&2
		echo "Install arm64 Homebrew LLVM under /opt/homebrew and rerun this script." >&2
		return 1
	fi
}

validate_compilation_database_architecture() {
	local compilation_database_dir="$1"
	local machine_arch compiler_path compiler_arch

	machine_arch="$(uname -m)"

	if [ "$(uname -s)" != "Darwin" ] || [ "$machine_arch" != "arm64" ]; then
		return 0
	fi

	compiler_path="$(
		sed -n 's/.*"command": "\([^ ]*\).*/\1/p' "$compilation_database_dir/compile_commands.json" | head -n 1
	)"

	if [ -z "$compiler_path" ]; then
		return 0
	fi

	compiler_arch="$(file "$compiler_path" 2>/dev/null | awk '{print $NF}')"

	if [ "$compiler_arch" != "arm64" ]; then
		echo "Refusing to use non-native compilation database on Apple Silicon: $compiler_path is $compiler_arch." >&2
		echo "Regenerate compile_commands.json with arm64 LLVM under /opt/homebrew and rerun this script." >&2
		return 1
	fi
}

detect_compilation_database_dir() {
	for candidate in \
		"$PROJECT_ROOT/build-macos/compile_commands.json" \
		"$PROJECT_ROOT/build-linux/compile_commands.json" \
		"$PROJECT_ROOT/build/compile_commands.json"
	do
		if [ -f "$candidate" ]; then
			printf '%s\n' "$(dirname "$candidate")"
			return 0
		fi
	done

	return 1
}

build_fallback_clang_args() {
	platform="$(uname -s)"

	case "$platform" in
		Darwin)
			local sdk_path llvm_prefix clang_resource_dir

			sdk_path="$(xcrun --show-sdk-path 2>/dev/null)" || {
				echo "Unable to determine the active macOS SDK path via xcrun." >&2
				return 1
			}

			llvm_prefix="$(detect_llvm_prefix)" || return 1
			validate_llvm_architecture "$llvm_prefix" || return 1

			if [ -x "$llvm_prefix/bin/clang++" ]; then
				clang_resource_dir="$("$llvm_prefix/bin/clang++" -print-resource-dir 2>/dev/null)"
			else
				echo "No clang++ executable found under $llvm_prefix/bin." >&2
				return 1
			fi

			if [ -z "$clang_resource_dir" ]; then
				echo "Unable to determine the Clang resource directory from $llvm_prefix/bin/clang++." >&2
				return 1
			fi

			FALLBACK_CLANG_ARGS=(
				-I "$PROJECT_ROOT/inc"
				-I "$PROJECT_ROOT/support/UMLMetamodel"
				-I "$llvm_prefix/include"
				-isysroot "$sdk_path"
				-isystem "$llvm_prefix/include/c++/v1"
				-resource-dir "$clang_resource_dir"
				-isystem "$clang_resource_dir/include"
				-isystem "$sdk_path/usr/include"
				-std=gnu++2b
				-fparse-all-comments
				-debug
			)
			;;
		Linux)
			FALLBACK_CLANG_ARGS=(
				-I "$PROJECT_ROOT/inc"
				-I "$PROJECT_ROOT/support/UMLMetamodel"
				-I /usr/lib/llvm-18/include
				-std=gnu++2b
				-fparse-all-comments
				-debug
			)
			;;
		*)
			echo "Unsupported platform: $platform" >&2
			return 1
			;;
	esac
}

CPPUML_BIN="$(detect_native_cppuml)"

if COMPILATION_DATABASE_DIR="$(detect_compilation_database_dir)"; then
	validate_compilation_database_architecture "$COMPILATION_DATABASE_DIR" || exit 1
	USE_COMPILATION_DATABASE=true
	echo "Using compilation database mode: $COMPILATION_DATABASE_DIR/compile_commands.json"
else
	USE_COMPILATION_DATABASE=false
	build_fallback_clang_args
	echo "Using manual fallback mode: derived compiler arguments"
fi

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

run_cppuml() {
	if [ "$USE_COMPILATION_DATABASE" = true ]; then
		"$CPPUML_BIN" -p "$COMPILATION_DATABASE_DIR" "$@"
	else
		"$CPPUML_BIN" "$@" -- "${FALLBACK_CLANG_ARGS[@]}"
	fi
}

echo First Test "===================================================================================================="
run_cppuml --diagram=class \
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
	"$PROJECT_ROOT"/src/*.cpp

echo Second Test "===================================================================================================="
run_cppuml --parentchild=TreeParserInheritance.txt=TreeParserVisitor,TreeParserConsumer,TreeParserAction \
	--class=TreeParserVisitor.txt=TreeParserVisitor \
	--class=NamespaceList.txt=NamespaceList,TreeParserVisitor \
	--sequence=ExportSequence.txt=PlantUMLExporter::writeUML \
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
	"$PROJECT_ROOT"/src/*.cpp
