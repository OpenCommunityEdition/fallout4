#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>

// @f4 0x14072e400
// ITempEffectFactory::GetFactory   bstempeffect.cpp:55
namespace f4m_14072e410 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" uint64_t pTempEffectFactoriesA_f[12];

extern "C" void* ITempEffectFactory_GetFactory(uint8_t index)
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    if (index < 0xC) {
        return reinterpret_cast<void*>(pTempEffectFactoriesA_f[index]);
    }
    return nullptr;
}
}   // namespace f4m_14072e410

// @f4 0x14072e460
// ITempEffectFactory::RegisterFactory   bstempeffect.cpp:70
namespace f4m_14072e470 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" void* pTempEffectFactoriesA_f;

extern "C" void ITempEffectFactory_RegisterFactory(uint8_t index, void* value)
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(&pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    if (index < 0xC) {
        reinterpret_cast<void**>(&pTempEffectFactoriesA_f)[index] = value;
    }
}
}   // namespace f4m_14072e470

// @f4 0x14072e4c0
// ITempEffectFactory::UnregisterFactory   bstempeffect.cpp:80
namespace f4m_14072e4d0 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" uint8_t pTempEffectFactoriesA_f;

extern "C" void ITempEffectFactory_UnregisterFactory(uint8_t index)
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(&pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    if (index < 0xC) {
        *reinterpret_cast<uint64_t*>(&pTempEffectFactoriesA_f + index * 8) = 0;
    }
}
}   // namespace f4m_14072e4d0

// @f4 0x14072e520
// BSTempEffect::BSTempEffect   bstempeffect.cpp:105
namespace f4m_14072e530 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};
extern void* DAT_142cfcf68[];
void NiObject_ctor(Object* apThis);

Object* BSTempEffect_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142cfcf68;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_14072e530

// @f4 0x14072e560
// BSTempEffect::BSTempEffect   bstempeffect.cpp:115
namespace f4m_14072e570 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	float f10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int BSTempEffect_uiNextID;
extern void* DAT_142cfcf68[];
void NiObject_ctor();

Object* BSTempEffect_ctor_2(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	NiObject_ctor();
	apThis->u18 = auiArg1;
	apThis->f10 = afArg2;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->pVtable = DAT_142cfcf68;
	apThis->u28 = BSTempEffect_uiNextID;
	BSTempEffect_uiNextID = (BSTempEffect_uiNextID + 1) == 0xffffffff ? 1 : (BSTempEffect_uiNextID + 1);
	return apThis;
}
}   // namespace f4m_14072e570

