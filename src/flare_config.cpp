#include "flare_config.hpp"

#include <stdexcept>

#include <toml++/toml.hpp>

namespace flare::app {

FlareConfig load_flare_config(const std::string& path) {
    const toml::table tbl = toml::parse_file(path);
    FlareConfig cfg;
    if (const auto* flare = tbl["flare"].as_table()) {
        cfg.algo_workers = (*flare)["algo_workers"].value_or(std::size_t{1});
        cfg.default_algo = (*flare)["default_algo"].value_or(std::string{"passive_equal_weight"});
        cfg.md_tenant = (*flare)["md_tenant"].value_or(std::string{"default"});
        cfg.symbol_field = (*flare)["default_symbol"].value_or(std::string{"EUR/USD"});
        if (const auto* venues = (*flare)["venues"].as_table()) {
            for (const auto& [key, val] : *venues) {
                const auto venue_id = static_cast<VenueId>(std::stoul(std::string{key.str()}));
                const auto stream_id = static_cast<StreamId>(val.value_or(std::uint64_t{0}));
                cfg.venue_to_stream[venue_id] = stream_id;
            }
        }
    }
    if (cfg.algo_workers == 0) {
        throw std::runtime_error("flare.algo_workers must be >= 1");
    }
    return cfg;
}

} // namespace flare::app
