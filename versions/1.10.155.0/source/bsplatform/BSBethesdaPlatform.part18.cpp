#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <intrin.h>
#include <new>

// @f4 0x14257a220
// bnet::_impl::_detail::FixedString<char,256,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_14257a230 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* category, const char* message);

__forceinline void LogWarning(const char* message) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, message);
    }
}

struct FixedStringBuffer {
    void detail_FixedString_Append(const char* source, size_t length);

    uint64_t unk00;
    size_t size;
    char buffer[0x100];
};

// Appends up to length characters of source.
void FixedStringBuffer::detail_FixedString_Append(const char* source, size_t length) {
    if (source) {
        if (length) {
            if (size + length > 0xff) {
                LogWarning("Source is bigger than available space on buffer");
            }
            size_t available = 0xff - size;
            size_t count = std::min(available, length);
            memcpy(buffer + size, source, count);
            size += count;
            buffer[size] = 0;
        }
    } else if (length) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a230

// @f4 0x14257a440
// bnet::_impl::_detail::FixedString<char,33,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_14257a450 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void bnet_Logger_Log(int32_t level, const char* tag, const char* msg);

struct FixedString_14257a450 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x21];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_14257a450::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x20)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x20) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_14257a450

// @f4 0x14257a5c0
// bnet::_impl::_detail::FixedString<char,129,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_14257a5d0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern uint8_t DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const void* category, const char* message);

// A string in a fixed 128-byte buffer.
struct FixedString128 {
    void detail_FixedString_Append_2(const char* source, size_t length);

    uint64_t unk00;
    size_t length;
    char data[0x81];
};

// Appends length characters of source, truncating at the buffer size.
void FixedString128::detail_FixedString_Append_2(const char* source, size_t count) {
    if (source) {
        if (count) {
            if (length + count > 0x80 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
            size_t available = 0x80 - length;
            size_t copied = std::min(available, count);
            memcpy(data + length, source, copied);
            length += copied;
            data[length] = 0;
        }
    } else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a5d0
