#include "f4_common.h"


// @f4 0x14269ea80
// ?Set@?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_14269ea90 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void detail_FixedString_Append(void* self, const char* src, size_t len) throw(...);
size_t impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void detail_FixedString_resize(void* self, size_t newLen) throw(...);
void bnet_Logger_Log(int level, const char* fmt, ...);
}

struct FixedStringBase_14269ea90 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_14269ea90() : heap(0), cap(0) {}
    ~FixedStringBase_14269ea90() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_14269ea90 : FixedStringBase_14269ea90 {
    size_t len;
    char inlineBuf[256];
    FixedStringTmp_14269ea90(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        detail_FixedString_Append(this, s, n);
    }
    ~FixedStringTmp_14269ea90() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_14269ea90 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_14269ea90(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_14269ea90::AssignChar_14269ea90(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_14269ea90 tmp(src, srcLen);
    size_t req = impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        detail_FixedString_resize(this, req);
        if (impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_14269ea90
