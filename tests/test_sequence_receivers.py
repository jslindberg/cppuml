#!/usr/bin/env python3
# Copyright (C) 2026 Jon S. Lindberg
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise sequence receiver identity, overload selection, and local descent flags through the CLI."""
import pathlib
import re
import subprocess
import sys

binary, output = sys.argv[1:]
output = pathlib.Path(output)
output.mkdir(parents=True, exist_ok=True)
source = pathlib.Path(__file__).with_name("sequence_receiver_features.cpp")


def diagram(caller, suffix="", skip_std=True, pseudo_names=None):
    target = output / f"{caller}{suffix}.puml"
    options = ["--skip-std-objects"] if skip_std else []
    if pseudo_names:
        options += [f"--utility-pseudoclass={pseudo_names[0]}", f"--operator-pseudoclass={pseudo_names[1]}"]
    subprocess.run([binary, f"--sequence={target}=receivers::{caller}::run",
                    *options, str(source), "--", "-std=c++23", "-fparse-all-comments"], check=True)
    text = target.read_text()
    declarations = [line for line in text.splitlines() if line.startswith("participant ")]
    participants = {}
    for declaration in declarations:
        match = re.fullmatch(r'participant "([^"]+)" as ([A-Za-z_][A-Za-z0-9_]*)', declaration)
        assert match, f"Invalid participant declaration: {declaration}"
        name, alias = match.groups()
        assert alias not in participants, f"Duplicate participant alias: {alias}"
        participants[alias] = name
    for sender, receiver in re.findall(r"^([A-Za-z_][A-Za-z0-9_]*) (?:->|<--) ([A-Za-z_][A-Za-z0-9_]*) :", text, re.M):
        assert sender in participants and receiver in participants, "Message uses an undeclared alias"
    assert text.rstrip().endswith("@enduml"), "Incomplete diagram"
    return text, participants


text, _ = diagram("OverloadCaller")
assert text.count(" : integer_path\n") == 2, "Integer overload did not expand exactly once"
assert text.count(" : double_path\n") == 4, "Double overload or nested overload expansion is wrong"

text, _ = diagram("VirtualCaller")
assert " : right_base\n" in text and " : right_derived\n" in text, "Virtual double overloads are missing"
assert "wrong_base" not in text and "wrong_derived" not in text, "Virtual dispatch selected an int overload"

text, _ = diagram("VirtualDiamondCaller")
assert re.findall(r"^(?:alt|else) virtual call in (.+)$", text, re.M) == ["receivers::SharedRight"]
assert " : shared_path\n" in text and " : root_path\n" not in text

text, _ = diagram("NonVirtualDiamondCaller")
assert re.findall(r"^(?:alt|else) virtual call in (.+)$", text, re.M) == ["receivers::RepeatedRoot"]
assert " : root_path\n" in text and " : right_path\n" not in text

text, _ = diagram("UnresolvedDispatchCaller")
unresolved = text.index("alt virtual call target unresolved\n")
group_end = text.index("\nend\n", unresolved)
assert " -> receivers_PureDeclaration : dispatch\n" in text[unresolved:group_end]
assert " : qualified_path\n" not in text[unresolved:group_end]
assert " -> receivers_Qualifier : dispatch\n" in text[group_end:]
assert " : qualified_path\n" in text[group_end:], "The qualified call lost the pure declaration's definition"
assert text.count("alt virtual call") == 1, "The qualified call must use the ordinary message path"

text, _ = diagram("DescentCaller")
assert " : work\n" in text and " : dispatch\n" in text, "Descent suppression hid the calls"
assert "hidden_direct" not in text and "hidden_virtual" not in text, "Callee class descent flags were ignored"
assert " : visible_virtual\n" in text, "A callee's descent flag leaked to another dispatch target"

text, participants = diagram("Lambdas")
lambdas = [alias for alias, name in participants.items() if "<lambda_" in name]
assert len(lambdas) == 2, "Distinct lambdas were merged"
calls = re.findall(r"^receivers_Lambdas -> (\w+) : operator\(\)", text, re.M)
assert len(calls) == 3 and calls[0] == calls[2] and calls[0] != calls[1], "Lambda calls have incorrect identities"
assert set(calls) == set(lambdas), "Lambda messages use the wrong aliases"
locals_ = [alias for alias, name in participants.items() if "::Local_" in name]
assert len(locals_) == 1, "Local constructor, member, and deletion endpoints were split"
for operation in ("Local", "touch", "<delete>"):
    assert f" -> {locals_[0]} : {operation}" in text, f"Local {operation} endpoint did not resolve"
assert diagram("Lambdas", "_repeat")[0] == text, "Local identities are not stable across analyses"

text, _ = diagram("TemplateCaller")
assert text.count(" : receivers::pointer_template_path\n") == 2, "Pointer template overload was not selected"
assert text.count(" : receivers::value_template_path\n") == 2, "Value template overload was not selected"

for custom_names in (False, True):
    # Display names must not determine which operations are treated as standard-library calls.
    names = ("std::UserUtilities", "std::UserOperators") if custom_names else ("UtilityFunctions", "OperatorFunctions")
    for skip_std in (False, True):
        suffix = f"_{custom_names}_{skip_std}"
        text, participants = diagram("MixedPseudoCaller", suffix, skip_std, names)
        for operation, count in (("std::free_call", 2), ("std::__1::inline_call", 2),
                                 ("std::operator+", 4), ("std::__1::operator-", 2)):
            assert text.count(f" : {operation}\n") == (0 if skip_std else count), f"Incorrect filtering of {operation}"
        assert (" : receivers::library_body_marker\n" in text) == (not skip_std), "Skipped standard call body was expanded"
        for operation in ("stdx::free_call", "stdx::operator+", "receivers::argument"):
            assert text.count(f" : {operation}\n") == 2, f"User operation was filtered: {operation}"
        assert all(name in participants.values() for name in names), "Mixed pseudo-class participant was removed"
        assert ("std::Number" in participants.values()) == (not skip_std), "Standard class filtering changed"
        assert ("std::__1::InlineNumber" in participants.values()) == (not skip_std), "Inline-namespace class filtering changed"
        text, participants = diagram("StandardOnlyCaller", suffix, skip_std, names)
        assert all((name in participants.values()) == (not skip_std) for name in names), "Filtered calls left orphan pseudo-class declarations"
        assert (" : std::free_call\n" in text) == (not skip_std), "Standard-only utility call filtering failed"
        assert (" : std::operator+\n" in text) == (not skip_std), "Standard-only operator call filtering failed"

print("Sequence receiver identity, overload, template, descent, and standard-library filtering regressions passed.")
