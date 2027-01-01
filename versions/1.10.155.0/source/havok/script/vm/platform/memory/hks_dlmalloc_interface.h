#pragma once

namespace hkbInternal {

class HksFixedHeapSettings {
public:
    HksFixedHeapSettings();
    unsigned __int64 m_size;  // 0x0
    void * (*m_allocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x8
    void * m_userdata;  // 0x10
    unsigned __int64 (*m_outofmemory)(void *, unsigned __int64);  // 0x18
    unsigned int m_lowMemoryWarningPercent;  // 0x20
    void (*m_lowMemoryWarn)(void *, unsigned __int64, unsigned __int64);  // 0x28
};

}  // namespace hkbInternal
