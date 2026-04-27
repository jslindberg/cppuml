#!/bin/sh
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

detect_native_cppuml() {
	platform="$(uname -s)"
	case "$platform" in
		Darwin)
			expected_format="Mach-O"
			preferred_dir="./build-macos"
			;;
		Linux)
			expected_format="ELF"
			preferred_dir="./build-linux"
			;;
		*)
			echo "Unsupported platform: $platform" >&2
			return 1
			;;
	esac

	for candidate in \
		"$preferred_dir/cppuml" \
		./build/cppuml \
		./build-macos/cppuml \
		./build-linux/cppuml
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


"$CPPUML_BIN" --diagram=class --class=UML::CommonStructure::Abstraction,UML::Deployments::Deployment ./support/UMLMetamodel/Abstraction.cpp ./support/UMLMetamodel/Deployment.cpp --  -I ./support/UMLMetamodel -std=gnu++2b -fparse-all-comments

# Test setting diagram argument
#echo "------------------------------ Testing diagram argument."
#g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-diagram=class ./support/UMLMetamodel/Abstraction.cpp
exit 0
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-diagram=sequence,class ./support/UMLMetamodel/Abstraction.cpp

# Test bad diagram argument
echo "------------------------------ Testing diagram argument error."
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-diagram=test ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-diagram=class,test ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-diagram=test,class ./support/UMLMetamodel/Abstraction.cpp

# Test setting target class argument
echo "------------------------------ Testing target class."
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-class=target ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-class=target1,target2 ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-class=,target3,target4 ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-class=target5,target6, ./support/UMLMetamodel/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-class=,target7,target8, ./support/UMLMetamodel/Abstraction.cpp

# Test setting target function argument
echo "------------------------------ Testing target function."
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-function=func ./support/UMLMetamodel/Abstraction.cpp

# Test setting target class exclusion argument
echo "------------------------------ Testing exclusion class."
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-xclass=target ./support/UMLMetamodel/Abstraction.cpp

# Test setting target function exclusion argument
echo "------------------------------ Testing exclusion function."
g++ -S -x c++ -std=c++23 -I ./support/UMLMetamodel/ -fplugin="$CPPUML_BIN".so -fplugin-arg-cppuml-xfunction=func ./support/UMLMetamodel/Abstraction.cpp

# Test help
#echo "------------------------------ Testing help."
#g++ -fplugin=./build/cppuml.so --help
