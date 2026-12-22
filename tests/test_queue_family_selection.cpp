#include "mengine/graphics/gpu_selection.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

using namespace mengine::graphics;
#define CHECK(x) do { if (!(x)) { std::cerr << "CHECK failed: " #x << '\n'; std::abort(); } } while (false)

int main() {
    {
        const auto s = select_queue_families({
            {0, 1, true, true, true, true, 64},
            {1, 1, false, false, true, false, 0}});
        CHECK(s.valid_for_presentation());
        CHECK(s.graphics_family == 0u && s.presentation_family == 0u);
        CHECK(s.graphics_and_presentation_alias);
        CHECK(s.compute_family == 0u);
        CHECK(s.transfer_family == 1u);
    }
    {
        const auto s = select_queue_families({
            {0, 1, true, false, true, false, 64},
            {1, 1, false, false, true, true, 0}});
        CHECK(s.valid_for_presentation());
        CHECK(s.graphics_family == 0u && s.presentation_family == 1u);
        CHECK(!s.graphics_and_presentation_alias);
        CHECK(s.transfer_family == 1u);
    }
    {
        const auto s = select_queue_families({{0, 0, true, true, true, true, 64}});
        CHECK(!s.valid_for_presentation());
    }
    {
        const auto s = select_queue_families({{3, 1, false, true, true, false, 0}});
        CHECK(!s.valid_for_presentation());
        CHECK(s.compute_family == 3u);
        CHECK(s.transfer_family == 3u);
    }
    std::cout << "Queue-family selection tests passed (4 scenarios)\n";
}
