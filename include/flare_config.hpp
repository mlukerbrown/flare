#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "flare_sdk/types.hpp"

namespace flare::app {

struct FlareConfig {
    std::size_t algo_workers{1};
    std::string default_algo{"passive_equal_weight"};
    std::string md_tenant{"default"};
    std::string symbol_field{"EUR/USD"};
    std::unordered_map<VenueId, StreamId> venue_to_stream;
};

[[nodiscard]] FlareConfig load_flare_config(const std::string& path);

} // namespace flare::app
