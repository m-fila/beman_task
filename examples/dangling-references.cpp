// examples/dangling-references.cpp                                   -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <beman/execution/execution.hpp>
#include <hacked/task/task.hpp>
#include <utility>
#include <functional>
#include <string>

namespace ex = beman::execution;

// ----------------------------------------------------------------------------

namespace {
hacked::execution::task<int, ex::empty_env>  do_work(std::string) { /* work */ co_return 0; };
hacked::execution::task<void, ex::empty_env> execute_all() {
    co_await ex::when_all(do_work("arguments 1"), do_work("arguments 2"));
    co_return;
}

struct error_env {
    using error_types = ex::completion_signatures<ex::set_error_t(int)>;
};
} // namespace

int main() {
    ex::sync_wait([]() -> hacked::execution::task<hacked::execution::with_error<int>, error_env> { co_return hacked::execution::with_error<int>{42}; }());

    ex::sync_wait(execute_all());
    ex::sync_wait([]() -> hacked::execution::task<void, ex::empty_env> {
        auto t = [](const int /* this would be added: &*/ v) -> hacked::execution::task<int, ex::empty_env> { co_return v; }(42);
        [[maybe_unused]] auto v = co_await std::move(t);
    }());
}
