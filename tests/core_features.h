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
#pragma once

namespace testbed::core {

/// Runtime modes for parser fixture classes.
enum class Mode : unsigned short {
    idle,
    active,
    failed
};

union Payload {
    int integer;
    double floating;
    char bytes[8];

    constexpr Payload() : integer(0) {}
};

struct Flags {
    unsigned enabled : 1;
    unsigned visible : 1;
    unsigned reserved : 2;
};

/// Alias used to exercise typedef comment handling.
typedef int Index;
using Counter = unsigned long;

class Interface {
public:
    virtual ~Interface() = default;
    virtual int step(int value) = 0;
};

class EmptyMarker {
};

class RootInterface {
public:
    virtual ~RootInterface() = default;
    virtual int ping(int value) = 0;
};

class InheritedInterface : public RootInterface {
};

class MixedAbstract : public RootInterface {
public:
    virtual int pong(int value) = 0;
    int helper(int value) const;
};

// <>->public only abstractness
class MixedAbstractLocalFlag : public RootInterface {
public:
    virtual int pong(int value) = 0;

private:
    int helper(int value) const;
};

class FullConcrete : public RootInterface {
public:
    int ping(int value) override;
};

class IntermediateConcrete : public RootInterface {
public:
    int ping(int value) override;
};

class LeafConcrete : public IntermediateConcrete {
};

class SecondaryInterface {
public:
    virtual ~SecondaryInterface() = default;
    virtual int pong(int value) = 0;
};

class MultiBranchPartial : public RootInterface, public SecondaryInterface {
public:
    int ping(int value) override;
};

class Base {
public:
    using ValueType = int;
    typedef Payload PayloadType;

    Base();
    virtual ~Base() = default;
    virtual int compute(int seed, int factor = 2) const &;
    virtual int mutate(int &target) volatile &&;
    static int helper(int lhs, int rhs);

protected:
    int state;
    Flags flags;
    Payload payload;
};

class PublicEngine;
class Auditor {
public:
    int assist(PublicEngine &engine);
    int audit(PublicEngine &engine) const;
};

int inspect(const class PublicEngine &engine);

/* Public engine combines inheritance, friends, nesting, and operators.
end note
 This line should remain inert inside exported note blocks.*/
class PublicEngine : public Base, public virtual Interface {
public:
    enum Kind {
        warm,
        cold,
        hybrid
    };

    class Nested {
    public:
        explicit Nested(int value = 0) : value(value) {}

        int value;
    };

    PublicEngine();
    int step(int value) override;
    int compute(int seed, int factor = 2) const & override;
    PublicEngine &operator+=(int delta);
    bool operator==(const PublicEngine &other) const;

    Nested nested;

private:
    int secret;

    friend class Auditor;
    friend int Auditor::assist(PublicEngine &engine);
    friend int inspect(const PublicEngine &engine);
};

class HiddenEngine : protected Base {
public:
    HiddenEngine();
    using Base::helper;
    int expose(int value);
};

inline Base::Base() : state(1), flags{1, 0, 0}, payload() {}

inline int Base::compute(int seed, int factor) const &
{
    return seed + factor + state;
}

inline int Base::mutate(int &target) volatile &&
{
    target += 1;
    return target;
}

inline int Base::helper(int lhs, int rhs)
{
    return lhs + rhs;
}

inline int MixedAbstract::helper(int value) const
{
    return value + 1;
}

inline int MixedAbstractLocalFlag::helper(int value) const
{
    return value + 2;
}

inline int FullConcrete::ping(int value)
{
    return value + 3;
}

inline int IntermediateConcrete::ping(int value)
{
    return value + 4;
}

inline int MultiBranchPartial::ping(int value)
{
    return value + 5;
}

inline PublicEngine::PublicEngine() : Base(), nested(4), secret(7)
{
    flags.visible = 1;
}

inline int PublicEngine::step(int value)
{
    return compute(value, nested.value);
}

inline int PublicEngine::compute(int seed, int factor) const &
{
    return Base::compute(seed, factor) + secret;
}

inline PublicEngine &PublicEngine::operator+=(int delta)
{
    secret += delta;
    return *this;
}

inline bool PublicEngine::operator==(const PublicEngine &other) const
{
    return secret == other.secret;
}

inline HiddenEngine::HiddenEngine() : Base() {}

inline int HiddenEngine::expose(int value)
{
    return helper(value, state);
}

inline int Auditor::audit(PublicEngine &engine) const
{
    engine += 1;
    return inspect(engine);
}

inline int Auditor::assist(PublicEngine &engine)
{
    return engine.secret + engine.nested.value;
}

inline int inspect(const PublicEngine &engine)
{
    return engine.secret;
}

} // namespace testbed::core
