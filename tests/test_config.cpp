#include <gtest/gtest.h>

#include <filesystem>

#include "flare_config.hpp"

TEST(FlareConfig, LoadsExampleToml) {
    const auto path = std::filesystem::path{FLARE_EXAMPLE_CONFIG};
    const auto cfg = flare::app::load_flare_config(path.string());
    EXPECT_EQ(cfg.algo_workers, 2u);
    EXPECT_EQ(cfg.default_algo, "passive_equal_weight");
    EXPECT_EQ(cfg.venue_to_stream.at(1), 10u);
    EXPECT_EQ(cfg.venue_to_stream.at(2), 11u);
}
