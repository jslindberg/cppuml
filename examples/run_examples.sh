#!/bin/bash

set -euo pipefail

script_dir="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
repo_dir="$(dirname "$script_dir")"
output_dir="$script_dir/output"
cppuml_bin=""

detect_native_cppuml() {
    local platform expected_format preferred_dir

    platform="$(uname -s)"
    case "$platform" in
        Darwin)
            expected_format="Mach-O"
            preferred_dir="$repo_dir/build-macos"
            ;;
        Linux)
            expected_format="ELF"
            preferred_dir="$repo_dir/build-linux"
            ;;
        *)
            echo "Unsupported platform: $platform" >&2
            return 1
            ;;
    esac

    for candidate in \
        "$preferred_dir/cppuml" \
        "$repo_dir/build/cppuml" \
        "$repo_dir/build-macos/cppuml" \
        "$repo_dir/build-linux/cppuml"
    do
        if [ -f "$candidate" ] && file "$candidate" 2>/dev/null | grep -q "$expected_format"; then
            printf '%s\n' "$candidate"
            return 0
        fi
    done

    echo "No native cppuml executable found for $platform" >&2
    return 1
}

while [ "$#" -gt 0 ]; do
    case "$1" in
        --cppuml-bin=*)
            cppuml_bin="${1#*=}"
            ;;
        *)
            echo "Unknown argument: $1" >&2
            exit 1
            ;;
    esac
    shift
done

if [ -z "$cppuml_bin" ]; then
    cppuml_bin="$(detect_native_cppuml)"
fi

mkdir -p "$output_dir"

"$cppuml_bin" --diagram=class \
    --classes=sample::model::Engine \
    --draw-comments \
    --output="$output_dir/class_example.txt" \
    "$script_dir/class_example.cpp" -- -I "$script_dir" -std=gnu++2b -fparse-all-comments

"$cppuml_bin" --diagram=sequence \
    --classes=sample::flow::Controller \
    --functions=sample::flow::start \
    --enable-autonumber \
    --output="$output_dir/sequence_example.txt" \
    "$script_dir/sequence_example.cpp" -- -I "$script_dir" -std=gnu++2b -fparse-all-comments

echo "Example outputs written to $output_dir"
