/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#include "BrilliantESPNvs/Nvs.hpp"

namespace brilliant::ESPNvs {

  auto Nvs::get() -> std::expected<Nvs*, std::error_code> {
    static Nvs nvs;
    if (!nvs._isInitialized) {
      if (auto ec = nvs.initialize()) {
        return std::unexpected(ec);
      }
      nvs._isInitialized = true;
    }
    return &nvs;
  }

  Nvs::KeyValueStore::KeyValueStore(nvs_handle_t handle) : _handle(handle) {}

  auto Nvs::KeyValueStore::get(std::string_view key, std::span<char> buffer)
      -> std::expected<std::size_t, std::error_code> {
    std::size_t size{};
    auto err = nvs_get_str(_handle, key.data(), nullptr, &size);
    if (err != ESP_OK) {
      return std::unexpected(
          std::make_error_code(static_cast<NvsErrc>(err)));
    }
    if (buffer.size() < size) {
      return std::unexpected(
          std::make_error_code(std::errc::no_buffer_space));
    }
    err = nvs_get_str(_handle, key.data(), buffer.data(), &size);
    if (err != ESP_OK) {
      return std::unexpected(
          std::make_error_code(static_cast<NvsErrc>(err)));
    }
    return size;
  }

  auto Nvs::KeyValueStore::get(std::string_view key, std::span<std::byte> data)
      -> std::expected<std::size_t, std::error_code> {
    std::size_t size{};
    auto err = nvs_get_blob(_handle, key.data(), nullptr, &size);
    if (err != ESP_OK) {
      return std::unexpected(
          std::make_error_code(static_cast<NvsErrc>(err)));
    }
    if (size > data.size()) {
      return std::unexpected(
          std::make_error_code(std::errc::no_buffer_space));
    }
    err = nvs_get_blob(_handle, key.data(), data.data(), &size);
    if (err != ESP_OK) {
      return std::unexpected(
          std::make_error_code(static_cast<NvsErrc>(err)));
    }
    return size;
  }

  auto Nvs::KeyValueStore::set(std::string_view key, std::string_view value)
      -> std::error_code {
    const auto err = nvs_set_str(_handle, key.data(), value.data());
    return std::make_error_code(static_cast<NvsErrc>(err));
  }

  auto Nvs::KeyValueStore::set(std::string_view key, std::span<std::byte> data)
      -> std::error_code {
    const auto err =
        nvs_set_blob(_handle, key.data(), data.data(), data.size());
    return std::make_error_code(static_cast<NvsErrc>(err));
  }

  auto Nvs::getKvStore(std::string_view name, nvs_open_mode_t mode)
      -> std::expected<KeyValueStore, std::error_code> {
    nvs_handle_t handle;
    if (const auto err = nvs_open(name.data(), mode, &handle)) {
      return std::unexpected(std::make_error_code(static_cast<NvsErrc>(err)));
    }
    return KeyValueStore(handle);
  }

  auto Nvs::initialize() -> std::error_code {
    auto err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      err = nvs_flash_erase();
      if (err != ESP_OK) {
        return std::make_error_code(static_cast<NvsErrc>(err));
      }
      err = nvs_flash_init();
    }
    return std::make_error_code(static_cast<NvsErrc>(err));
  }

}  // namespace brilliant::ESPNvs