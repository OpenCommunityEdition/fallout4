#include "f4_common.h"
#include <string.h>
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include <new>


// 1.10.163: 0x142684670
namespace f4m_142684670 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142684670 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xfa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf9f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142684670* self, size_t needed);

void DynFixedString_142684670::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142684670

// 1.10.163: 0x142684a50
namespace f4m_142684a50 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_1466a3ca8;
uint8_t FUN_1426b57b0(char *, char *, uint32_t);
uint64_t FUN_1426cdcf0(int);
uint32_t FUN_1426cdd20(uint8_t *, int, int64_t, uint32_t);
uint32_t FUN_1426cdf00(uint8_t *, int64_t, uint32_t);
uint32_t FUN_1426cdf90(uint8_t *, int64_t, int64_t);

uint32_t FUN_142684a50(int a1,int64_t a2,uint32_t a3,int64_t a4, uint32_t a5,int64_t a6,int64_t a7)
{
    uint32_t v1;
    uint64_t v2;
    uint8_t *_Memory;

    if (a2 == 0) {
        FUN_1426b57b0("key != NULL","src\\mac\\hmac\\hmac_memory.c",0x27);
    }
    if (a4 == 0) {
        FUN_1426b57b0("in != NULL","src\\mac\\hmac\\hmac_memory.c",0x28);
    }
    if (a6 == 0) {
        FUN_1426b57b0("out != NULL","src\\mac\\hmac\\hmac_memory.c",0x29);
    }
    if (a7 == 0) {
        FUN_1426b57b0("outlen != NULL","src\\mac\\hmac\\hmac_memory.c",0x2a);
    }
    v2 = FUN_1426cdcf0(a1);
    if ((int)v2 == 0) {
        if (*(vfunc_t **)(&DAT_1466a3ca8 + (int64_t)a1 * 0x80) != (vfunc_t *)0x0) {
            v2 = (**(vfunc_t **)(&DAT_1466a3ca8 + (int64_t)a1 * 0x80)) (a2,a3,a4,a5,a6,a7);
        }
        else {
            _Memory = (uint8_t *)(malloc(0x230));
            if (_Memory == (uint8_t *)0x0) {
                v2 = 0xd;
            }
            else {
                v1 = FUN_1426cdd20(_Memory,a1,a2,a3);
                v2 = (uint64_t)v1;
                if (v1 == 0) {
                    v1 = FUN_1426cdf00(_Memory,a4,a5);
                    v2 = (uint64_t)v1;
                    if (v1 == 0) {
                        v1 = FUN_1426cdf90(_Memory,a6,a7);
                        v2 = (uint64_t)v1;
                    }
                }
                free(_Memory);
            }
        }
    }
    return (uint32_t)(v2);
}
}   // namespace f4m_142684a50