// @f4 0x14072e5e0
// BSTempEffect::~BSTempEffect   bstempeffect.cpp:125
namespace f4m_14072e5f0 {
// src: RTTI
struct NiRefObject {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern uint32_t NiRefObject_ms_uiObjects;
extern void* DAT_142c4cc38;

void BSTempEffect_dtor(NiRefObject* object)
{
    object->unk18 = 0;
    object->unk10 = 0;
    object->unk20 = 0;
    object->unk24 = 0;
    object->vtable = &DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_14072e5f0

// @f4 0x14072e610
// BSTempEffect::Update   bstempeffect.cpp:136
namespace f4m_14072e620 {
// Ages the effect by the elapsed time; whether it is still within its lifetime.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiObject)
// src: RTTI (BSTempEffect); the fields are named in our own words
class BSTempEffect : public NiObject
{
public:
    bool BSTempEffect_Update(float elapsed);

    float lifetime;   // 010
    unsigned char unknown014[0xC];
    float age;        // 020
};

bool BSTempEffect::BSTempEffect_Update(float elapsed)
{
    age += elapsed;
    return !(age > lifetime);
}
}   // namespace f4m_14072e620

// @f4 0x14072e630
// BSTempEffect::Get3D   bstempeffect.cpp:210
namespace f4m_14072e640 {
class BSTempEffect;

int BSTempEffect_Get3D(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_14072e640

// @f4 0x14072e640
// BSTempEffect::SaveGame   bstempeffect.cpp:161
namespace f4m_14072e650 {
struct Object_14072e650
{
    uint64_t unk00;
    uint64_t unk08;
    float    unk10;
    uint64_t unk14;
    float    unk20;
    uint8_t  unk24;
    uint32_t unk28;
};

struct Writer_14072e650
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

static inline void WriterFloat_14072e650(Writer_14072e650* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterByte_14072e650(Writer_14072e650* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterUInt32_14072e650(Writer_14072e650* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

void BSTempEffect_SaveGame(Object_14072e650* location, Writer_14072e650* writer)
{
    WriterFloat_14072e650(writer, location->unk10);
    WriterFloat_14072e650(writer, location->unk20);
    WriterByte_14072e650(writer, location->unk24);
    WriterUInt32_14072e650(writer, location->unk28);
}
}   // namespace f4m_14072e650

// @f4 0x14072e720
// BSTempEffect::LoadGame   bstempeffect.cpp:173
namespace f4m_14072e730 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BSTempEffect_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k24, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k28, 4, 4);
}
}   // namespace f4m_14072e730

// @f4 0x14072e7a0
// BSTempEffect::FinishLoadGame   bstempeffect.cpp:183
namespace f4m_14072e7b0 {
// Does nothing (an empty override or callback).
void BSTempEffect_FinishLoadGame()
{
}
}   // namespace f4m_14072e7b0

// @f4 0x14072e7b0
// BSTempEffect::CreateEffectForLoadGame   bstempeffect.cpp:146
namespace f4m_14072e7c0 {
class DispatchInterface14072e7c0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];

uint64_t BSTempEffect_CreateEffectForLoadGame(uint32_t arg1)
{
    const uint8_t value101 = bTempEffectFactoriesInitialized_f;
    if (!(value101 != 0)) {
        memset_f(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_f), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
        bTempEffectFactoriesInitialized_f = 1;
    }
    if (!(static_cast<uint8_t>(arg1) >= 12)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_f) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))) * 8));
        if (!(value571 == 0)) {
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value571);
            return reinterpret_cast<DispatchInterface14072e7c0_4f*>(value571)->Invoke();
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14072e7c0

// @f4 0x14072e820
// BSTempEffect::IsInterfaceEffect   bstempeffect.cpp:189
namespace f4m_14072e830 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_IsInterfaceEffect(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e830

// @f4 0x14072e830
// BSTempEffect::GetStackable   bstempeffect.cpp:201
namespace f4m_14072e840 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackable(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e840

// @f4 0x14072e840
// BSTempEffect::GetStackableMatch   bstempeffect.cpp:206
namespace f4m_14072e850 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackableMatch(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e850

// @f4 0x14072e850
// BSTempEffect::Push   bstempeffect.cpp:196
namespace f4m_14072e860 {
// Does nothing (an empty override or callback).
void BSTempEffect_Push()
{
}
}   // namespace f4m_14072e860

// @f4 0x14072e860
// BSTempEffect::Pop   bstempeffect.cpp:197
namespace f4m_14072e870 {
// Does nothing (an empty override or callback).
void BSTempEffect_Pop()
{
}
}   // namespace f4m_14072e870

// @f4 0x14072e870
// BSTempEffect::HandleDeferredDelete   bstempeffect.cpp:217
namespace f4m_14072e880 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	char pad08[0x10];
	unsigned __int64 u18;
};



void BSTempEffect_HandleDeferredDelete(Object* apThis)
{
	apThis->u18 = 0;
	apThis->V57();
}
}   // namespace f4m_14072e880

// @f4 0x14072e890
// <lambda_36026d7164556e375314bcd8b4818124>::<lambda_36026d7164556e375314bcd8b4818124>   bsresourceentrydb.h:971
namespace f4m_14072e8a0 {
void* lambda_36026d71_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072e8a0

// @f4 0x14072e8a0
// <lambda_36026d7164556e375314bcd8b4818124>::operator()   bsresourceentrydb.h:971
namespace f4m_14072e8b0 {
void BSResource_EntryDBBase_ReleaseEntry(void*);

void lambda_36026d71_op_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry(*(void**)apArg1);
}
}   // namespace f4m_14072e8b0

// @f4 0x14072e8b0
// <lambda_d22cca8fd14d70a3db043ac86b38c147>::<lambda_d22cca8fd14d70a3db043ac86b38c147>   bsresourceentrydb.h:971
namespace f4m_14072e8c0 {
void* lambda_d22cca8f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072e8c0

// @f4 0x14072e8c0
// <lambda_d22cca8fd14d70a3db043ac86b38c147>::operator()   bsresourceentrydb.h:971
namespace f4m_14072e8d0 {
void BSResource_EntryDBBase_ReleaseEntry_2(void*);

void lambda_d22cca8f_op_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry_2(*(void**)apArg1);
}
}   // namespace f4m_14072e8d0

// @f4 0x14072e8d0
// ConcreteTempEffectFactory<BSTempEffect,1>::ConcreteTempEffectFactory<BSTempEffect,1>   bstempeffect.h:89
namespace f4m_14072e8e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd168[];
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern void* DAT_145a05df8;
void memset_f(void*, int, int);

void* ConcreteTempEffectFactory_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd168;
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_f = 1;
        DAT_145a05df8 = apArg1;
        return apArg1;
    }
    DAT_145a05df8 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072e8e0

// @f4 0x14072e930
// ConcreteTempEffectFactory<BSTempEffect,4>::ConcreteTempEffectFactory<BSTempEffect,4>   bstempeffect.h:89
namespace f4m_14072e940 {
extern "C" void* DAT_142cfd180;
extern "C" void memset_f(void* dst, int value, size_t size);
extern "C" char bTempEffectFactoriesInitialized_f;
extern "C" char pTempEffectFactoriesA_f;
extern "C" void* DAT_145a05e10;

struct ConcreteTempEffectFactory_14072e940 {
    void* vtable;
};

extern "C" ConcreteTempEffectFactory_14072e940* ConcreteTempEffectFactory_ctor_2(ConcreteTempEffectFactory_14072e940* self)
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        self->vtable = &DAT_142cfd180;
        memset_f(&pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
        DAT_145a05e10 = self;
    } else {
        self->vtable = &DAT_142cfd180;
        DAT_145a05e10 = self;
    }
    return self;
}
}   // namespace f4m_14072e940

