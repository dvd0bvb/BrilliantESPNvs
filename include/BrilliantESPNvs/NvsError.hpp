/*
 * SPDX-FileCopyrightText: 2026 David Brill
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <system_error>

#include "esp_err.h"
#include "nvs.h"

namespace brilliant::ESPNvs {

  /**
   * \brief Holds an ESP-IDF NVS error value.
   */
  struct NvsErrc {
    esp_err_t errc;
  };

  /**
   * \brief Maps ESP-IDF NVS errors to standard error codes.
   */
  class NvsErrorCategory : public std::error_category {
  public:
    [[nodiscard]] inline auto name() const noexcept -> const char* override {
      return "ESPNvsError";
    }

    [[nodiscard]] inline auto message(int e) const -> std::string override {
      return esp_err_to_name(e);
    }
  };

}  // namespace brilliant::ESPNvs

namespace std {
  inline auto make_error_code(brilliant::ESPNvs::NvsErrc errc)
      -> std::error_code {
    static brilliant::ESPNvs::NvsErrorCategory category;
    return {static_cast<int>(errc.errc), category};
  }

  template <>
  struct is_error_condition_enum<brilliant::ESPNvs::NvsErrc>
      : std::true_type {};
}  // namespace std
