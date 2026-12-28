// SPDX-License-Identifier: MIT
#include <cassert>

int main() {
    cp::RollbackDisjointSet sets(4);
    auto empty = sets.snapshot();
    assert(sets.components() == 4);
    sets.unite(0, 1);
    assert(sets.connected(0, 1));
    assert(sets.components() == 3);
    sets.rollback(empty);
    assert(!sets.connected(0, 1));
    assert(sets.components() == 4);
}
