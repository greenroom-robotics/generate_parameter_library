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
  auto node = std::make_shared<rclcpp::Node>("good_init",
                                             options_with_even_number(4));
  std_expected_validation::ParamListener listener(
      node->get_node_parameters_interface());
  EXPECT_EQ(listener.get_params().even_number, 4);
}

TEST_F(TestStdExpectedValidators, RejectsBadValueAtInitialization) {
  auto node = std::make_shared<rclcpp::Node>("bad_init",
                                             options_with_even_number(3));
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
