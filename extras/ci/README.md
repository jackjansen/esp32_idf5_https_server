# Continuous Integration

The GitHub workflow `.github/workflows/build-examples.yml` checks that all examples compile, on every push and pull request and once a month. Nothing is run on real hardware.

| Build system | Version | Arduino core |
|---|---|---|
| PlatformIO | `espressif32@7.1.3` | 2.0.17 |
| PlatformIO | `espressif32@9.0.0` | 4.0.0 |
| arduino-cli | `esp32:esp32@3.3.13` | 3.3.13 |
| arduino-cli | newest `esp32:esp32` | newest |

Each is built for the classic ESP32 and for the ESP32-C3.

## Build the examples locally

With `pio` or `arduino-cli` on your `PATH`:

```
extras/ci/scripts/build-examples.sh pio espressif32@9.0.0 esp32c3
extras/ci/scripts/build-examples.sh arduino esp32 Static-Page
```

Without example names all examples are built. `arduino` uses the ESP32 core you have installed, and needs the ArduinoJson library. The work files are in `tmp/` in the root of the repository.

The certificate and key in `templates/example-project/src` are only there to make the examples compile.
