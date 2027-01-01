#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40250
// NiMemStream::NiMemStream   nimemstream.cpp:22
namespace f4m_141b40260 {
// NiMemStream constructor. src: RTTI (vtable ??_7NiMemStream@@6B@ and base ??_7NiBinaryStream@@6B@)

void NiBinaryStream_ctor(void* p);

class NiBinaryStream {
public:
    NiBinaryStream(void* p) { NiBinaryStream_ctor(p); }
};

class NiMemStream : public NiBinaryStream {
public:
    NiMemStream(void* buffer, uint64_t size);
    virtual ~NiMemStream() = 0;

    uint64_t reserved8;
    void* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    bool field30;
    bool field31;
};

NiMemStream::NiMemStream(void* buffer, uint64_t size) : NiBinaryStream((void*)this) {
    this->field10 = buffer;
    this->field18 = 0;
    this->field28 = size;
    this->field20 = size;
    this->field30 = true;
    this->field31 = false;
}
}   // namespace f4m_141b40260

// @f4 0x141b40430
// NiMemStream::DoWrite   nimemstream.cpp:81
namespace f4m_141b40440 {
void* NiMalloc(size_t size);
void NiFree(void* p);

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    void* pad08;
};

class NiMemStream : public NiBinaryStream
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* pBuffer, size_t uiBytes);

    char* m_pBuffer;
    size_t m_uiPos;
    size_t m_uiEnd;
    size_t m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};

// src: PC_PDB_2019 0x141b40440
size_t NiMemStream::DoWrite(const void* pBuffer, size_t uiBytes)
{
    if (m_bUserMemory)
        return 0;

    size_t uiRemaining = m_uiAllocSize - m_uiPos;
    if (uiBytes > uiRemaining)
    {
        size_t uiNewSize;
        if (uiBytes <= m_uiAllocSize + uiRemaining)
            uiNewSize = m_uiAllocSize * 2;
        else
            uiNewSize = m_uiAllocSize - uiRemaining + uiBytes;

        char* pNewBuffer = (char*)NiMalloc(uiNewSize);
        memcpy_s(pNewBuffer, m_uiEnd, m_pBuffer, m_uiEnd);
        NiFree(m_pBuffer);
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = uiNewSize;
    }

    memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
    m_uiPos += uiBytes;
    if (m_uiPos > m_uiEnd)
        m_uiEnd = m_uiPos;
    return uiBytes;
}
}   // namespace f4m_141b40440
