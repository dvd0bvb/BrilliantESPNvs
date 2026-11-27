/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>

#include "BrilliantESPNvs/NvsError.hpp"
#include "esp_err.h"
#include "nvs.h"
#include "nvs_flash.h"

namespace brilliant::ESPNvs {

  /**
   * @brief Initializes and provides access to the NVS subsystem.
   *
   * Use get() to obtain the process-wide instance before opening key-value
   * stores.
   */
  class Nvs {
  public:
    /**
     * @brief Gets the initialized NVS instance.
     * @return A pointer to the NVS instance, or an error if initialization
     *         fails.
     */
    static auto get() -> std::expected<Nvs*, std::error_code>;

    /**
     * @brief Accesses values in an open NVS key-value store.
     */
    class KeyValueStore {
    public:
      /**
       * @brief Reads a signed or unsigned integer value.
       *
       * @tparam T One of the supported signed or unsigned integer types.
       * @param key The null-terminated key view used to identify the value.
       * @return The stored value, or an error when the key or value is invalid.
       */
      template <std::integral T>
      auto get(std::string_view key) -> std::expected<T, std::error_code> {
        esp_err_t err;
        T t;
        if constexpr (std::is_same_v<std::int8_t, T>) {
          err = nvs_get_i8(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::int16_t, T>) {
          err = nvs_get_i16(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::int32_t, T>) {
          err = nvs_get_i32(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::int64_t, T>) {
          err = nvs_get_i64(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::uint8_t, T>) {
          err = nvs_get_u8(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::uint16_t, T>) {
          err = nvs_get_u16(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::uint32_t, T>) {
          err = nvs_get_u32(_handle, key.data(), &t);
        } else if constexpr (std::is_same_v<std::uint64_t, T>) {
          err = nvs_get_u64(_handle, key.data(), &t);
        } else {
          static_assert(false, "Attempting to retrieve invalid type from NVS");
        }
        if (err != ESP_OK) {
          return std::unexpected(
              std::make_error_code(static_cast<NvsErrc>(err)));
        }
        return t;
      }

      /**
       * @brief Reads a null-terminated string into a caller-provided buffer.
       *
       * @param key The key containing the string.
       * @param buffer Destination buffer, including space for the null
       *               terminator.
       * @return The number of bytes written, including the null terminator, or
       *         an error if the read fails or the buffer is too small.
       */
      auto get(std::string_view key, std::span<char> buffer)
          -> std::expected<std::size_t, std::error_code>;

      /**
       * @brief Reads a binary blob into a caller-provided buffer.
       *
       * @param key The key containing the blob.
       * @param data Destination buffer.
       * @return The number of bytes written, or an error if the read fails or
       *         the buffer is too small.
       */
      auto get(std::string_view key, std::span<std::byte> data)
          -> std::expected<std::size_t, std::error_code>;

      /**
       * @brief Writes a signed or unsigned integer value.
       *
       * @tparam T One of the supported signed or unsigned integer types.
       * @param key The key receiving the value.
       * @param t The value to store.
       * @return An empty error code on success, or an NVS error on failure.
       */
      template <std::integral T>
      auto set(std::string_view key, const T& t) -> std::error_code {
        esp_err_t err;
        if constexpr (std::is_same_v<std::int8_t, T>) {
          err = nvs_set_i8(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::int16_t, T>) {
          err = nvs_set_i16(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::int32_t, T>) {
          err = nvs_set_i32(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::int64_t, T>) {
          err = nvs_set_i64(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::uint8_t, T>) {
          err = nvs_set_u8(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::uint16_t, T>) {
          err = nvs_set_u16(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::uint32_t, T>) {
          err = nvs_set_u32(_handle, key.data(), t);
        } else if constexpr (std::is_same_v<std::uint64_t, T>) {
          err = nvs_set_u64(_handle, key.data(), t);
        } else {
          static_assert(false, "Attempting to set invalid type from NVS");
        }
        return std::make_error_code(static_cast<NvsErrc>(err));
      }

      /**
       * @brief Writes a null-terminated string value.
       *
       * @param key The key receiving the value.
       * @param value The string to store.
       * @return An empty error code on success, or an NVS error on failure.
       */
      auto set(std::string_view key, std::string_view value) -> std::error_code;

      /**
       * @brief Writes a binary blob.
       *
       * @param key The key receiving the blob.
       * @param data The bytes to store.
       * @return An empty error code on success, or an NVS error on failure.
       */
      auto set(std::string_view key, std::span<std::byte> data)
          -> std::error_code;

    private:
      friend class Nvs;

      KeyValueStore(nvs_handle_t handle);

      nvs_handle_t _handle;
    };

    /**
     * @brief Opens an NVS key-value store.
     *
     * @param name The namespace name.
     * @param mode The ESP-IDF open mode.
     * @return The opened key-value store, or an error if opening fails.
     */
    auto getKvStore(std::string_view name, nvs_open_mode_t mode)
        -> std::expected<KeyValueStore, std::error_code>;

  private:
    Nvs() = default;

    auto initialize() -> std::error_code;

    bool _isInitialized{false};
  };

}  // namespace brilliant::ESPNvs
