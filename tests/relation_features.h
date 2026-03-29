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

class Aggregator {
public:
    Aggregator(testbed::core::Base &base_ref, testbed::core::PublicEngine *engine_ptr);
    int invoke(int input);

    testbed::core::Base &base_ref;
    testbed::core::PublicEngine *engine_ptr;
    testbed::templates::Holder<testbed::core::Base *> base_holder;
    int history[3];
    int (*callback)(int, int);
};

int free_combine(testbed::core::Base *base, testbed::core::PublicEngine &engine, int count = 1);

inline Node *Edge::connect(Node &source, Node &target)
{
    from = &source;
    to = &target;
    return to;
}

inline Aggregator::Aggregator(testbed::core::Base &base_ref_arg, testbed::core::PublicEngine *engine_ptr_arg)
    : base_ref(base_ref_arg),
      engine_ptr(engine_ptr_arg),
      base_holder(&base_ref_arg),
      history{1, 2, 3},
      callback(&testbed::core::Base::helper)
{
}

inline int Aggregator::invoke(int input)
{
    const int local = callback ? callback(input, history[0]) : input;
    return local + (engine_ptr ? engine_ptr->step(input) : base_ref.compute(input));
}

inline int free_combine(testbed::core::Base *base, testbed::core::PublicEngine &engine, int count)
{
    return (base ? base->compute(count) : 0) + engine.step(count);
}

} // namespace testbed::relations
