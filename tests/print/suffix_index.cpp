// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <string>

int main() {
    std::mt19937 rng(90177);
    for (std::size_t n = 0; n < 48; ++n) for (int trial = 0; trial < 32; ++trial) {
        std::string text(n,'\0');
        for (auto& byte : text) {
            byte = static_cast<char>(rng() % (trial % 2 ? 256 : 3));
        }
        cp::Indices expected(n);
        std::iota(expected.begin(),expected.end(),std::size_t{0});
        auto less_byte = [](unsigned char a, unsigned char b) { return a < b; };
        std::sort(expected.begin(),expected.end(),[&](auto a, auto b) {
            return std::lexicographical_compare(text.begin()+a,text.end(),
                                                text.begin()+b,text.end(),less_byte);
        });
        const auto [order,lcp] = cp::suffix_index(text);
        assert(order == expected && lcp.size() == n-(n != 0));
        for (std::size_t i = 1; i < n; ++i) {
            auto a = expected[i-1], b = expected[i];
            std::size_t shared = 0;
            while (a+shared < n && b+shared < n && text[a+shared] == text[b+shared]) ++shared;
            assert(lcp[i-1] == shared);
        }
    }
}
