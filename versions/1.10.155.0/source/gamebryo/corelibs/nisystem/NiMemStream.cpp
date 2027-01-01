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

// @f4 0x141b402b0
// NiMemStream::NiMemStream   nimemstream.cpp:36
namespace f4m_141b402c0 {
uint64_t NiBinaryStream_ctor();
uint64_t NiMalloc_f(uint32_t);

extern unsigned char DAT_142e0f298[];

uint64_t NiMemStream_ctor(uint64_t arg1)
{
    NiBinaryStream_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x400;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e0f298);
    const uint64_t callResult2 = NiMalloc_f(0x400);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x30) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_141b402c0

// @f4 0x141b40300
// NiMemStream::~NiMemStream   nimemstream.cpp:51
namespace f4m_141b40310 {
extern "C" void* DAT_142e0f298;
extern "C" void NiFree_f(void* ptr);
extern "C" void NiBinaryStream_dtor(void* self);

struct NiMemStream_141b40310 {
    void* vtable;
    uint64_t unk08;
    void* buffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

extern "C" void NiMemStream_dtor(NiMemStream_141b40310* self)
{
    self->vtable = &DAT_142e0f298;
    if (self->unk30 == 0 && self->unk31 == 0) {
        NiFree_f(self->buffer);
    }
    NiBinaryStream_dtor(self);
}
}   // namespace f4m_141b40310

// @f4 0x141b40340
// NiMemStream::operator bool   nimemstream.cpp:60
namespace f4m_141b40350 {
class NiMemStream;

bool NiMemStream_op_convert(const NiMemStream*)
{
    return true;
}
}   // namespace f4m_141b40350

// @f4 0x141b40350
// NiMemStream::GetBufferInfo   nimemstream.cpp:140
namespace f4m_141b40360 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};



void NiMemStream_GetBufferInfo(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	apArg1->u8 = apThis->u20;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u20;
	apArg1->u20 = apThis->u18;
	unsigned __int64 v0 = apThis->u18;
	apArg1->u28 = v0;
}
}   // namespace f4m_141b40360

// @f4 0x141b40390
// NiMemStream::Seek   nimemstream.cpp:129
namespace f4m_141b403a0 {
// Moves a memory stream's position by an offset, when the new position stays inside the buffer; the stream's
// absolute position follows it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; absoluteCurrentPos after CommonLibF4 NiBinaryStream.h.
// src: RTTI (NiBinaryStream)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    size_t absoluteCurrentPos;
};

// src: RTTI (NiMemStream)
class NiMemStream : public NiBinaryStream
{
public:
    void NiMemStream_Seek(int64_t offset);

    unsigned char unknown010[0x8];
    size_t position;   // the read/write position in the buffer
    unsigned char unknown020[0x8];
    size_t size;       // the end of the buffer's data
};

void NiMemStream::NiMemStream_Seek(int64_t offset)
{
    int64_t target = static_cast<int64_t>(position) + offset;
    if (target >= 0 && static_cast<size_t>(target) < size)
    {
        position = target;
        absoluteCurrentPos = target;
    }
}
}   // namespace f4m_141b403a0

// @f4 0x141b403b0
// NiMemStream::Str   nimemstream.cpp:117
namespace f4m_141b403c0 {
struct Record_141b403c0
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18, field20, field28;
    unsigned char field30;
    unsigned char accessed;
};

// src: reasoned - returns the object pointer and marks the record as accessed.
void* GetObjectAndMarkAccessed(Record_141b403c0* record)
{
    void* object = record->object;
    record->accessed = 1;
    return object;
}
}   // namespace f4m_141b403c0

// @f4 0x141b403c0
// NiMemStream::Freeze   nimemstream.cpp:124
namespace f4m_141b403d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
    unsigned char unk31;
};
void NiMemStream_Freeze(UnknownRecord* record, unsigned char value)
{
    record->unk31 = value;
}
}   // namespace f4m_141b403d0

// @f4 0x141b403d0
// NiMemStream::DoRead   nimemstream.cpp:65
namespace f4m_141b403e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_141b403e0 {
    uint8_t unk00[0x10];
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

extern "C" uint64_t NiMemStream_DoRead(Cls_141b403e0* self, void* dest, uint64_t count)
{
    uint64_t avail = self->f20 - self->f18;
    if (count > avail) {
        count = avail;
    }
    void* src = reinterpret_cast<void*>(self->f10 + self->f18);
    memcpy_s(dest, count, src, count);
    self->f18 += count;
    return count;
}
}   // namespace f4m_141b403e0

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

// @f4 0x141b40510
// NiMemStream::`scalar deleting destructor'
namespace f4m_141b40520 {
extern const void* const DAT_142e0f298[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void NiFree_f(void* buffer);
void NiBinaryStream_dtor(void* stream);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiMemStream; REASONED deleting destructor that releases the stream's owned buffer.
void* DeleteNiMemStream(unsigned char* stream, uint32_t flags) {
    const bool releaseBuffer = stream[0x30] == 0;
    *reinterpret_cast<const void* const**>(stream) = DAT_142e0f298;
    if (releaseBuffer && !stream[0x31]) {
        NiFree_f(*reinterpret_cast<void**>(stream + 0x10));
    }
    NiBinaryStream_dtor(stream);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, stream, false);
    }
    return stream;
}
}   // namespace f4m_141b40520
