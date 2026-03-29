#/bin/sh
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


./build/cppuml --diagram=class --class=UML::CommonStructure::Abstraction,UML::Deployments::Deployment ../../../Documents/TestUMLOutput/Abstraction.cpp ../../../Documents/TestUMLOutput/Deployment.cpp --  -I ../../../Documents/TestUMLOutput -std=gnu++2b -fparse-all-comments

# Test setting diagram argument
#echo "------------------------------ Testing diagram argument."
#g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-diagram=class ../../../Documents/TestUMLOutput/Abstraction.cpp
exit 0
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-diagram=sequence,class ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test bad diagram argument
echo "------------------------------ Testing diagram argument error."
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-diagram=test ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-diagram=class,test ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-diagram=test,class ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test setting target class argument
echo "------------------------------ Testing target class."
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-class=target ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-class=target1,target2 ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-class=,target3,target4 ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-class=target5,target6, ../../../Documents/TestUMLOutput/Abstraction.cpp
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-class=,target7,target8, ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test setting target function argument
echo "------------------------------ Testing target function."
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-function=func ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test setting target class exclusion argument
echo "------------------------------ Testing exclusion class."
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-xclass=target ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test setting target function exclusion argument
echo "------------------------------ Testing exclusion function."
g++ -S -x c++ -std=c++23 -I ../../../Documents/TestUMLOutput/ -fplugin=./build/cppuml.so -fplugin-arg-cppuml-xfunction=func ../../../Documents/TestUMLOutput/Abstraction.cpp

# Test help
#echo "------------------------------ Testing help."
#g++ -fplugin=./build/cppuml.so --help
