[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT) <a href="https://www.buymeacoffee.com/dvd0bvb" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me A Coffee" style="height:20px !important;width: 80px !important;" ></a>

# BrilliantESPNvs

BrilliantESPNvs is a C++ wrapper for Espressif's ESP-IDF NVS (non-volatile storage) API. It initializes NVS safely, opens named key-value stores, and provides type-safe helpers for reading and writing integral values, strings, and binary data.

The library uses `std::expected` and `std::error_code` to return ESP-IDF errors without exceptions. Call `Nvs::get()` to obtain the initialized singleton, then use `getKvStore()` to access a namespace. Template overloads support supported signed and unsigned integer types, while span overloads allow caller-provided buffers for strings and binary blobs.
