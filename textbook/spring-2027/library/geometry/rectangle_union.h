#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

namespace cplib {

struct Rectangle {
    long long left, bottom, right, top;
};

// Ordered endpoints of magnitude at most 1e9. Zero-area rectangles are ignored.
inline long long rectangle_union_area(const std::vector<Rectangle>& rectangles) {
    struct Event {
        long long x, bottom, top;
        int delta;
    };
    std::vector<Event> events;
    std::vector<long long> ys;
    for (auto [left,bottom,right,top] : rectangles) {
        if (left == right || bottom == top) continue;
        events.push_back({left,bottom,top,1});
        events.push_back({right,bottom,top,-1});
        ys.push_back(bottom);
        ys.push_back(top);
    }
    if (events.empty()) return 0;
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    std::sort(events.begin(),events.end(),[](const Event& a,const Event& b) {
        return a.x < b.x;
    });

    struct Node {
        long long length = 0;
        int covers = 0;
    };
    std::vector<Node> tree(4*ys.size());
    auto update = [&](auto&& self, int node, int left, int right,
                      int from, int to, int delta) -> void {
        auto& state = tree[node];
        if (from <= left && right <= to) {
            state.covers += delta;
            assert(state.covers >= 0);
        } else {
            int mid = left+(right-left)/2;
            if (from < mid) self(self,2*node,left,mid,from,to,delta);
            if (mid < to) self(self,2*node+1,mid,right,from,to,delta);
        }
        if (state.covers > 0) state.length = ys[right]-ys[left];
        else if (right-left == 1) state.length = 0;
        else state.length = tree[2*node].length + tree[2*node+1].length;
    };

    long long area = 0, previous = events.front().x;
    for (std::size_t i = 0; i < events.size(); ) {
        long long x = events[i].x;
        area += (x-previous)*tree[1].length;
        do {
            auto [_,bottom,top,delta] = events[i++];
            int from = int(std::lower_bound(ys.begin(),ys.end(),bottom)-ys.begin());
            int to = int(std::lower_bound(ys.begin(),ys.end(),top)-ys.begin());
            update(update,1,0,int(ys.size())-1,from,to,delta);
        } while (i < events.size() && events[i].x == x);
        previous = x;
    }
    return area;
}

}  // namespace cplib
