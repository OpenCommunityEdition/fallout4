#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9860
// ?ToString@UUID@_impl@bnet@@QEAAPEBDXZ
namespace f4m_1426b9870 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* impl_UUID_ToString(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426b9870

// @f4 0x1426b9870
// ?format@?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426b9880 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b9880

// @f4 0x1426b98a0
// ?reserve@?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b98b0 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int level, const char* fmt, const char* tag);
void std_vector_Reallocate(void* buf, uint64_t cap);
}

struct _1426b98b0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 40 bytes.
// src: reasoned name
void ReserveWithLog_1426b98b0(_1426b98b0_Buf* s, uint64_t count) {
    if (count <= 0x28) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(s, count);
    }
}
}   // namespace f4m_1426b98b0

// @f4 0x1426b9930
// ?vFormat@?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1426b9940 {
extern int impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9940 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x28];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x27);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void detail_FixedString_reserve(DynFixedString_1426b9940* self, size_t needed);

int DynFixedString_1426b9940::FormatV(const char* fmt, va_list args) {
    int needed = impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            detail_FixedString_reserve(this, neededSize + 1);
        }
        int written = impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426b9940
