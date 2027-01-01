#include "f4_common.h"
#include <stdint.h>
#include <dxgiformat.h>
#include <DirectXMath.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <emmintrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x140733bf0
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>   bstempeffect.h:89
namespace f4m_140733c00 {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cfd788[];

uint64_t ConcreteTempEffectFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    ITempEffectFactory_RegisterFactory(3, arg1);
    return arg1;
}
}   // namespace f4m_140733c00

// @f4 0x140733d60
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::~ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>   bstempeffect.h:96
namespace f4m_140733d70 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    ITempEffectFactory_UnregisterFactory(3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140733d70

// @f4 0x140733e00
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::`scalar deleting destructor'
namespace f4m_140733e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfd788;
    ITempEffectFactory_UnregisterFactory(3, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_140733e10

// @f4 0x140733ed0
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::Create   bstempeffect.h:104
namespace f4m_140733ee0 {
class MemoryManager;
class BSTempEffectGeometryDecal;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTempEffectGeometryDecal* BSTempEffectGeometryDecal_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffectGeometryDecal* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTempEffectGeometryDecal* ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xd0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSTempEffectGeometryDecal_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140733ee0

// @f4 0x140733f30
// BSTempEffectGeometryDecal::GetRTTI   bstempeffectgeometrydecal.h:120
namespace f4m_140733f40 {
struct NiRTTI;
extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;

class BSTempEffectGeometryDecal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectGeometryDecal::GetRTTI() const
{
    return &BSTempEffectGeometryDecal_ms_RTTI;
}
}   // namespace f4m_140733f40

// @f4 0x140733f40
// BSTempEffectGeometryDecal::GetType   bstempeffectgeometrydecal.h:143
namespace f4m_140733f50 {
// src: RTTI .?AVBSTempEffectGeometryDecal@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectGeometryDecal {
public:
    virtual uint32_t BSTempEffectGeometryDecal_GetType();  // vtable slot 47
};

// Returns the constant 3 for this class.
uint32_t BSTempEffectGeometryDecal::BSTempEffectGeometryDecal_GetType()
{
    return 3;
}
}   // namespace f4m_140733f50

// @f4 0x142a63f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63f10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63f10

// @f4 0x142bbd3d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd3e0
