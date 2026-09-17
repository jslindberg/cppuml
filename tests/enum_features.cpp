// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
namespace testbed::enums {

enum Plain { first, second };
enum Signed : int { negative = -1, positive = 1 };
enum class Scoped { idle, active };
enum class Small : unsigned short { low, high };
using PlainAlias = Plain;
typedef Scoped ScopedAlias;
typedef enum { off, on } AnonymousAlias;

struct Carrier {
    enum Nested { warm, cold };
    enum class NestedScoped { start, stop };

    Plain plain;
    Signed signedValue;
    Scoped scoped;
    Small small;
    Nested nested;
    NestedScoped nestedScoped;
    PlainAlias plainAlias;
    ScopedAlias scopedAlias;
    AnonymousAlias anonymousAlias;
    enum { unknown, known } anonymous;
    enum { absent, present } anotherAnonymous;
    decltype(anonymous) sameAnonymous;
    Plain values[2];

    Plain convert(Scoped value);
    Scoped convert(Plain value);
    int convert(int value);
    Small narrow(Signed value);
    PlainAlias alias(ScopedAlias value);
    NestedScoped nestedConvert(Nested value);
};

} // namespace testbed::enums
