#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;

template <class T, T POLYNOMIAL>
class hkCrcStreamWriter : public hkStreamWriter {
public:
    hkCrcStreamWriter(T startCrc) : m_crc(~startCrc) {}
    virtual hkBool isOk() const;

    virtual int write(const void *buffer, int numBytes) {
        const unsigned char *bytes = static_cast<const unsigned char *>(buffer);
        T crc = m_crc;
        for (int i = 0; i < numBytes; ++i) {
            crc = calcPermute((crc ^ bytes[i]) & 0xff) ^ (crc >> 8);
        }
        m_crc = crc;
        return numBytes;
    }

    T getCrc() const { return ~m_crc; }

    __forceinline static T calcPermute(T value) {
        for (int i = 0; i < 8; ++i) {
            if (value & 1) {
                value = (value >> 1) ^ POLYNOMIAL;
            } else {
                value >>= 1;
            }
        }
        return value;
    }

protected:
    T m_crc;
};

class hkCrc32StreamWriter : public hkCrcStreamWriter<unsigned int, 3988292384> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCrc32StreamWriter);
    hkCrc32StreamWriter(unsigned int startCrc) : hkCrcStreamWriter<unsigned int, 3988292384>(startCrc) {}
};

class hkCrc64StreamWriter : public hkCrcStreamWriter<unsigned __int64, -3932672073523589310> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCrc64StreamWriter);
    hkCrc64StreamWriter(unsigned __int64);
    static const unsigned __int64 g_crc64lookupTable[256];
};
