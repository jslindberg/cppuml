#include "core_features.h"
#include "relation_features.h"
#include "sequence_features.h"
#include "template_features.h"

using testbed::templates::operator""_tokens;

namespace testbed::entry {

int run_all(int seed)
{
    testbed::sequences::Coordinator coordinator;
    testbed::relations::Node first{seed, nullptr, nullptr};
    testbed::relations::Node second{seed + 1, nullptr, nullptr};
    testbed::relations::Edge edge{&first, &second, seed};
    testbed::relations::Aggregator aggregator(coordinator.engine(), &coordinator.engine());
    testbed::core::Auditor auditor;
    testbed::templates::TokenBuffer token_buffer;
    testbed::templates::TokenHolder token_holder(3_tokens);

    edge.connect(first, second);
    token_buffer.at(0) = 1_tokens;
    token_buffer.at(1) = token_holder.get() + 2_tokens;

    int total = coordinator.orchestrate(seed);
    total += coordinator.run_template_flow();
    total += aggregator.invoke(seed);
    total += auditor.audit(coordinator.engine());
    total += testbed::relations::free_combine(&coordinator.engine(), coordinator.engine(), 2);
    total += testbed::sequences::recursive_probe(2);
    total += static_cast<int>(token_buffer.at(1).value);
    return total;
}
} // namespace testbed::entry

namespace testbed::othernamespace {

int run_all(int seed)
{
    return testbed::entry::run_all(seed) + seed;
}

} // namespace testbed::othernamespace
