// examples/issue-symmetric-transfer.cpp                              -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>
#include <functional>
#define NODEBUG
#include <cassert>

namespace ex = beman::execution;

template <typename Env>
hacked::execution::task<void, Env> test() {
    for (std::size_t i{}; i < 1000000; ++i) {
        // co_await std::invoke([]() -> hacked::execution::task<> { co_await ex::just(); });
        co_await std::invoke([]() -> hacked::execution::task<> { co_return; });
    }
}

int main() {
    struct affine_env {};
    struct inline_env {
        using scheduler_type = hacked::execution::inline_scheduler;
    };
    [[maybe_unused]] auto env   = affine_env{};
    [[maybe_unused]] auto sched = inline_env::scheduler_type{};

    // ex::sync_wait(test<affine_env>()); // OK
    // ex::sync_wait(test<inline_env>()); // error: stack overflow without symmetric transfer
}
