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
#include "template_features.h"

namespace testbed::relations {

/// Alias used to exercise substitution relationships.
using EngineAlias = testbed::core::PublicEngine;
typedef testbed::templates::Buffer<EngineAlias, 2> EngineBuffer;

struct Node;

struct Edge {
    Node *from;
    Node *to;
    int weight;

    Node *connect(Node &source, Node &target);
};

struct Node {
    int value;
    Node *next;
    Edge Node::*preferred_edge;
};

template <int Extent>
struct AssociationArrayTemplate {
    testbed::core::Base *dependent_base_refs[Extent];
    testbed::templates::Holder<testbed::core::Base *> shifted_base_holders[Extent + 1];
};

struct FlexibleAssociationCarrier {
    testbed::core::PublicEngine *overflow_engines[];
};

class Aggregator {
public:
    Aggregator(testbed::core::Base &primary_base,
               testbed::core::Base &secondary_base,
               testbed::core::PublicEngine *engine_ptr);
    int invoke(int input);

    testbed::core::Base *base_refs[2];
    testbed::core::PublicEngine *engine_ptr;
    testbed::templates::Holder<testbed::core::Base *> base_holders[2];
    int history[3];
    int computed_history[1 + 2];
    int (*callback)(int, int);
};

	int free_combine(testbed::core::Base *base, testbed::core::PublicEngine &engine, int count = 1 +
	  2);

inline Node *Edge::connect(Node &source, Node &target)
{
    from = &source;
    to = &target;
    return to;
}

inline Aggregator::Aggregator(testbed::core::Base &primary_base_arg,
                              testbed::core::Base &secondary_base_arg,
                              testbed::core::PublicEngine *engine_ptr_arg)
    : base_refs{&primary_base_arg, &secondary_base_arg},
      engine_ptr(engine_ptr_arg),
      base_holders{testbed::templates::Holder<testbed::core::Base *>(&primary_base_arg),
                   testbed::templates::Holder<testbed::core::Base *>(&secondary_base_arg)},
      history{1, 2, 3},
      computed_history{4, 5, 6},
      callback(&testbed::core::Base::helper)
{
}

inline int Aggregator::invoke(int input)
{
    const int local = callback ? callback(input, history[0]) : input;
    return local + (engine_ptr ? engine_ptr->step(input) : base_refs[0]->compute(input));
}

inline int free_combine(testbed::core::Base *base, testbed::core::PublicEngine &engine, int count)
{
    return (base ? base->compute(count) : 0) + engine.step(count);
}

} // namespace testbed::relations
