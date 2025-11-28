// examples/c++now-cancel.cpp                                         -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// ----------------------------------------------------------------------------

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>

namespace ex = beman::execution;

// ----------------------------------------------------------------------------
namespace {
hacked::execution::task<> cancel() { co_await ex::just_stopped(); }
} // namespace

int main() { ex::sync_wait(cancel()); }
