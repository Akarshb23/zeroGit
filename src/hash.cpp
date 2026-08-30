#include "hash.h"
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <vector>
namespace {
uint32_t leftRotate(uint32_t value, uint32_t bits) {
    return (value << bits) | (value >> (32 - bits));
}
}
std::string sha1(const std::string& data) {
    std::vector<uint8_t> message(data.begin(), data.end());
    uint64_t originalBitLength =
        static_cast<uint64_t>(message.size()) * 8;

    message.push_back(0x80);

    while ((message.size() % 64) != 56) {
        message.push_back(0x00);
    }

    for (int i = 7; i >= 0; --i) {
        message.push_back(
            static_cast<uint8_t>(
                (originalBitLength >> (i * 8)) & 0xff
            )
        );
    }

    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    for (size_t offset = 0; offset < message.size(); offset += 64) {

        uint32_t w[80] = {};

        for (int i = 0; i < 16; ++i) {
            w[i] =
                (static_cast<uint32_t>(message[offset + i * 4]) << 24) |
                (static_cast<uint32_t>(message[offset + i * 4 + 1]) << 16) |
                (static_cast<uint32_t>(message[offset + i * 4 + 2]) << 8) |
                (static_cast<uint32_t>(message[offset + i * 4 + 3]));
        }

        for (int i = 16; i < 80; ++i) {
            w[i] = leftRotate(
                w[i - 3] ^
                w[i - 8] ^
                w[i - 14] ^
                w[i - 16],
                1
            );
        }

        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t c = h2;
        uint32_t d = h3;
        uint32_t e = h4;

        for (int i = 0; i < 80; ++i) {

            uint32_t f;
            uint32_t k;

            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999;
            }
            else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            }
            else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            }
            else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }

            uint32_t temp =
                leftRotate(a, 5) +
                f +
                e +
                k +
                w[i];

            e = d;
            d = c;
            c = leftRotate(b, 30);
            b = a;
            a = temp;
        }
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
    }
    std::stringstream result;

    result << std::hex << std::setfill('0')
           << std::setw(8) << h0
           << std::setw(8) << h1
           << std::setw(8) << h2
           << std::setw(8) << h3
           << std::setw(8) << h4;

    return result.str();
}