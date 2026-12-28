// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <random>
#include <vector>

#include "mathematics/real_linear_system.hpp"
#include "mathematics/simplex.hpp"
#include "mathematics/simplex_value.hpp"

namespace {

bool near(long double a, long double b) {
    return std::abs(a-b) < 1e-8L * std::max({1.L, std::abs(a), std::abs(b)});
}

void test_real_systems() {
    assert(!cp::solve_real_system({{1, 2}, {1, 3}}, 1));
    assert(!cp::solve_real_system({{1}}, 0));
    assert(cp::solve_real_system({{0}}, 0)->particular.empty());
    assert(cp::solve_real_system({}, 3)->kernel.size() == 3);
    const auto scaled = cp::solve_real_system({{0, 1e-22L, 3e-22L}, {2e10L, 0, 8e10L}}, 2);
    assert(scaled && scaled->kernel.empty());
    assert(near(scaled->particular[0], 4) && near(scaled->particular[1], 3));

    std::mt19937 random(579);
    for (int trial = 0; trial < 300; ++trial) {
        const std::size_t variables = 1 + random()%10, rank = random()%(variables+1);
        cp::RealMatrix a(rank, std::vector<long double>(variables+1));
        for (std::size_t i = 0; i < rank; ++i) {
            a[i][i] = i+1;
            for (std::size_t j = rank; j <= variables; ++j)
                a[i][j] = int(random()%19)-9;
        }
        for (int k = 0; k < 3; ++k) {
            std::vector<long double> row(variables+1);
            for (std::size_t i = 0; i < rank; ++i) {
                const int coefficient = int(random()%9)-4;
                for (std::size_t j = 0; j <= variables; ++j) row[j] += a[i][j]*coefficient;
            }
            a.push_back(row);
        }
        std::shuffle(a.begin(), a.end(), random);
        const auto solution = cp::solve_real_system(a, variables);
        assert(solution && solution->kernel.size() == variables-rank);
        auto dot = [&](const auto& row, const auto& x) {
            long double sum = 0;
            for (std::size_t j = 0; j < variables; ++j) sum += row[j]*x[j];
            return sum;
        };
        for (const auto& row : a) {
            assert(near(dot(row, solution->particular), row.back()));
            for (const auto& v : solution->kernel) assert(near(dot(row, v), 0));
        }
        for (std::size_t i = 0; i < solution->kernel.size(); ++i)
            for (std::size_t j = 0; j < solution->kernel.size(); ++j)
                assert(near(solution->kernel[i][rank+j], i == j));
    }
}

void test_simplex_value() {
    cp::RealVector x;
    const auto optimum = cp::simplex_value({{-1}, {1}}, {-2, 5}, {1}, x);
    assert(near(optimum,5) && x.size() == 1 && near(x[0],5));
    assert(cp::simplex_value({{-1}, {1}}, {-2, 1}, {1}, x) == -HUGE_VALL);
    assert(cp::simplex_value({{-1}}, {-2}, {1}, x) == HUGE_VALL);
}

void test_simplex_statuses() {
    using Status = cp::LinearProgramStatus;
    const auto bounded = cp::simplex({{-1}, {1}}, {-2, 5}, {1});
    assert(bounded.status == Status::optimal && near(bounded.x[0], 5));
    const auto lower = cp::simplex({{-1}, {1}}, {-2, 5}, {-1});
    assert(lower.status == Status::optimal && near(lower.value, -2));
    assert(cp::simplex({{-1}, {1}}, {-2, 1}, {1}).status == Status::infeasible);
    assert(cp::simplex({{-1}}, {-2}, {1}).status == Status::unbounded);
    assert(cp::simplex({}, {}, {1}).status == Status::unbounded);
    assert(cp::simplex({{}}, {-1}, {}).status == Status::infeasible);
    assert(cp::simplex({{}}, {0}, {}).status == Status::optimal);
    assert(cp::simplex({{1}, {1}, {-1}}, {0, 0, 0}, {1}).status == Status::optimal);
    // Beale's cycling example has a bounded optimum of one.
    const auto cycling = cp::simplex({{0.5L, -5.5L, -2.5L, 9},
                                     {0.5L, -1.5L, -0.5L, 1}, {1, 0, 0, 0}},
                                    {0, 0, 1}, {10, -57, -9, -24});
    assert(cycling.status == Status::optimal && near(cycling.value, 1));
}

void test_simplex_against_vertices() {
    std::mt19937 random(61810);
    auto coefficient = [&] { return static_cast<long double>(int(random()%13)-6); };
    for (int trial = 0; trial < 600; ++trial) {
        cp::RealMatrix a{{1, 0}, {0, 1}};
        std::vector<long double> b{10, 10};
        const auto c0 = coefficient(), c1 = coefficient();
        for (int i = 0; i < 5; ++i) {
            a.push_back({coefficient(), coefficient()});
            b.push_back(coefficient() * 4);
        }
        const auto result = cp::simplex(a, b, {c0, c1});
        a.push_back({-1, 0});
        a.push_back({0, -1});
        b.push_back(0);
        b.push_back(0);
        auto valid = [&](long double x, long double y) {
            for (std::size_t k = 0; k < a.size(); ++k)
                if (a[k][0]*x + a[k][1]*y > b[k]+1e-9L) return false;
            return true;
        };
        auto optimum = -std::numeric_limits<long double>::infinity();
        for (std::size_t i = 0; i < a.size(); ++i) for (std::size_t j = 0; j < i; ++j) {
            const auto det = a[i][0]*a[j][1] - a[i][1]*a[j][0];
            if (!det) continue;
            const auto x = (b[i]*a[j][1] - a[i][1]*b[j])/det;
            const auto y = (a[i][0]*b[j] - b[i]*a[j][0])/det;
            if (valid(x, y)) optimum = std::max(optimum, x*c0 + y*c1);
        }
        if (std::isfinite(optimum)) {
            assert(result.status == cp::LinearProgramStatus::optimal);
            assert(valid(result.x[0], result.x[1]));
            assert(near(result.value, optimum));
            assert(near(c0*result.x[0] + c1*result.x[1], result.value));
        } else {
            assert(result.status == cp::LinearProgramStatus::infeasible);
        }
    }
}

} // namespace

int main() {
    test_real_systems();
    test_simplex_statuses();
    test_simplex_value();
    test_simplex_against_vertices();
}
