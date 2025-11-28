// examples/co_await-task.cpp                                         -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>
#include <iostream>

namespace ex = beman::execution;

// ----------------------------------------------------------------------------

auto inner() -> hacked::execution::task<> { co_return; }

auto outer() -> hacked::execution::task<> {
    for (int i{}; i < 10; ++i) {
        co_await inner();
    }
    co_return;
}

auto main() -> int {
    std::cout << std::unitbuf;
    ex::sync_wait(outer());
}
