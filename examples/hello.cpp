// examples/hello.cpp                                                 -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>
#include <iostream>

namespace ex = beman::execution;

int main() {
    return std::get<0>(ex::sync_wait([]() -> hacked::execution::task<int> {
                           std::cout << "Hello, world!\n";
                           co_return co_await ex::just(0);
                       }())
                           .value_or(std::tuple(-1)));
}
