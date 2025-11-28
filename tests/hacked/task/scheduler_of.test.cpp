// tests/hacked/task/scheduler_of.test.cpp                             -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/detail/scheduler_of.hpp>
#include <hacked/task/detail/task_scheduler.hpp>
#include <hacked/task/detail/inline_scheduler.hpp>
#include <concepts>
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

// ----------------------------------------------------------------------------

namespace {
struct no_scheduler {};

struct defines_scheduler {
    using scheduler_type = hacked::task::detail::inline_scheduler;
};

struct non_scheduler {};
struct defines_non_scheduler {
    using scheduler_type = non_scheduler;
};
} // namespace

int main() {
    static_assert(
        std::same_as<hacked::task::detail::task_scheduler, hacked::task::detail::scheduler_of_t<no_scheduler>>);
    static_assert(
        std::same_as<hacked::task::detail::inline_scheduler, hacked::task::detail::scheduler_of_t<defines_scheduler>>);
    // using type = hacked::task::detail::scheduler_of_t<defines_non_scheduler>;
}
