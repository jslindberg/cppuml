#!/bin/bash
# Copyright (C) 2026 Jon S. Lindberg
#
# This file is part of cppuml.
#
# cppuml is free software: you can redistribute it and/or modify it under the
# terms of the GNU Lesser General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your option)
# any later version.
#
# cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
# A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
# details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with cppuml. If not, see <https://www.gnu.org/licenses/>.
#


set -eu

script_dir="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
repo_dir="$(dirname "$script_dir")"
output_dir="$script_dir/output"

mkdir -p "$output_dir"

detect_native_cppuml() {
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

cppuml_bin="$(detect_native_cppuml)"

source_file="$script_dir/parser_fixture.cpp"
common_args=(
    "$source_file"
    --
    -I "$script_dir"
    -std=gnu++2b
    -fparse-all-comments
)

echo "Fixture Test 1 ================================================================================================"
"$cppuml_bin" --diagram=class \
    --draw-comments \
    --include-location-comments \
    --include-typedef-comments \
    --draw-packages \
    --generalization-visibility=all \
    --classes=testbed::core::Base,testbed::core::PublicEngine,testbed::relations::Aggregator,testbed::templates::Buffer,testbed::sequences::Coordinator \
    --output="$output_dir/class_fixture.txt" \
    "${common_args[@]}"

echo "Fixture Test 2 ================================================================================================"
"$cppuml_bin" --diagram=class \
    --diagram=sequence \
    --classes=testbed::core::PublicEngine,testbed::relations::Aggregator,testbed::sequences::Coordinator \
    --functions=testbed::entry::run_all,testbed::sequences::Coordinator::orchestrate \
    --draw-comments \
    --include-location-comments \
    --include-call-location-comments \
    --include-block-location-comments \
    --enable-autonumber \
    --operation-templates \
    --operation-parameters \
    --operation-names \
    --operation-qualify-parameters \
    --sequence-object-templates \
    --qualify-expr-callees \
    --simple-sequence-objects \
    --scale-diagram=0.85 \
    --max-descent=4 \
    --no-draw-function=testbed::sequences::variadic_passthrough \
    --no-descend-function=testbed::sequences::recursive_probe \
    --xclass=testbed::sequences::LocalOnly \
    --output="$output_dir/mixed_fixture.txt" \
    "${common_args[@]}"

echo "Fixture Test 3 ================================================================================================"
"$cppuml_bin" --class="$output_dir/focused_class.txt=testbed::core::PublicEngine,testbed::relations::Aggregator,testbed::templates::Holder" \
    --ancestor="$output_dir/ancestors.txt=testbed::core::PublicEngine" \
    --descendant="$output_dir/descendants.txt=testbed::core::Base" \
    --parentchild="$output_dir/parentchild.txt=testbed::core::Base,testbed::core::PublicEngine,testbed::core::HiddenEngine" \
    --sequence="$output_dir/sequence.txt=testbed::entry::run_all,testbed::othernamespace::run_all" \
    --draw-comments \
    --include-location-comments \
    --include-typedef-comments \
    --no-draw-create \
    --hide-dependencies \
    --simple-types \
    --utility-pseudoclass=FixtureUtilities \
    --operator-pseudoclass=FixtureOperators \
    --functions=testbed::sequences::Coordinator::orchestrate \
    --classes=testbed::sequences::Coordinator \
    "${common_args[@]}"
