# flare

Flare application process: wires lifecycle, risk, execution_ob, marketdata L2 interest, and
`flare_kernel` algo pool. Algo authoring API lives in `flare_sdk`.

## Config

See `config/example_flare.toml`.

## Build / run

```bash
export VCPKG_ROOT=/path/to/vcpkg
./scripts/run_flare_gate.sh
./build/flare-gate/flare --config config/example_flare.toml
```

## CI

GitHub Actions runs on **Ubicloud** (`ubicloud-standard-2-ubuntu-2404`).
