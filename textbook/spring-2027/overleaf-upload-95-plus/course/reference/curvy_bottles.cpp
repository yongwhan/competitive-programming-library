#include <boost/multiprecision/cpp_dec_float.hpp>
#include <iomanip>
#include <iostream>
#include <vector>

using Real = boost::multiprecision::cpp_dec_float_100;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const Real pi = acos(Real(-1));
    int degree, case_number = 0;
    while (std::cin >> degree) {
        std::vector<Real> coefficient(degree + 1);
        for (Real& value : coefficient) std::cin >> value;
        Real bottom, top;
        int increment;
        std::cin >> bottom >> top >> increment;
        Real height = top - bottom;

        // Compose P(bottom + height*t) by polynomial Horner.
        std::vector<Real> shifted{coefficient.back()};
        for (int i = degree - 1; i >= 0; --i) {
            std::vector<Real> next(shifted.size() + 1);
            for (std::size_t j = 0; j < shifted.size(); ++j) {
                next[j] += bottom * shifted[j];
                next[j + 1] += height * shifted[j];
            }
            next[0] += coefficient[i];
            shifted.swap(next);
        }

        // Store the coefficients of V(t)/t.
        std::vector<Real> integral(2 * degree + 1);
        for (int i = 0; i <= degree; ++i)
            for (int j = 0; j <= degree; ++j)
                integral[i + j] += shifted[i] * shifted[j];
        for (int k = 0; k <= 2 * degree; ++k)
            integral[k] *= pi * height / (k + 1);
        auto volume = [&](const Real& t) -> Real {
            Real result = 0;
            for (auto it = integral.rbegin(); it != integral.rend(); ++it)
                result = result * t + *it;
            return result * t;
        };

        Real total = volume(1);
        std::cout << "Case " << ++case_number << ": " << std::fixed
                  << std::setprecision(2) << total << '\n';
        if (total < increment) {
            std::cout << "insufficient volume\n";
            continue;
        }
        for (int mark = 1; mark <= 8 && mark * increment <= total; ++mark) {
            Real lo = 0, hi = 1;
            for (int step = 0; step < 60; ++step) {
                Real mid = (lo + hi) / 2;
                if (volume(mid) < mark * increment) lo = mid;
                else hi = mid;
            }
            if (mark > 1) std::cout << ' ';
            std::cout << hi * height;
        }
        std::cout << '\n';
    }
}
