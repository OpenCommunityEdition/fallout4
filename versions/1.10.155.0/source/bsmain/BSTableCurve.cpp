#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141d094a0
// BSTableCurve::BSTableCurve   bstablecurve.cpp:113
namespace f4m_141d094b0 {
extern long NiRefObject_ms_uiObjects;

struct NiRefObject
{
    virtual void unknown000();
    uint32_t unknown008;

    NiRefObject() : unknown008(0)
    {
        InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct BSTableCurve : NiRefObject
{
    void* unknown010;
    uint32_t unknown018;

    BSTableCurve() : unknown010(nullptr), unknown018(0)
    {
    }
};

BSTableCurve* BSTableCurve_ctor(BSTableCurve* object)
{
    __assume(object != nullptr);
    new (object) BSTableCurve();
    return object;
}
}   // namespace f4m_141d094b0

// @f4 0x141d094e0
// BSTableCurve::~BSTableCurve   bstablecurve.cpp:123
namespace f4m_141d094f0 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142e35050[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint32_t NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSTableCurve_dtor(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[2];
  *argument1 = (uint64_t)DAT_142e35050;
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = (uint64_t)DAT_142c4cc38;
  _InterlockedDecrement((long *)(&NiRefObject_ms_uiObjects));
  return;
}
}   // namespace f4m_141d094f0

// @f4 0x141d095f0
// BSTableCurve::LoadBinary   bstablecurve.cpp:162
namespace f4m_141d09600 {
class StreamReader_141d09600
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141d09600
{
public:
    uint64_t unk000[115];
    StreamReader_141d09600* reader;   // 398
};

struct Table_141d09600
{
    uint8_t field00[0x10];
    uint32_t* values;   // 10
    uint32_t count;     // 18
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void*, int*);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem_141d09600
{
    uint32_t value;
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
};

static inline void ReadBytes_141d09600(Stream_141d09600* stream, void* buffer, uint64_t size)
{
    StreamReader_141d09600* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void BSTableCurve_LoadBinary(Table_141d09600* self, Stream_141d09600* stream)
{
    ReadBytes_141d09600(stream, &self->count, 4);
    self->values = (uint32_t*)new ArrayItem_141d09600[self->count];
    ReadBytes_141d09600(stream, self->values, (uint64_t)self->count * 4);
}
}   // namespace f4m_141d09600

// @f4 0x141d096c0
// BSTableCurve::SaveBinary   bstablecurve.cpp:173
namespace f4m_141d096d0 {
class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual unsigned __int64 Write(const void* pSrc, unsigned __int64 uiSize) = 0;

    unsigned __int64 m_pos;
};

class NiStream
{
public:
    char pad00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

template <typename T>
inline void NiStreamSaveBinary(NiStream& stream, const T* pData, unsigned int uiCount)
{
    NiBinaryStream* pWriter = stream.m_pkOstr;
    pWriter->m_pos += pWriter->Write(pData, static_cast<unsigned int>(uiCount * sizeof(T)));
}

class BSTableCurve : public NiRefObject
{
public:
    float* pfTableA;
    unsigned int uiTableSize;

    void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 0x141d096d0
void BSTableCurve::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary<unsigned int>(stream, &uiTableSize, 1);
    NiStreamSaveBinary<float>(stream, pfTableA, uiTableSize);
}
}   // namespace f4m_141d096d0

// @f4 0x141d09740
// BSTableCurve::`scalar deleting destructor'
namespace f4m_141d09750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTableCurve_dtor(void*, int);

void* BSTableCurve_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTableCurve_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d09750
