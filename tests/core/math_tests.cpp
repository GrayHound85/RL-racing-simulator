#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "core/math.hpp"

TEST_CASE("distance of a 3-4-5 triangle is 5", "[core]") {
    REQUIRE_THAT(racing::core::distance(0.0, 0.0, 3.0, 4.0),
                 Catch::Matchers::WithinAbs(5.0, 1e-9));
}