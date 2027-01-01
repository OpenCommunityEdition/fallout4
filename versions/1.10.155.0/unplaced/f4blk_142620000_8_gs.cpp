#include "f4_common.h"


// 1.10.163: 0x1426287e0
namespace f4m_1426287e0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_142628390(void* self, const char* src, size_t len) throw(...);
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_142628c30(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringBase_1426287e0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_1426287e0() : heap(0), cap(0) {}
    ~FixedStringBase_1426287e0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_1426287e0 : FixedStringBase_1426287e0 {
    size_t len;
    char inlineBuf[4048];
    FixedStringTmp_1426287e0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_142628390(this, s, n);
    }
    ~FixedStringTmp_1426287e0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_1426287e0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_1426287e0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_1426287e0::AssignChar_1426287e0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_1426287e0 tmp(src, srcLen);
    size_t req = FUN_14259b6f0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        FUN_142628c30(this, req);
        if (FUN_14259b6f0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_1426287e0
