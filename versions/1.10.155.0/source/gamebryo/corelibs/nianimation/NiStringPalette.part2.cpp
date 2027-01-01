#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c463e0
// NiStringPalette::LoadBinary   nistringpalette.cpp:51
namespace f4m_141c463f0 {
struct NiStream;
struct Entry;
struct NiStringPalette;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiStringPalette
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x10];
    void* unknown010;
    uint32_t m_uiAllocatedSize;
    uint8_t unknown01c[0x8];
};

void* NiMalloc(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiObject_LoadBinary(NiStringPalette*, NiStream*);  // NiObject::LoadBinary (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiStringPalette::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    NiObject_LoadBinary(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiAllocatedSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiAllocatedSize != 0)
    {
        object = NiMalloc((uint64_t)this->m_uiAllocatedSize);
        this->unknown010 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiAllocatedSize);
        entry->unknown008 = entry->unknown008 + value;
    }
    entry = stream->unknown398;
    value = entry->unknown028(this->unknown01c, 4);
    entry->unknown008 = entry->unknown008 + value;
}
}   // namespace f4m_141c463f0

// @f4 0x141c464b0
// NiStringPalette::SaveBinary   nistringpalette.cpp:35
namespace f4m_141c464c0 {
// src: PC_PDB_2019 0x141c464c0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiStringPalette : public NiObject
{
public:
    virtual void SaveBinary(NiStream& kStream);
    char* m_pcBuffer;
    unsigned int m_uiAllocatedSize, m_uiEndOfBuffer;
};
static_assert(sizeof(NiStringPalette) == 32, "packet layout");

void NiStringPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    unsigned int uiStreamedSize = m_uiEndOfBuffer;
    kStream.m_pkOstr->Write(uiStreamedSize);
    if (uiStreamedSize)
        kStream.m_pkOstr->WriteArray(m_pcBuffer, uiStreamedSize);
    kStream.m_pkOstr->Write(m_uiEndOfBuffer);
}
}   // namespace f4m_141c464c0

// @f4 0x141c465d0
// NiStringPalette::CreateObject   nistringpalette.cpp:27
namespace f4m_141c465e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct PalettePair {
    void* a;
    void* b;
    PalettePair() { memset(this, 0, sizeof(*this)); }
};

class NiObject_FUN_141b94ee0 {
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Unk00();
    void* unk08;
};

class NiStringPalette : public NiObject_FUN_141b94ee0 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiStringPalette() {}
    virtual ~NiStringPalette() {}
    PalettePair pair;
};

NiStringPalette* NiStringPalette_CreateObject()
{
    ContextSave context(0x74);
    NiStringPalette* result = new NiStringPalette();
    context.Restore();
    return result;
}
}   // namespace f4m_141c465e0

// @f4 0x141c466a0
// NiStringPalette::NiStringPalette   nistringpalette.inl:18
namespace f4m_141c466b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
extern void* DAT_142e23ec8[];
void NiObject_ctor(Object* apThis);

Object* NiStringPalette_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e23ec8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141c466b0

// @f4 0x142af1ce0
// `dynamic initializer for 'NiStringPalette::ms_RTTI''   nistringpalette.cpp:22
namespace f4m_142af1cf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringPalette type by name.  src: STRING "NiStringPalette"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiStringPalette_ms_RTTI, "NiStringPalette", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1cf0
