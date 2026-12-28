// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SIMPLEX_HPP
#define CP_PRINT_SIMPLEX_HPP
#include <cmath>
#include <utility>
#include "mathematics/simplex_value.hpp"

namespace cp {
enum class LinearProgramStatus { optimal, infeasible, unbounded };
struct LinearProgramResult {
    LinearProgramStatus status;
    Real value = 0;
    RealVector x{};
};

inline LinearProgramResult simplex(const RealMatrix& a, const RealVector& b,
                                   const RealVector& c, Real eps = 1e-12L) {
    using Status = LinearProgramStatus;
    RealVector x;
    auto value = simplex_value(a,b,c,x,eps);
    if (value == -HUGE_VALL) return {Status::infeasible};
    if (value == HUGE_VALL) return {Status::unbounded};
    return {Status::optimal,value,std::move(x)};
}
} // namespace cp
#endif
