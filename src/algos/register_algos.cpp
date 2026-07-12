#include "register_algos.hpp"

#include <memory>

#include "passive_equal_weight_algo.hpp"

namespace flare::app {

void register_builtin_algos(flare::kernel::AlgoRegistry& registry) {
    registry.register_factory("passive_equal_weight", [] {
        return std::unique_ptr<flare::IExecutionAlgo>(std::make_unique<flare::PassiveEqualWeightAlgo>());
    });
}

} // namespace flare::app
