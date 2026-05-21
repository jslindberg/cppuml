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

#include "core_features.h"

namespace testbed::templates {

struct TokenCount {
    unsigned long long value;

    constexpr TokenCount() : value(0) {}
    constexpr explicit TokenCount(unsigned long long count) : value(count) {}

    constexpr TokenCount operator+(TokenCount other) const
    {
        return TokenCount(value + other.value);
    }
};

constexpr TokenCount operator""_tokens(unsigned long long value)
{
    return TokenCount(value);
}

enum class ParseMode {
    Fast,
    Slow
};

template <typename T>
struct OverloadToken {
    using value_type = T;
};

struct SignatureProbe {
    using mode_type = ParseMode;

    void assign(ParseMode mode);
    void assign(int raw_mode);

    void load(mode_type mode);
    void load(unsigned int raw_count);

    void route(OverloadToken<TokenCount> token);
    void route(OverloadToken<int> token);
};

template <typename Left, typename Right>
struct TemplateComparator {
    void compare(const Left &left, const Right &right) const {}
    void compare(const Right &left, const Left &right) const {}
};

/// Fixed buffer to exercise array and template parsing.
template <typename T, int Extent>
class Buffer {
public:
    using ElementType = T;

    Buffer();
    T &at(int index);
    const T &at(int index) const;
    static int extent();

private:
    T items[Extent > 0 ? Extent : 1];
};

template <typename T, typename U = T>
struct Pair {
    T first;
    U second;
};

template <typename T>
class Holder {
public:
    using value_type = T;

    Holder();

    template <typename U>
    explicit Holder(U &&value) : stored(static_cast<T>(value)) {}

    template <int Factor>
    T scale() const
    {
        return static_cast<T>(stored * Factor);
    }

    T get() const
    {
        return stored;
    }

private:
    T stored;
};

template <typename T>
class Holder<T *> {
public:
    Holder() : stored(nullptr) {}
    explicit Holder(T *value) : stored(value) {}

    T *get() const
    {
        return stored;
    }

private:
    T *stored;
};

template <>
class Holder<int> {
public:
    Holder() : stored(0) {}
    explicit Holder(int value) : stored(value) {}

    template <int Factor>
    int scale() const
    {
        return stored * Factor;
    }

    int get() const
    {
        return stored;
    }

private:
    int stored;
};

template <typename T>
T select(bool flag, T first, T second)
{
    return flag ? first : second;
}

template <typename T, int Extent>
inline Buffer<T, Extent>::Buffer() : items{}
{
}

template <typename T, int Extent>
inline T &Buffer<T, Extent>::at(int index)
{
    return items[index];
}

template <typename T, int Extent>
inline const T &Buffer<T, Extent>::at(int index) const
{
    return items[index];
}

template <typename T, int Extent>
inline int Buffer<T, Extent>::extent()
{
    return Extent;
}

template <typename T>
inline Holder<T>::Holder() : stored()
{
}

using IntBuffer = Buffer<int, 4>;
using TokenBuffer = Buffer<TokenCount, 2>;
typedef Holder<testbed::core::PublicEngine *> EngineHolder;
using TokenHolder = Holder<TokenCount>;
using ProbeComparator = TemplateComparator<TokenCount, ParseMode>;

} // namespace testbed::templates
