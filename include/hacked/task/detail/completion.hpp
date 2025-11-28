// include/hacked/task/detail/completion.hpp                           -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef INCLUDED_INCLUDE_HACKED_TASK_DETAIL_COMPLETION
#define INCLUDED_INCLUDE_HACKED_TASK_DETAIL_COMPLETION

#include <beman/execution/execution.hpp>

// ----------------------------------------------------------------------------

namespace hacked::task::detail {
template <typename R>
struct completion {
    using type = ::beman::execution::set_value_t(R);
};
template <>
struct completion<void> {
    using type = ::beman::execution::set_value_t();
};

template <typename R>
using completion_t = typename hacked::task::detail::completion<R>::type;

} // namespace hacked::task::detail

// ----------------------------------------------------------------------------

#endif
