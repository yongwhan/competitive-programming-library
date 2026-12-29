// SPDX-License-Identifier: MIT
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "mathematics/binary_matrix_operations.hpp"

namespace {
class Input {
public:
    std::uint32_t next() {
        int ch;
        do {
            ch = read();
            if (ch == EOF) return 0;
        } while (ch <= ' ');
        std::uint32_t value = 0;
        while ('0' <= ch && ch <= '9') {
            value = value * 10 + static_cast<std::uint32_t>(ch - '0');
            ch = read();
        }
        return value;
    }

private:
    int read() {
        if (position_ == size_) {
            size_ = std::fread(buffer_.data(), 1, buffer_.size(), stdin);
            position_ = 0;
        }
        return size_ == 0 ? EOF : buffer_[position_++];
    }

    std::array<unsigned char, 1 << 16> buffer_{};
    std::size_t position_ = 0, size_ = 0;
};

std::vector<std::uint32_t> read_basis(Input& input) {
    std::vector<std::uint32_t> basis(input.next());
    for (auto& value : basis) value = input.next();
    return basis;
}

void append_number(std::string& line, std::uint32_t value) {
    char digits[10];
    const auto result = std::to_chars(digits, digits + sizeof(digits), value);
    line.append(digits, result.ptr);
}
}  // namespace

int main() {
    Input input;
    const auto cases = input.next();
    std::string line;
    for (std::uint32_t i = 0; i < cases; ++i) {
        const auto x = read_basis(input);
        const auto y = read_basis(input);
        const auto basis = cp::binary_basis_intersection(x, y);
        line.clear();
        append_number(line, static_cast<std::uint32_t>(basis.size()));
        for (const auto value : basis) {
            line.push_back(' ');
            append_number(line, value);
        }
        line.push_back('\n');
        std::fwrite(line.data(), 1, line.size(), stdout);
    }
}
