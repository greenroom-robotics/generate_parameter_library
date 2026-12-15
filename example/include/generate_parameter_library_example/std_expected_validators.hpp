#pragma once

#include <expected>
#include <string>

#include <rclcpp/rclcpp.hpp>

namespace std_expected_validators {

inline std::expected<void, std::string> is_even(
    const rclcpp::Parameter& parameter) {
  if (parameter.as_int() % 2 != 0) {
    return std::unexpected("The value must be even.");
  }
  return {};
}

}  // namespace std_expected_validators
