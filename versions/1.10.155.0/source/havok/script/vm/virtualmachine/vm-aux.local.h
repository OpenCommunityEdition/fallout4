#pragma once

namespace hkbInternal { struct HksFile; }

namespace hkbInternal {

struct fileReaderData {
    int specialFirstLine;  // 0x0
    hkbInternal::HksFile * file;  // 0x8
    char buffer[2048];  // 0x10
};

struct bufferReaderData {
    const char * m_data;  // 0x0
    unsigned __int64 m_size;  // 0x8
};

}  // namespace hkbInternal
