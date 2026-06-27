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
#include "relation_features.h"
#include "template_features.h"

namespace testbed::sequences {

enum class Path {
    fast,
    slow
};

class LocalOnly {
public:
    int echo(int value) const
    {
        return value;
    }
};

// <>->draw packages
class PackageOnlyHelper {
public:
    int combine(int lhs, int rhs) const
    {
        return lhs + rhs;
    }
};

inline int leaf(int value)
{
    return value + 1;
}

inline int variadic_passthrough(int value, ...)
{
    return value;
}

inline int recursive_probe(int depth)
{
    return depth <= 0 ? 0 : depth + recursive_probe(depth - 1);
}

// <>->draw fully qualified names
class Worker {
public:
    Worker();
    int prepare(testbed::core::PublicEngine &engine, int count);
    int dispatch(testbed::core::Interface &iface, int value);
    int branch(Path path, int seed);

private:
    LocalOnly local;
};

class Coordinator {
public:
    Coordinator();
    int orchestrate(int seed);
    int run_template_flow();
    testbed::core::PublicEngine &engine();

private:
    Worker worker;
    PackageOnlyHelper package_helper;
    testbed::core::PublicEngine primary;
    testbed::relations::Aggregator aggregator;
    testbed::templates::IntBuffer buffer;
};

inline Worker::Worker() : local()
{
}

inline int Worker::prepare(testbed::core::PublicEngine &engine, int count)
{
    int result = 0;

    for (int i = 0; i < count; ++i)
        result += engine.compute(i, count);

    if (result > 5)
        result = leaf(result);
    else
        result = variadic_passthrough(result, count);

    return result;
}

inline int Worker::dispatch(testbed::core::Interface &iface, int value)
{
    switch (value % 3) {
    case 0:
        return iface.step(value);
    case 1:
        return iface.step(value + 1);
    default:
        return iface.step(value - 1);
    }
}

inline int Worker::branch(Path path, int seed)
{
    while (seed < 3)
        ++seed;

    if (path == Path::fast &&
      seed > 1)
        return local.echo(seed);
    else
        return recursive_probe(seed);
}

inline Coordinator::Coordinator()
    : worker(),
      package_helper(),
      primary(),
      aggregator(primary, primary, &primary),
      buffer()
{
    buffer.at(0) = 3;
}

inline int Coordinator::orchestrate(int seed)
{
    int total = package_helper.combine(seed, 1);
    total += worker.prepare(primary, seed);
    total += aggregator.invoke(total);
    total += worker.dispatch(primary, total);
    total += worker.branch(Path::fast, seed);
    return total;
}

inline int Coordinator::run_template_flow()
{
    testbed::templates::Holder<int> value(2);
    return value.scale<3>() + testbed::templates::select(true, buffer.at(0), 1);
}

inline testbed::core::PublicEngine &Coordinator::engine()
{
    return primary;
}

} // namespace testbed::sequences
