// include/hacked/task/detail/with_error.hpp                           -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef INCLUDED_INCLUDE_HACKED_TASK_DETAIL_WITH_ERROR
#define INCLUDED_INCLUDE_HACKED_TASK_DETAIL_WITH_ERROR

#include <coroutine>
#include <utility>

// ----------------------------------------------------------------------------
/*
 * \brief Tag type used to indicate an error is produced.
 * \headerfile hacked/task/task.hpp <hacked/task/task.hpp>
 * \internal
 */
namespace hacked::task::detail {
template <typename E>
struct with_error {
    using type = ::std::remove_cvref_t<E>;
    type error;
};
template <typename E>
with_error(E&&) -> with_error<E>;

} // namespace hacked::task::detail

// ----------------------------------------------------------------------------

#endif
