// include/hacked/task/task.hpp                                        -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef INCLUDED_INCLUDE_HACKED_TASK_TASK
#define INCLUDED_INCLUDE_HACKED_TASK_TASK

#include <hacked/task/detail/affine_on.hpp>
#include <hacked/task/detail/allocator_of.hpp>
#include <hacked/task/detail/task_scheduler.hpp>
#include <hacked/task/detail/inline_scheduler.hpp>
#include <hacked/task/detail/into_optional.hpp>
#include <hacked/task/detail/task.hpp>
#include <hacked/task/detail/scheduler_of.hpp>
#include <hacked/task/detail/stop_source.hpp>

// ----------------------------------------------------------------------------

namespace hacked::task {
using affine_on_t = ::hacked::task::detail::affine_on_t;
template <typename Context>
using allocator_of_t = ::hacked::task::detail::allocator_of_t<Context>;
template <typename Context>
using scheduler_of_t = ::hacked::task::detail::scheduler_of_t<Context>;
template <typename Context>
using stop_source_of_t = ::hacked::task::detail::stop_source_of_t<Context>;

using task_scheduler   = ::hacked::task::detail::task_scheduler;
using inline_scheduler = ::hacked::task::detail::inline_scheduler;
using into_optional_t  = ::hacked::task::detail::into_optional_t;
using ::hacked::task::detail::into_optional;

using ::hacked::task::detail::change_coroutine_scheduler;
using ::hacked::task::detail::with_error;
} // namespace hacked::task

namespace hacked::execution {
using affine_on_t = ::hacked::task::detail::affine_on_t;
using ::hacked::task::affine_on;
template <typename Context>
using allocator_of_t = ::hacked::task::detail::allocator_of_t<Context>;
template <typename Context>
using scheduler_of_t = ::hacked::task::detail::scheduler_of_t<Context>;
template <typename Context>
using stop_source_of_t = ::hacked::task::detail::stop_source_of_t<Context>;

using task_scheduler   = ::hacked::task::detail::task_scheduler;
using inline_scheduler = ::hacked::task::detail::inline_scheduler;
using into_optional_t  = ::hacked::task::detail::into_optional_t;
using ::hacked::task::detail::into_optional;

using ::hacked::task::detail::change_coroutine_scheduler;
using ::hacked::task::detail::with_error;
template <typename T = void, typename Context = ::hacked::task::detail::default_environment>
using task = ::hacked::task::detail::task<T, Context>;
} // namespace hacked::execution

// ----------------------------------------------------------------------------

#endif
