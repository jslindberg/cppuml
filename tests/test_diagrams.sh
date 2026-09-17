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

set -euo pipefail

script_dir="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
repo_dir="$(dirname "$script_dir")"
expected_dir="$script_dir/expected"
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
        --output-dir=*)
            output_dir="${1#*=}"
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
rm -f "$output_dir"/*.txt

normalize_class_diagram() {
    local input_file="$1"
    local output_file="$2"

    python3 - "$input_file" "$output_file" <<'PY'
import pathlib
import re
import sys

def normalize_paths(line: str) -> str:
    # Normalize absolute source-location prefixes so the fixture is stable
    # across macOS, Linux, containers, and mounted workspace paths.
    return re.sub(
        r'/[^:\s]*?((?:tests|src|inc|support|docs|examples)/)',
        r'\1',
        line,
    )

lines = [normalize_paths(line) for line in pathlib.Path(sys.argv[1]).read_text().splitlines()]

if len(lines) < 2:
    pathlib.Path(sys.argv[2]).write_text("\n".join(lines) + ("\n" if lines else ""))
    sys.exit(0)

first = lines[0]
last = lines[-1]
middle = sorted(line for line in lines[1:-1] if line.strip())
normalized = "\n".join([first, *middle, last]) + "\n"
pathlib.Path(sys.argv[2]).write_text(normalized)
PY
}

normalize_exact_diagram() {
    local input_file="$1"
    local output_file="$2"

    python3 - "$input_file" "$output_file" <<'PY'
import pathlib
import re
import sys

text = pathlib.Path(sys.argv[1]).read_text()
text = re.sub(
    r'/[^:\s]*?((?:tests|src|inc|support|docs|examples)/)',
    r'\1',
    text,
)

lines = text.splitlines()

footer = []
if lines and lines[-1] == "@enduml":
    footer = [lines[-1]]
    lines = lines[:-1]

if "' ---- Messages ==================================" not in lines:
    pathlib.Path(sys.argv[2]).write_text(text)
    sys.exit(0)

message_index = lines.index("' ---- Messages ==================================")
header = lines[:message_index]
message_marker = lines[message_index]
body = lines[message_index + 1:]

participants = sorted(set(line for line in header if line.startswith("participant ")))
prefix = [line for line in header if not line.startswith("participant ") and line.strip()]

blocks = []
current = []
for line in body:
    if line.startswith("== ") and current:
        blocks.append(current)
        current = [line]
    else:
        current.append(line)
if current:
    blocks.append(current)

def block_key(block):
    for line in block:
        if line.startswith("== "):
            return line
    return block[0] if block else ""

blocks.sort(key=block_key)

normalized_lines = []
normalized_lines.extend(prefix)
if normalized_lines:
    normalized_lines.append("")
normalized_lines.extend(participants)
normalized_lines.append("")
normalized_lines.append(message_marker)
for block in blocks:
    normalized_lines.extend(block)
if footer:
    normalized_lines.append("")
    normalized_lines.extend(footer)

normalized_lines = [line for line in normalized_lines if line.strip()]
normalized = "\n".join(normalized_lines) + "\n"
pathlib.Path(sys.argv[2]).write_text(normalized)
PY
}

check_friend_method_note() {
    local input_file="$1"

    python3 - "$input_file" <<'PY'
import pathlib
import sys

lines = pathlib.Path(sys.argv[1]).read_text().splitlines()
target = [
    "testbed_core_Auditor ..> testbed_core_PublicEngine : <<friend>>",
    "note on link",
    "<<friend>>",
    "testbed::core::Auditor::assist",
    "end note",
]

for index in range(len(lines) - len(target) + 1):
    if lines[index:index + len(target)] == target:
        sys.exit(0)

raise SystemExit(
    "Friend method note block was not emitted immediately after the expected dependency."
)
PY
}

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
    --classes=testbed::core::Base,testbed::core::PublicEngine,testbed::core::EmptyMarker,testbed::core::RootInterface,testbed::core::InheritedInterface,testbed::core::MixedAbstract,testbed::core::MixedAbstractLocalFlag,testbed::core::FullConcrete,testbed::core::LeafConcrete,testbed::core::MultiBranchPartial,testbed::relations::AssociationArrayTemplate,testbed::relations::FlexibleAssociationCarrier,testbed::relations::Aggregator,testbed::templates::Buffer,testbed::sequences::Coordinator \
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

echo "Fixture Test 4 ================================================================================================"
"$cppuml_bin" --diagram=class \
    --classes=testbed::sequences::Coordinator \
    --output="$output_dir/local_package_flags_fixture.txt" \
    "${common_args[@]}"

echo "Fixture Test 5 ================================================================================================"
"$cppuml_bin" --diagram=class \
    --classes=testbed::core::MixedAbstract,testbed::core::RootInterface \
    --public-only-abstractness \
    --output="$output_dir/abstractness_visibility_fixture.txt" \
    "${common_args[@]}"

echo "Fixture Test 6 ================================================================================================"
"$cppuml_bin" --diagram=class \
    --draw-comments \
    --include-location-comments \
    --draw-packages \
    --classes=testbed::core::PublicEngine,testbed::core::Auditor \
    --output="$output_dir/friend_note_fixture.txt" \
    "${common_args[@]}"

echo "Enum type identity regression ================================================================================="
"$cppuml_bin" --diagram=class \
    --operation-parameters --operation-names --operation-qualify-parameters \
    --classes=testbed::enums::Carrier \
    --output="$output_dir/enum_fixture.txt" \
    "$script_dir/enum_features.cpp" -- -std=gnu++2b

expected_files=(
    enum_fixture.txt
    abstractness_visibility_fixture.txt
    ancestors.txt
    class_fixture.txt
    descendants.txt
    focused_class.txt
    local_package_flags_fixture.txt
    mixed_fixture.txt
    parentchild.txt
    sequence.txt
)

for expected_file in "${expected_files[@]}"; do
    generated_file="$output_dir/$expected_file"
    reference_file="$expected_dir/$expected_file"

    if [ ! -f "$generated_file" ]; then
        echo "Missing generated file: $generated_file" >&2
        exit 1
    fi

    if [ ! -f "$reference_file" ]; then
        echo "Missing expected file: $reference_file" >&2
        exit 1
    fi

    case "$expected_file" in
        sequence.txt)
            normalized_reference="$(mktemp)"
            normalized_generated="$(mktemp)"
            normalize_exact_diagram "$reference_file" "$normalized_reference"
            normalize_exact_diagram "$generated_file" "$normalized_generated"

            if ! diff -u "$normalized_reference" "$normalized_generated"; then
                rm -f "$normalized_reference" "$normalized_generated"
                echo "Regression detected in $expected_file" >&2
                exit 1
            fi

            rm -f "$normalized_reference" "$normalized_generated"
            ;;
        *)
            normalized_reference="$(mktemp)"
            normalized_generated="$(mktemp)"
            normalize_class_diagram "$reference_file" "$normalized_reference"
            normalize_class_diagram "$generated_file" "$normalized_generated"

            if ! diff -u "$normalized_reference" "$normalized_generated"; then
                rm -f "$normalized_reference" "$normalized_generated"
                echo "Regression detected in $expected_file" >&2
                exit 1
            fi

            rm -f "$normalized_reference" "$normalized_generated"
            ;;
    esac
done

if [ ! -f "$output_dir/friend_note_fixture.txt" ]; then
    echo "Missing generated file: $output_dir/friend_note_fixture.txt" >&2
    exit 1
fi

check_friend_method_note "$output_dir/friend_note_fixture.txt"

echo "All fixture diagrams match expected outputs."
