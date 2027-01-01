#pragma once
#include <stdio.h>

namespace hkbInternal {

struct HksFile {
    hkbInternal::_iobuf * m_file;  // 0x0
    void * (*m_allocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x8
    void * m_allocatorUD;  // 0x10
};

}  // namespace hkbInternal
