#pragma once
#include <numeric>
#include <vector>

class RectangleGcd {
    struct Column {
        long long gcd = 0;
        int start = 0, width = 1, left = 0, right = 0;
    };
    struct Row { int left = 0, right = 0, cols = 0; };
    std::vector<Column> columns{Column{}};
    std::vector<Row> rows{Row{}};
    int height, root = 0;

    int fresh(Column node) {
        columns.push_back(node);
        return int(columns.size()) - 1;
    }
    int set_column(int p, int key, long long value) {
        if (!p) return fresh({value, key, 1, 0, 0});
        Column cur = columns[p];
        if (key < cur.start || key >= cur.start + cur.width) {
            unsigned diff = unsigned(key ^ cur.start);
            int bit = 31 - __builtin_clz(diff);
            int width = 1 << (bit + 1);
            int start = key & ~(width - 1);
            int leaf = fresh({value, key, 1, 0, 0});
            if (key < start + width / 2)
                return fresh({std::gcd(value, cur.gcd), start, width, leaf, p});
            return fresh({std::gcd(value, cur.gcd), start, width, p, leaf});
        }
        if (cur.width == 1) {
            columns[p].gcd = value;
            return p;
        }
        if (key < cur.start + cur.width / 2)
            cur.left = set_column(cur.left, key, value);
        else
            cur.right = set_column(cur.right, key, value);
        cur.gcd = std::gcd(columns[cur.left].gcd, columns[cur.right].gcd);
        columns[p] = cur;
        return p;
    }
    long long column_query(int p, int l, int r) const {
        if (!p) return 0;
        const Column& node = columns[p];
        int end = node.start + node.width;
        if (end <= l || r <= node.start) return 0;
        if (l <= node.start && end <= r) return node.gcd;
        return std::gcd(column_query(node.left, l, r),
                        column_query(node.right, l, r));
    }
    int assign_row(int p, int lo, int hi, int r, int c, long long value) {
        if (!p) {
            p = int(rows.size());
            rows.push_back({});
        }
        Row node = rows[p];
        if (hi - lo > 1) {
            int mid = lo + (hi - lo) / 2;
            if (r < mid) node.left = assign_row(node.left, lo, mid, r, c, value);
            else node.right = assign_row(node.right, mid, hi, r, c, value);
            value = std::gcd(column_query(rows[node.left].cols, c, c+1),
                             column_query(rows[node.right].cols, c, c+1));
        }
        node.cols = set_column(node.cols, c, value);
        rows[p] = node;
        return p;
    }
    long long query(int p, int lo, int hi, int l, int r, int c, int d) const {
        if (!p || hi <= l || r <= lo) return 0;
        if (l <= lo && hi <= r) return column_query(rows[p].cols, c, d);
        int mid = lo + (hi - lo) / 2;
        return std::gcd(query(rows[p].left, lo, mid, l, r, c, d),
                        query(rows[p].right, mid, hi, l, r, c, d));
    }

public:
    explicit RectangleGcd(int height, int update_budget = 22000) : height(height) {
        rows.reserve(1 + 31 * update_budget);
        columns.reserve(1 + 62 * update_budget);
    }
    void assign(int r, int c, long long value) {
        root = assign_row(root, 0, height, r, c, value);
    }
    // Both upper endpoints are exclusive.
    long long gcd(int r, int c, int u, int v) const {
        return r < u && c < v ? query(root, 0, height, r, u, c, v) : 0;
    }
};
