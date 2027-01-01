#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>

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
