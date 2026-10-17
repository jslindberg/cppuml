#!/usr/bin/env python3
# Copyright (C) 2026 Jon S. Lindberg
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare both CLI settings to output captured from pre-refactor 44cd2b2."""
import difflib
import pathlib
import subprocess
import sys
import tempfile

binary, output = sys.argv[1:]
root = pathlib.Path(__file__).resolve().parent
output = pathlib.Path(output)
output.mkdir(parents=True, exist_ok=True)

def normalize(text, diagram):
    lines = [line for line in text.splitlines() if line.strip()]
    if diagram == "class":
        return sorted(lines)
    participants = sorted(line for line in lines if line.startswith("participant "))
    rest = [line for line in lines if not line.startswith("participant ")]
    return participants + rest

for enabled in (False, True):
    setting = "on" if enabled else "off"
    common = ["--operation-parameters", "--operation-names", "--operation-qualify-parameters"]
    if enabled:
        common.append("--qualify-expr-callees")
    for diagram in ("class", "sequence"):
        name = f"expression_{diagram}_{setting}.txt"
        target = output / name
        if diagram == "class":
            args = ["--diagram=class", "--classes=expressions::Sample,expressions::Dependent", f"--output={target}"]
        else:
            args = [f"--sequence={target}=expressions::Sample::run"]
        subprocess.run([binary, *args, *common, str(root / "expression_features.cpp"), "--", "-std=c++23"], check=True)
        expected = normalize((root / "expected" / name).read_text(), diagram)
        actual = normalize(target.read_text(), diagram)
        if actual != expected:
            sys.stderr.write("\n".join(difflib.unified_diff(expected, actual, fromfile=name, tofile="generated")) + "\n")
            raise SystemExit(1)

# Selection belongs exclusively to exporters. CLI setup and UMLConfig define/populate it.
for path in [*root.parent.joinpath("src").glob("TreeParser*"), *root.parent.joinpath("inc").glob("TreeParser*")]:
    if "QualifyExprCallees" in path.read_text():
        raise SystemExit(f"Expression qualification setting used by TreeParser: {path}")

# Preserve the established output-I/O diagnostic (including its exit contract).
with tempfile.TemporaryDirectory(prefix="cppuml-expression-io-") as temporary:
    unavailable = pathlib.Path(temporary) / "absent" / "diagram.txt"
    result = subprocess.run([binary, "--diagram=class", "--classes=expressions::Sample",
                             f"--output={unavailable}", str(root / "expression_features.cpp"), "--", "-std=c++23"],
                            text=True, capture_output=True)
    if result.returncode != 0 or f"Unable to open {unavailable} for writing." not in result.stderr:
        raise SystemExit("Output-I/O reporting contract changed: " + result.stderr)
print("Both expression qualification CLI settings match the pre-change baseline.")
