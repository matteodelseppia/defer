#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include <stdexcept>
#include <utility>
#include <vector>

#include "defer/defer.hpp"

TEST_CASE("defer executes the lambda at the end of scope, not before") {
  bool executed = false;
  {
    auto d = dts::make_defer([&]() { executed = true; });
    REQUIRE_FALSE(executed);
  }
  REQUIRE(executed);
}

TEST_CASE("defer executes the lambda exactly once") {
  int count = 0;
  {
    auto d = dts::make_defer([&]() { ++count; });
  }
  REQUIRE(count == 1);
}

TEST_CASE("defer runs after the rest of the scope's statements") {
  std::vector<int> order;
  {
    auto d = dts::make_defer([&]() { order.push_back(2); });
    order.push_back(1);
  }
  REQUIRE(order == std::vector<int>{1, 2});
}

TEST_CASE("multiple defers run in reverse declaration order") {
  std::vector<int> order;
  {
    auto d1 = dts::make_defer([&]() { order.push_back(1); });
    auto d2 = dts::make_defer([&]() { order.push_back(2); });
    auto d3 = dts::make_defer([&]() { order.push_back(3); });
  }
  REQUIRE(order == std::vector<int>{3, 2, 1});
}

TEST_CASE("moving a defer transfers ownership without double execution") {
  int count = 0;
  {
    auto d1 = dts::make_defer([&]() { ++count; });
    auto d2 = std::move(d1);
  }
  REQUIRE(count == 1);
}

TEST_CASE("defer runs even when the scope exits via an exception") {
  bool executed = false;
  try {
    auto d = dts::make_defer([&]() { executed = true; });
    throw std::runtime_error("boom");
  } catch (const std::exception&) {
  }
  REQUIRE(executed);
}
