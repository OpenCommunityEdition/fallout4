#include "f4_common.h"
#include <string.h>
#include <stdlib.h>


// 1.10.163: 0x142642260
namespace f4m_142642260 {
extern "C" {

struct sha1_state {
    uint64_t length;
    uint32_t state[5];
    uint32_t curlen;
    unsigned char buf[64];
};

union hash_state {
    struct sha1_state sha1;
};

static __forceinline uint32_t rol32(uint32_t word, int i) {
    return _lrotl(word, i);
}

static __forceinline uint32_t F0(uint32_t x, uint32_t y, uint32_t z) {
    return z ^ (x & (y ^ z));
}

static __forceinline uint32_t F1(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline uint32_t F2(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (z & (x | y));
}

static __forceinline uint32_t F3(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline void FF0(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F0(b, c, d) + e + wi + 0x5a827999u;
    b = rol32(b, 30);
}

static __forceinline void FF1(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F1(b, c, d) + e + wi + 0x6ed9eba1u;
    b = rol32(b, 30);
}

static __forceinline void FF2(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F2(b, c, d) + e + wi + 0x8f1bbcdcu;
    b = rol32(b, 30);
}

static __forceinline void FF3(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F3(b, c, d) + e + wi + 0xca62c1d6u;
    b = rol32(b, 30);
}

// src: LibTomCrypt sha1_compress 0x142642260
int sha1_compress(hash_state* md, unsigned char* buf) {
    uint32_t a, b, c, d, e;
    uint32_t W[80];
    uint32_t i;

    for (i = 0; i < 16; i++) {
        const unsigned char* p = buf + (4 * i);
        W[i] = (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    }

    a = md->sha1.state[0];
    b = md->sha1.state[1];
    c = md->sha1.state[2];
    d = md->sha1.state[3];
    e = md->sha1.state[4];

    for (i = 16; i < 80; i++) {
        W[i] = rol32(W[i - 3] ^ W[i - 8] ^ W[i - 14] ^ W[i - 16], 1);
    }

    for (i = 0; i < 20; ) {
        FF0(a, b, c, d, e, W[i++]);
        FF0(e, a, b, c, d, W[i++]);
        FF0(d, e, a, b, c, W[i++]);
        FF0(c, d, e, a, b, W[i++]);
        FF0(b, c, d, e, a, W[i++]);
    }

    for (; i < 40; ) {
        FF1(a, b, c, d, e, W[i++]);
        FF1(e, a, b, c, d, W[i++]);
        FF1(d, e, a, b, c, W[i++]);
        FF1(c, d, e, a, b, W[i++]);
        FF1(b, c, d, e, a, W[i++]);
    }

    for (; i < 60; ) {
        FF2(a, b, c, d, e, W[i++]);
        FF2(e, a, b, c, d, W[i++]);
        FF2(d, e, a, b, c, W[i++]);
        FF2(c, d, e, a, b, W[i++]);
        FF2(b, c, d, e, a, W[i++]);
    }

    for (; i < 80; ) {
        FF3(a, b, c, d, e, W[i++]);
        FF3(e, a, b, c, d, W[i++]);
        FF3(d, e, a, b, c, W[i++]);
        FF3(c, d, e, a, b, W[i++]);
        FF3(b, c, d, e, a, W[i++]);
    }

    md->sha1.state[0] = md->sha1.state[0] + a;
    md->sha1.state[1] = md->sha1.state[1] + b;
    md->sha1.state[2] = md->sha1.state[2] + c;
    md->sha1.state[3] = md->sha1.state[3] + d;
    md->sha1.state[4] = md->sha1.state[4] + e;

    return 0;
}

}
}   // namespace f4m_142642260
