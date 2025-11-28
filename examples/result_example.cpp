// examples/result_example.cpp                                         -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>
#include <cassert>

namespace ex = beman::execution;

// ----------------------------------------------------------------------------

int main() {
    ex::sync_wait([]() -> hacked::execution::task<> {
        [[maybe_unused]] int result = co_await []() -> hacked::execution::task<int> { co_return 42; }();
        assert(result == 42);
    }());
}
