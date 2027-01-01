#pragma once

class hkBool;

struct hclVectorBuffer {
    enum Flags {
        HCL_VBUFFER_SIMD_SUPPORT = 1,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclVectorBuffer();
    hkBool isSimdSupported() const;
    void * m_bufferStart;  // 0x0
    unsigned int m_numElements;  // 0x8
    unsigned char m_stride;  // 0xc
    unsigned int m_flags;  // 0x10
};
