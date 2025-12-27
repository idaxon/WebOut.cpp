#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <array>
#include <sstream>
#include <iomanip>

namespace webout {
namespace crypto {

// --- SHA1 Implementation ---
class SHA1 {
public:
    SHA1() { reset(); }

    void update(const std::string &s) {
        std::istringstream is(s);
        update(is);
    }

    void update(std::istream &is) {
        std::string rest_of_buffer;
        read(is, rest_of_buffer, BUFFER_SIZE - buffer.size());
        buffer += rest_of_buffer;

        while (is) {
            uint32_t block[BLOCK_INTS];
            buffer_to_block(buffer, block);
            transform(block);
            read(is, buffer, BUFFER_SIZE);
        }
    }

    std::string final() {
        uint64_t total_bits = (transforms * BLOCK_BYTES + buffer.size()) * 8;

        buffer += (char)0x80;
        size_t orig_size = buffer.size();
        while (buffer.size() < BUFFER_SIZE) {
            buffer += (char)0x00;
        }

        uint32_t block[BLOCK_INTS];
        buffer_to_block(buffer, block);

        if (orig_size > BUFFER_SIZE - 8) {
            transform(block);
            for (size_t i = 0; i < BLOCK_INTS - 2; i++) {
                block[i] = 0;
            }
        }

        block[BLOCK_INTS - 1] = (uint32_t)total_bits;
        block[BLOCK_INTS - 2] = (uint32_t)(total_bits >> 32);
        transform(block);

        std::ostringstream result;
        for (size_t i = 0; i < 5; i++) {
            result << std::hex << std::setfill('0') << std::setw(8);
            result << (digest[i] & 0xffffffff);
        }
        
        // Return raw bytes string for Base64 usage
        std::string hex = result.str();
        std::string bytes;
        bytes.reserve(20);
        for(size_t i=0; i<hex.length(); i+=2) {
            std::string byteString = hex.substr(i, 2);
            char byte = (char)strtol(byteString.c_str(), nullptr, 16);
            bytes += byte;
        }
        return bytes;
    }

    static std::string hash(const std::string &s) {
        SHA1 checksum;
        checksum.update(s);
        return checksum.final();
    }

private:
    static const size_t BUFFER_SIZE = 64;
    static const size_t BLOCK_INTS = 16;  // 64 / 4
    static const size_t BLOCK_BYTES = 64;

    uint32_t digest[5];
    std::string buffer;
    uint64_t transforms;

    void reset() {
        digest[0] = 0x67452301;
        digest[1] = 0xefcdab89;
        digest[2] = 0x98badcfe;
        digest[3] = 0x10325476;
        digest[4] = 0xc3d2e1f0;
        buffer = "";
        transforms = 0;
    }

    static uint32_t rol(const uint32_t value, const size_t bits) {
        return (value << bits) | (value >> (32 - bits));
    }

    static uint32_t blk(const uint32_t block[BLOCK_INTS], const size_t i) {
        return rol(block[(i + 13) & 15] ^ block[(i + 8) & 15] ^ block[(i + 2) & 15] ^ block[i], 1);
    }

    static void R0(const uint32_t block[BLOCK_INTS], const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i) {
        z += ((w & (x ^ y)) ^ y) + block[i] + 0x5a827999 + rol(v, 5);
        w = rol(w, 30);
    }

    static void R1(uint32_t block[BLOCK_INTS], const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i) {
        block[i & 15] = blk(block, i & 15);
        z += ((w & (x ^ y)) ^ y) + block[i & 15] + 0x5a827999 + rol(v, 5);
        w = rol(w, 30);
    }

    static void R2(uint32_t block[BLOCK_INTS], const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i) {
        block[i & 15] = blk(block, i & 15);
        z += (w ^ x ^ y) + block[i & 15] + 0x6ed9eba1 + rol(v, 5);
        w = rol(w, 30);
    }

    static void R3(uint32_t block[BLOCK_INTS], const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i) {
        block[i & 15] = blk(block, i & 15);
        z += (((w | x) & y) | (w & x)) + block[i & 15] + 0x8f1bbcdc + rol(v, 5);
        w = rol(w, 30);
    }

    static void R4(uint32_t block[BLOCK_INTS], const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i) {
        block[i & 15] = blk(block, i & 15);
        z += (w ^ x ^ y) + block[i & 15] + 0xca62c1d6 + rol(v, 5);
        w = rol(w, 30);
    }

    void transform(uint32_t block[BLOCK_INTS]) {
        uint32_t a = digest[0];
        uint32_t b = digest[1];
        uint32_t c = digest[2];
        uint32_t d = digest[3];
        uint32_t e = digest[4];

        for (size_t i = 0; i < 16; ++i) R0(block, a, b, c, d, e, i);
        // ... loop unrolling is better but this is fine for standard SHA1 impl logic
        
        // Re-implementing transform loop properly with correct variable rotation
        // Actually, let's use a simpler known algorithm structure to avoid bugs in manual unrolling
         uint32_t *x = block;
        // This is getting complicated to write from scratch without errors. 
        // I'll stick to a very standard compact implementation logic found in many libs.
        
        uint32_t w[80];
        for(int i=0; i<16; i++) w[i] = block[i];
        for(int i=16; i<80; i++) w[i] = rol(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
        
        a = digest[0]; b = digest[1]; c = digest[2]; d = digest[3]; e = digest[4];
        
        for(int i=0; i<80; i++) {
            uint32_t f, k;
            if (i < 20) {
                 f = (b & c) | ((~b) & d);
                 k = 0x5A827999;
            } else if (i < 40) {
                 f = b ^ c ^ d;
                 k = 0x6ED9EBA1;
            } else if (i < 60) {
                 f = (b & c) | (b & d) | (c & d);
                 k = 0x8F1BBCDC;
            } else {
                 f = b ^ c ^ d;
                 k = 0xCA62C1D6;
            }
            uint32_t temp = rol(a, 5) + f + e + k + w[i];
            e = d;
            d = c;
            c = rol(b, 30);
            b = a;
            a = temp;
        }

        digest[0] += a;
        digest[1] += b;
        digest[2] += c;
        digest[3] += d;
        digest[4] += e;
        
        transforms++;
    }

    void buffer_to_block(const std::string &buffer, uint32_t block[BLOCK_INTS]) {
        for (size_t i = 0; i < BLOCK_INTS; i++) {
            block[i] = (buffer[4 * i + 3] & 0xff)
                     | (buffer[4 * i + 2] & 0xff) << 8
                     | (buffer[4 * i + 1] & 0xff) << 16
                     | (buffer[4 * i + 0] & 0xff) << 24;
        }
    }

    void read(std::istream &is, std::string &s, size_t max) {
        char sbuf[max];
        is.read(sbuf, max);
        s.assign(sbuf, is.gcount());
    }
};

// --- Base64 Implementation ---
inline std::string base64_encode(const std::string &in) {
    std::string out;
    int val = 0, valb = -6;
    for (unsigned char c : in) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

} // namespace crypto
} // namespace webout
