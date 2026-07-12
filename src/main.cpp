#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

#include "execution_ob/execution_bootstrap.hpp"
#include "execution_ob/execution_order_book.hpp"
#include "execution_ob/order_event.hpp"
#include "flare_config.hpp"
#include "flare_kernel/flare_engine.hpp"
#include "marketdata_ob/fix/book_level_delta_ring.hpp"
#include "marketdata_ob/fix/virtual_subscription_registry.hpp"
#include "register_algos.hpp"
#include "risk_control/risk_control_bootstrap.hpp"
#include "risk_control/risk_controller.hpp"
#include "slipstream/lifecycle/lifecycle_coordinator.hpp"

namespace {

void print_usage(const char* argv0) {
    std::cerr << "Usage: " << argv0 << " --config <path.toml>\n";
}

} // namespace

int main(int argc, char** argv) {
    std::string config_path;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--config" && i + 1 < argc) {
            config_path = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        }
    }
    if (config_path.empty()) {
        print_usage(argv[0]);
        return 2;
    }

    const flare::app::FlareConfig cfg = flare::app::load_flare_config(config_path);

    slipstream::lifecycle::LifecycleCoordinator coordinator;
    slipstream::execution::MemoryOrderEventJournal journal;
    slipstream::execution::ExecutionOrderBook book{1, 1, &journal};
    slipstream::execution::ExecutionBootstrap exec(coordinator, book, journal);

    auto risk_policy = std::make_unique<slipstream::risk::PositionLimitPolicy>();
    slipstream::risk::RiskController risk(std::move(risk_policy), nullptr);
    slipstream::risk::RiskControlBootstrap risk_boot(coordinator, risk, book);

    slipstream::marketdata::fix::VirtualSubscriptionRegistry subscriptions;
    slipstream::marketdata::fix::BookLevelDeltaRing<> l2_ring;

    flare::kernel::EngineConfig engine_cfg;
    engine_cfg.worker_count = cfg.algo_workers;
    engine_cfg.default_algo = cfg.default_algo;
    engine_cfg.tenant = slipstream::marketdata::TenantKey{cfg.md_tenant};
    engine_cfg.venue_to_stream = cfg.venue_to_stream;

    flare::kernel::FlareEngine engine(std::move(engine_cfg), book, &risk, &subscriptions, &l2_ring);
    flare::app::register_builtin_algos(engine.registry());

    flare::kernel::FlareKernelBootstrap kernel_boot(coordinator, engine);

    exec.set_north_extra_dependencies({
        std::string(slipstream::risk::kRiskControlServiceName),
        std::string(flare::kernel::kFlareKernelServiceName),
    });
    exec.register_services();
    risk_boot.register_services();
    kernel_boot.register_services();

    coordinator.start_all();
    std::cout << "flare up: workers=" << cfg.algo_workers << " algo=" << cfg.default_algo << '\n';
    coordinator.stop_all();
    return 0;
}
