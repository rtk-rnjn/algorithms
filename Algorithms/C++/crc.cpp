#include <cstdint>
#include <iostream>
#include <string>

uint32_t crc32(const std::string &data)
{
    uint32_t crc = 0xffffffff;
    for (unsigned char value : data)
    {
        crc ^= value;
        for (int bit = 0; bit < 8; ++bit)
        {
            const uint32_t mask = -(crc & 1U);
            crc = (crc >> 1) ^ (0xedb88320U & mask);
        }
    }
    return ~crc;
}

int main()
{
    std::cout << std::hex << crc32("123456789") << std::endl;
}
