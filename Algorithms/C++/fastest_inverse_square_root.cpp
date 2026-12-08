#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>

float fast_inverse_square_root(float value)
{
    if (value <= 0) throw std::invalid_argument("value must be positive");
    const float half = value * 0.5F;
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    bits = 0x5f3759dfU - (bits >> 1);
    float estimate;
    std::memcpy(&estimate, &bits, sizeof(estimate));
    estimate *= 1.5F - half * estimate * estimate;
    return estimate;
}

int main()
{
    std::cout << fast_inverse_square_root(4.0F) << std::endl;
}
