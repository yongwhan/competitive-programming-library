# Modular power

[Header source](../../../include/mathematics/modular_power.hpp) · [All reference guides](../../headers.md)

Raise an unsigned integer to a power modulo a compile-time constant.

## API

Call `cp::modular_power<Mod>(base, exponent)` with unsigned 64-bit values. The modulus is a 32-bit integer greater than one.

## Correctness sketch

Binary exponentiation multiplies the result for each set exponent bit and squares the base after each bit. Reduce after each multiplication. Once reduced, two factors fit in 64 bits.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/modular_power.hpp"

int main() {
    std::cout << cp::modular_power<11>(3, 5) << '\n';
}
```

```text
1
```

## Contest edge cases

An exponent of zero returns one. The modulus need not be prime.