// @f4 0x14072e990
// ConcreteTempEffectFactory<BSTempEffect,5>::ConcreteTempEffectFactory<BSTempEffect,5>   bstempeffect.h:89
namespace f4m_14072e9a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd198[];
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern void* DAT_145a05e18;
void memset_f(void*, int, int);

void* ConcreteTempEffectFactory_ctor_3(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd198;
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_f = 1;
        DAT_145a05e18 = apArg1;
        return apArg1;
    }
    DAT_145a05e18 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072e9a0

// @f4 0x14072e9f0
// ConcreteTempEffectFactory<BSTempEffect,7>::ConcreteTempEffectFactory<BSTempEffect,7>   bstempeffect.h:89
namespace f4m_14072ea00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd150[];
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern void* DAT_145a05e28;
void memset_f(void*, int, int);

void* ConcreteTempEffectFactory_ctor_4(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd150;
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized_f = 1;
        DAT_145a05e28 = apArg1;
        return apArg1;
    }
    DAT_145a05e28 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072ea00

// @f4 0x14072ea50
// ConcreteTempEffectFactory<BSTempEffect,1>::~ConcreteTempEffectFactory<BSTempEffect,1>   bstempeffect.h:96
namespace f4m_14072ea60 {
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned char DAT_145a05df8[];
extern unsigned char DAT_142cfd168[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd168;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_f == 0)
    {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05df8 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072ea60

// @f4 0x14072eaa0
// ConcreteTempEffectFactory<BSTempEffect,4>::~ConcreteTempEffectFactory<BSTempEffect,4>   bstempeffect.h:96
namespace f4m_14072eab0 {
// The vtable installed first, from the inlined construction of the concrete
// factory.  src: RTTI (??_7?$ConcreteTempEffectFactory@VBSTempEffect@@$03@@6B@)
extern char DAT_142cfd180[];
// The interface vtable installed last.  src: RTTI (??_7ITempEffectFactory@@6B@)
extern char DAT_142c5afb8[];

// The one-time initialisation guard, the zeroed static block it protects and
// the singleton slot cleared on every construction.  src: data references
extern char bTempEffectFactoriesInitialized_f;
extern char pTempEffectFactoriesA_f[0x60];
extern void* DAT_145a05e10;

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void ConcreteTempEffectFactory_dtor_2(void** self)
{
    if (bTempEffectFactoriesInitialized_f == 0 ? (*self = DAT_142cfd180, true) : (*self = DAT_142cfd180, false)) {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e10 = 0;
    *self = DAT_142c5afb8;
}
}   // namespace f4m_14072eab0

// @f4 0x14072eaf0
// ConcreteTempEffectFactory<BSTempEffect,5>::~ConcreteTempEffectFactory<BSTempEffect,5>   bstempeffect.h:96
namespace f4m_14072eb00 {
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned char DAT_145a05e18[];
extern unsigned char DAT_142cfd198[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_dtor_3(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd198;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_f == 0)
    {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05e18 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072eb00

// @f4 0x14072eb40
// ConcreteTempEffectFactory<BSTempEffect,7>::~ConcreteTempEffectFactory<BSTempEffect,7>   bstempeffect.h:96
namespace f4m_14072eb50 {
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned char DAT_145a05e28[];
extern unsigned char DAT_142cfd150[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_dtor_4(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd150;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized_f == 0)
    {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05e28 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072eb50

// @f4 0x14072eb90
// ConcreteTempEffectFactory<BSTempEffect,1>::`scalar deleting destructor'
namespace f4m_14072eba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern uint8_t DAT_142cfd168[];
extern unsigned char DAT_1438cc980[];
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern void* DAT_145a05df8;
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* memset_f(void*, int, int);

Object* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* __restrict apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfd168;
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f(pTempEffectFactoriesA_f, 0, 0 + 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05df8 = 0;
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 0x1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14072eba0

// @f4 0x14072ec30
// ConcreteTempEffectFactory<BSTempEffect,4>::`scalar deleting destructor'
namespace f4m_14072ec40 {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char DAT_142cfd180[];
// The interface vtable installed last.  src: RTTI
extern char DAT_142c5afb8[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized_f;
extern char pTempEffectFactoriesA_f[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* DAT_145a05e10;

// Registration state and the manager it registers with.  src: data references
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_scalar_deleting_destructor_2(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized_f == 0 ? (*self = DAT_142cfd180, true) : (*self = DAT_142cfd180, false)) {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e10 = 0;
    *self = DAT_142c5afb8;
    if (registerFactory & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14072ec40

// @f4 0x14072ecd0
// ConcreteTempEffectFactory<BSTempEffect,5>::`scalar deleting destructor'
namespace f4m_14072ece0 {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char DAT_142cfd198[];
// The interface vtable installed last.  src: RTTI
extern char DAT_142c5afb8[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized_f;
extern char pTempEffectFactoriesA_f[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* DAT_145a05e18;

// Registration state and the manager it registers with.  src: data references
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_scalar_deleting_destructor_2(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized_f == 0 ? (*self = DAT_142cfd198, true) : (*self = DAT_142cfd198, false)) {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e18 = 0;
    *self = DAT_142c5afb8;
    if (registerFactory & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14072ece0

// @f4 0x14072ed70
// ConcreteTempEffectFactory<BSTempEffect,7>::`scalar deleting destructor'
namespace f4m_14072ed80 {
extern uint8_t bTempEffectFactoriesInitialized_f;
extern uint8_t pTempEffectFactoriesA_f[0x60];
extern void* DAT_145a05e28;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const void* const DAT_142cfd150[];
extern const void* const DAT_142c5afb8[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void memset_f(void* dest, uint32_t value, size_t count);

struct EffectFactory_14072ed80 {
    const void* const* vtable;   
};

EffectFactory_14072ed80* ConcreteTempEffectFactory_scalar_deleting_destructor_3(EffectFactory_14072ed80* __restrict object, uint32_t flags)
{
    object->vtable = DAT_142cfd150;

    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }

    DAT_145a05e28 = 0;
    object->vtable = DAT_142c5afb8;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_14072ed80

// @f4 0x14072ee10
// BSTempEffect::`scalar deleting destructor'
namespace f4m_14072ee20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffect_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m24 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace f4m_14072ee20

// @f4 0x14072ee80
// ConcreteTempEffectFactory<BSTempEffect,1>::Create   bstempeffect.h:104
namespace f4m_14072ee90 {
// The temporary effect's virtual table.
extern const void* const DAT_142cfcf68[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct BSTempEffect
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    int unk10;                 // 0x10
    uint32_t unk14;
    void* unk18;               // 0x18
    int unk20;                 // 0x20
    bool unk24;                // 0x24
    uint8_t unk25;             // 0x25
    uint16_t unk26;            // 0x26
    int unk28;                 // 0x28
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void NiObject_ctor(BSTempEffect* effect);

BSTempEffect* ConcreteTempEffectFactory_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BSTempEffect* effect = (BSTempEffect*)MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, 0);
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = DAT_142cfcf68;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;

        return effect;
    }

    return 0;
}
}   // namespace f4m_14072ee90

// @f4 0x14072ef00
// ConcreteTempEffectFactory<BSTempEffect,4>::Create   bstempeffect.h:104
namespace f4m_14072ef10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfcf68[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(Result1*);

Result1* ConcreteTempEffectFactory_Create_2()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = DAT_142cfcf68;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14072ef10

// @f4 0x14072ef80
// ConcreteTempEffectFactory<BSTempEffect,5>::Create   bstempeffect.h:104
namespace f4m_14072ef90 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfcf68[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(Result1*);

Result1* ConcreteTempEffectFactory_Create_3()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = DAT_142cfcf68;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14072ef90

// @f4 0x14072f000
// ConcreteTempEffectFactory<BSTempEffect,7>::Create   bstempeffect.h:104
namespace f4m_14072f010 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142cfcf68[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void NiObject_ctor(void* object);

// A temporary effect: an NiObject followed by its own state.
struct BSTempEffect
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    uint32_t unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
    uint32_t unk28;
};

BSTempEffect* ConcreteTempEffectFactory_Create_4()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BSTempEffect* effect = static_cast<BSTempEffect*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSTempEffect), 0, false));
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = DAT_142cfcf68;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;
        return effect;
    }
    return 0;
}
}   // namespace f4m_14072f010

// @f4 0x14072f080
// BSTempEffect::GetRTTI   bstempeffect.h:121
namespace f4m_14072f090 {
struct NiRTTI;
extern const NiRTTI BSTempEffect_ms_RTTI;

class BSTempEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffect::GetRTTI() const
{
    return &BSTempEffect_ms_RTTI;
}
}   // namespace f4m_14072f090

// @f4 0x14072f090
// BSTempEffect::GetType   bstempeffect.h:167
namespace f4m_14072f0a0 {
// src: RTTI .?AVBSTempEffect@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffect {
public:
    virtual uint32_t BSTempEffect_GetType();  // vtable slot 47
};

// Returns the constant 7 for this class.
uint32_t BSTempEffect::BSTempEffect_GetType()
{
    return 7;
}
}   // namespace f4m_14072f0a0

// @f4 0x14072f0a0
// `anonymous namespace'::InitializeFactories   bstempeffect.cpp:41
namespace f4m_14072f0b0 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];

void InitializeFactories_f()
{
    const uint8_t value1 = bTempEffectFactoriesInitialized_f;
    if (value1 != 0) {
        return;
    }
    memset_f(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA_f), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
    bTempEffectFactoriesInitialized_f = 1;
    return;
}
}   // namespace f4m_14072f0b0

// @f4 0x142a63bb0
// `dynamic initializer for 'BSTempEffect::ms_RTTI''   bstempeffect.cpp:30
namespace f4m_142a63bc0 {
extern unsigned char BSTempEffect_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_ms_RTTI()
{
    NiRTTI_ctor(BSTempEffect_ms_RTTI, "BSTempEffect", 0);
}
}   // namespace f4m_142a63bc0

// @f4 0x142a63bd0
// `anonymous namespace'::`dynamic initializer for 'sDebrisTempEffectFactory''   bstempeffect.cpp:90
namespace f4m_142a63be0 {
struct TempEffectRegistry
{
    char state[96];
};
struct TempEffectFactory;

extern bool bTempEffectFactoriesInitialized_f;
extern TempEffectRegistry pTempEffectFactoriesA_f;
extern TempEffectFactory* DAT_145a05e18;
extern TempEffectFactory sDebrisTempEffectFactory_f;

void* memset_f(void* destination, int value, size_t size);
void destroy_sDebrisTempEffectFactory();
int atexit_f(void (*cleanup)());

void init_sDebrisTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f(&pTempEffectFactoriesA_f, 0, sizeof(pTempEffectFactoriesA_f));
        bTempEffectFactoriesInitialized_f = true;
    }
    DAT_145a05e18 = &sDebrisTempEffectFactory_f;
    atexit_f(destroy_sDebrisTempEffectFactory);
}
}   // namespace f4m_142a63be0

// @f4 0x142a63c20
// `anonymous namespace'::`dynamic initializer for 'sDefaultTempEffectFactory''   bstempeffect.cpp:87
namespace f4m_142a63c30 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned char sDefaultTempEffectFactory_f[];
extern unsigned char* DAT_145a05e28;

void destroy_sDefaultTempEffectFactory();
void atexit_f(void (*destructor)());

void init_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_f == 0)
    {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e28 = sDefaultTempEffectFactory_f;
    atexit_f(destroy_sDefaultTempEffectFactory);
}
}   // namespace f4m_142a63c30

// @f4 0x142a63c70
// `anonymous namespace'::`dynamic initializer for 'sParticleTempEffectFactory''   bstempeffect.cpp:89
namespace f4m_142a63c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned char sParticleTempEffectFactory_f[];
extern unsigned char* DAT_145a05e10;

void destroy_sParticleTempEffectFactory();
void atexit_f(void (*destructor)());

void init_sParticleTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_f == 0)
    {
        memset(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e10 = sParticleTempEffectFactory_f;
    atexit_f(destroy_sParticleTempEffectFactory);
}
}   // namespace f4m_142a63c80

// @f4 0x142a63cc0
// `anonymous namespace'::`dynamic initializer for 'sWeaponBloodTempEffectFactory''   bstempeffect.cpp:88
namespace f4m_142a63cd0 {
// Dynamic initializer for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

extern unsigned char bTempEffectFactoriesInitialized_f;  // bTempEffectFactoriesInitialized
extern unsigned char pTempEffectFactoriesA_f[];  // pTempEffectFactoriesA
extern __int64 sWeaponBloodTempEffectFactory_f[];  // factory pointer array
extern __int64 DAT_145a05df8;  // sWeaponBloodTempEffectFactory

void memset_f(__int64 dst, int src, int len);  // memset_0
__int64 atexit_f(__int64 func);  // atexit
void destroy_sWeaponBloodTempEffectFactory(void);  // dynamic atexit destructor for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

__int64 init_sWeaponBloodTempEffectFactory(void)
{
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f((__int64)pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05df8 = (__int64)sWeaponBloodTempEffectFactory_f;
    return atexit_f((__int64)destroy_sWeaponBloodTempEffectFactory);
}
}   // namespace f4m_142a63cd0

// @f4 0x142bbd170
// `anonymous namespace'::`dynamic atexit destructor for 'sDebrisTempEffectFactory''
namespace f4m_142bbd180 {
extern "C" void* memset_f(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" uint8_t pTempEffectFactoriesA_f[0x60];
extern "C" uint64_t DAT_145a05e18;
extern "C" uint64_t sDebrisTempEffectFactory_f;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void destroy_sDebrisTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e18 = 0;
    sDebrisTempEffectFactory_f = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd180

// @f4 0x142bbd1c0
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultTempEffectFactory''
namespace f4m_142bbd1d0 {
extern "C" void* memset_f(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" uint8_t pTempEffectFactoriesA_f[0x60];
extern "C" uint64_t DAT_145a05e28;
extern "C" uint64_t sDefaultTempEffectFactory_f;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void destroy_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e28 = 0;
    sDefaultTempEffectFactory_f = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd1d0

// @f4 0x142bbd210
// `anonymous namespace'::`dynamic atexit destructor for 'sParticleTempEffectFactory''
namespace f4m_142bbd220 {
extern const unsigned char DAT_142c5afb8[];
extern unsigned __int64 sParticleTempEffectFactory_f;
extern unsigned char bTempEffectFactoriesInitialized_f;
extern unsigned char pTempEffectFactoriesA_f[];
extern unsigned __int64 DAT_145a05e10;
void memset_f(__int64, int, int);

// dynamic atexit destructor for sParticleTempEffectFactory // src: PDB 1.10.155
const void* destroy_sParticleTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized_f)
    {
        memset_f((__int64)pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05e10 = 0;
    sParticleTempEffectFactory_f = (unsigned __int64)DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd220

// @f4 0x142bbd260
// `anonymous namespace'::`dynamic atexit destructor for 'sWeaponBloodTempEffectFactory''
namespace f4m_142bbd270 {
extern "C" void* memset_f(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized_f;
extern "C" uint8_t pTempEffectFactoriesA_f[0x60];
extern "C" uint64_t DAT_145a05df8;
extern "C" uint64_t sWeaponBloodTempEffectFactory_f;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void destroy_sWeaponBloodTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized_f == 0) {
        memset_f(pTempEffectFactoriesA_f, 0, 0x60);
        bTempEffectFactoriesInitialized_f = 1;
    }
    DAT_145a05df8 = 0;
    sWeaponBloodTempEffectFactory_f = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd270
