// Copyright 2026 PickNik Inc.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
//    * Redistributions of source code must retain the above copyright
//      notice, this list of conditions and the following disclaimer.
//
//    * Redistributions in binary form must reproduce the above copyright
//      notice, this list of conditions and the following disclaimer in the
//      documentation and/or other materials provided with the distribution.
//
//    * Neither the name of the PickNik Inc. nor the names of its
//      contributors may be used to endorse or promote products derived from
//      this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#include <memory>

#include "generate_parameter_library_example/std_expected_parameters.hpp"
#include "gmock/gmock.h"
#include "rclcpp/rclcpp.hpp"

namespace {

constexpr auto kEvenNumber = "even_number";
constexpr auto kRejectionMessage = "The value must be even.";

rclcpp::NodeOptions options_with_even_number(int64_t value) {
  return rclcpp::NodeOptions()
      .automatically_declare_parameters_from_overrides(true)
      .parameter_overrides({rclcpp::Parameter(kEvenNumber, value)});
}

}  // namespace

class TestStdExpectedValidators : public ::testing::Test {
 public:
  static void SetUpTestSuite() { rclcpp::init(0, nullptr); }
  static void TearDownTestSuite() { rclcpp::shutdown(); }
};

TEST_F(TestStdExpectedValidators, AcceptsGoodValueAtInitialization) {
  auto node =
      std::make_shared<rclcpp::Node>("good_init", options_with_even_number(4));
  std_expected_validation::ParamListener listener(
      node->get_node_parameters_interface());
  EXPECT_EQ(listener.get_params().even_number, 4);
}

TEST_F(TestStdExpectedValidators, RejectsBadValueAtInitialization) {
  auto node =
      std::make_shared<rclcpp::Node>("bad_init", options_with_even_number(3));
  try {
    std_expected_validation::ParamListener listener(
        node->get_node_parameters_interface());
    FAIL() << "Expected InvalidParameterValueException";
  } catch (const rclcpp::exceptions::InvalidParameterValueException& e) {
    EXPECT_THAT(e.what(), ::testing::HasSubstr(kRejectionMessage));
  }
}

TEST_F(TestStdExpectedValidators, AcceptsGoodValueAtRuntime) {
  auto node = std::make_shared<rclcpp::Node>("good_update");
  std_expected_validation::ParamListener listener(
      node->get_node_parameters_interface());

  const auto result = node->set_parameter(rclcpp::Parameter(kEvenNumber, 6));

  EXPECT_TRUE(result.successful);
  EXPECT_EQ(listener.get_params().even_number, 6);
}

TEST_F(TestStdExpectedValidators, RejectsBadValueAtRuntime) {
  auto node = std::make_shared<rclcpp::Node>("bad_update");
  std_expected_validation::ParamListener listener(
      node->get_node_parameters_interface());

  const auto result = node->set_parameter(rclcpp::Parameter(kEvenNumber, 7));

  EXPECT_FALSE(result.successful);
  EXPECT_EQ(result.reason, kRejectionMessage);
  EXPECT_EQ(listener.get_params().even_number, 2);
}
