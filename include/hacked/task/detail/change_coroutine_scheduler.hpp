// include/hacked/task/detail/change_coroutine_scheduler.hpp           -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef INCLUDED_INCLUDE_HACKED_TASK_DETAIL_CHANGE_COROUTINE_SCHEDULER
#define INCLUDED_INCLUDE_HACKED_TASK_DETAIL_CHANGE_COROUTINE_SCHEDULER

#include <beman/execution/execution.hpp>
#include <hacked/task/detail/task_scheduler.hpp>
#include <coroutine>
#include <type_traits>

// ----------------------------------------------------------------------------

namespace hacked::task::detail {
template <::beman::execution::scheduler Scheduler>
struct change_coroutine_scheduler {
    using type = Scheduler;
    type scheduler;

    template <::beman::execution::scheduler S>
    change_coroutine_scheduler(S&& s) : scheduler(::std::forward<S>(s)) {}

    constexpr bool await_ready() const { return false; }
    template <typename P>
    bool await_suspend(::std::coroutine_handle<P> h) {
        this->scheduler = h.promise().change_scheduler(std::move(this->scheduler));
        return false;
    }
    type await_resume() { return this->scheduler; }
};
template <::beman::execution::scheduler S>
change_coroutine_scheduler(S&&) -> change_coroutine_scheduler<::hacked::task::detail::task_scheduler>;
} // namespace hacked::task::detail

// ----------------------------------------------------------------------------

#endif
