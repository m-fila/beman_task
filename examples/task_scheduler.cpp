// examples/task_scheduler.cpp                                         -*-C++-*-
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <hacked/task/task.hpp>
#include <beman/execution/execution.hpp>
#include <iostream>
#include <cstdlib>

namespace ex = beman::execution;

int main() {
    hacked::execution::inline_scheduler       isched;
    const hacked::execution::inline_scheduler cisched;
    hacked::execution::task_scheduler         asched(isched);
    const hacked::execution::task_scheduler   casched(cisched);

    return asched == isched && isched == asched && asched == cisched && cisched == casched && !(cisched != casched) &&
                   !(asched != isched)
               ? EXIT_SUCCESS
               : EXIT_FAILURE;
}
