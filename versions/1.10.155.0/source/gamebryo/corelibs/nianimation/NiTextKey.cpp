#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56a90
// NiTextKey::NiTextKey   nitextkey.cpp:24
namespace f4m_141c56aa0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	float f0;
	char pad04[0x4];
	Member8_Object k8;
};

void BSFixedString_ctor(void*);
void BSFixedString_op_assign(void*, unsigned __int64);

Object* NiTextKey_ctor(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	BSFixedString_ctor(&apThis->k8);
	apThis->f0 = afArg1;
	BSFixedString_op_assign(&apThis->k8, auiArg2);
	return apThis;
}
}   // namespace f4m_141c56aa0

// @f4 0x141c56af0
// NiTextKey::~NiTextKey   nitextkey.cpp:30
namespace f4m_141c56b00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_dtor(void*);

void NiTextKey_dtor(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m8);
}
}   // namespace f4m_141c56b00

// @f4 0x141c56b00
// NiTextKey::SetText   nitextkey.cpp:34
namespace f4m_141c56b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_op_assign(void*);

void NiTextKey_SetText(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->m8);
}
}   // namespace f4m_141c56b10

// @f4 0x141c56b10
// NiTextKey::Copy   nitextkey.cpp:39
namespace f4m_141c56b20 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    void* pData;
};

class NiTextKey
{
public:
    NiTextKey* Copy();

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, aSize, 0, false);
    }

    float m_fTime;              // 0x00
    BSFixedString m_kText;      // 0x08
};

// src: PC_PDB_2019 0x141c56b20
NiTextKey* NiTextKey::Copy()
{
    NiTextKey* pCopy = new NiTextKey;
    pCopy->m_fTime = m_fTime;
    pCopy->m_kText = m_kText;
    return pCopy;
}
}   // namespace f4m_141c56b20

// @f4 0x141c56b90
// NiTextKey::LoadBinary   nitextkey.cpp:51
namespace f4m_141c56ba0 {
class Object;

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(Object* object, uint32_t count);

    uint64_t counter;
};

class NiStream
{
public:
    void NiStream_LoadFixedString(BSFixedString& string);

    uint8_t unknown000[0x398];
    Interface* interface398;
};

class Object
{
public:
    void NiTextKey_LoadBinary(NiStream* stream);

    uint8_t unknown000[0x8];
    BSFixedString string008;
    uint8_t unknown010[0x388];
    Interface* interface398;
};

void Object::NiTextKey_LoadBinary(NiStream* stream)
{
    Interface* reader = stream->interface398;
    uint64_t result = reader->unknown028(this, 4);
    reader->counter += result;
    stream->NiStream_LoadFixedString(string008);
}
}   // namespace f4m_141c56ba0

// @f4 0x141c56bf0
// NiTextKey::SaveBinary   nitextkey.cpp:57
namespace f4m_141c56c00 {
struct Result
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Accumulator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(Result* result, int count);

    uint64_t total;
};

struct Source
{
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void NiStream_SaveFixedString(Source* source, uint8_t* data);

void NiTextKey_SaveBinary(Result* result, Source* source)
{
    Accumulator* accumulator = source->unknown3a0;
    uint64_t added = accumulator->unknown030(result, 4);
    accumulator->total += added;
    NiStream_SaveFixedString(source, &result->unknown008);
}
}   // namespace f4m_141c56c00

// @f4 0x141c56c50
// NiTextKey::RegisterStreamables   nitextkey.cpp:63
namespace f4m_141c56c60 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(uint8_t* value);
};

struct Source
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void NiTextKey_RegisterStreamables(Source* source, Object* object)
{
    object->unknown038(&source->unknown008);
}
}   // namespace f4m_141c56c60
