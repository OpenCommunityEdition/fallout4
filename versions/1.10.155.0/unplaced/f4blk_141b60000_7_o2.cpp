#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>


// 1.10.163: 0x141b67f40
namespace f4m_141b67f40 {
/* adler32.c -- compute the Adler-32 checksum of a data stream
 * Copyright (C) 1995-2011, 2016 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h.
 * Adapted from local zlib1.3.1 algorithm with32-bit length; macros expanded.
 */
const unsigned long BASE=65521UL;
const unsigned int NMAX=5552;
unsigned long FUN_141b67f40(unsigned long adler, const unsigned char* buf, unsigned int len) {
    unsigned long sum2;
    unsigned n;

    /* split Adler-32 into component sums */
    sum2 = (adler >> 16) & 0xffff;
    adler &= 0xffff;

    /* in case user likes doing a byte at a time, keep it fast */
    if (len == 1) {
        adler += buf[0];
        if (adler >= BASE)
            adler -= BASE;
        sum2 += adler;
        if (sum2 >= BASE)
            sum2 -= BASE;
        return adler | (sum2 << 16);
    }

    /* initial Adler-32 value (deferred check for len == 1 speed) */
    if (buf == 0)
        return 1L;

    /* in case short lengths are provided, keep it somewhat fast */
    if (len < 16) {
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        if (adler >= BASE)
            adler -= BASE;
        sum2%=BASE;            /* only added so many BASE's */
        return adler | (sum2 << 16);
    }

    /* do length NMAX blocks -- requires just one modulo operation */
    while (len >= NMAX) {
        len -= NMAX;
        n = NMAX / 16;          /* NMAX is divisible by 16 */
        do {
                        adler+=buf[0];sum2+=adler;
            adler+=buf[1];sum2+=adler;
            adler+=buf[2];sum2+=adler;
            adler+=buf[3];sum2+=adler;
            adler+=buf[4];sum2+=adler;
            adler+=buf[5];sum2+=adler;
            adler+=buf[6];sum2+=adler;
            adler+=buf[7];sum2+=adler;
            adler+=buf[8];sum2+=adler;
            adler+=buf[9];sum2+=adler;
            adler+=buf[10];sum2+=adler;
            adler+=buf[11];sum2+=adler;
            adler+=buf[12];sum2+=adler;
            adler+=buf[13];sum2+=adler;
            adler+=buf[14];sum2+=adler;
            adler+=buf[15];sum2+=adler;          /* 16 sums unrolled */
            buf += 16;
        } while (--n);
        adler%=BASE;
        sum2%=BASE;
    }

    /* do remaining bytes (less than NMAX, still just one modulo) */
    if (len) {                  /* avoid modulos if none remaining */
        while (len >= 16) {
            len -= 16;
                        adler+=buf[0];sum2+=adler;
            adler+=buf[1];sum2+=adler;
            adler+=buf[2];sum2+=adler;
            adler+=buf[3];sum2+=adler;
            adler+=buf[4];sum2+=adler;
            adler+=buf[5];sum2+=adler;
            adler+=buf[6];sum2+=adler;
            adler+=buf[7];sum2+=adler;
            adler+=buf[8];sum2+=adler;
            adler+=buf[9];sum2+=adler;
            adler+=buf[10];sum2+=adler;
            adler+=buf[11];sum2+=adler;
            adler+=buf[12];sum2+=adler;
            adler+=buf[13];sum2+=adler;
            adler+=buf[14];sum2+=adler;
            adler+=buf[15];sum2+=adler;
            buf += 16;
        }
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        adler%=BASE;
        sum2%=BASE;
    }

    /* return recombined sums */
    return adler | (sum2 << 16);
}
}   // namespace f4m_141b67f40
