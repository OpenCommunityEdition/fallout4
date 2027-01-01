#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140665c80
// MagicFormulas::GetMagicEffectCost   magicformulas.cpp:270
namespace f4m_140665c90 {
extern "C" float powf_f(float base, float exponent);
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372d340;
extern "C" float DAT_14372d358;
extern "C" float DAT_14372de38;
extern "C" float DAT_14372d370;

extern "C" float MagicFormulas_GetMagicEffectCost(float a, int b, int c, float d, bool f, bool e)
{
    float one = DAT_142c48d60;
    float x7 = static_cast<float>(b);
    x7 = x7 * DAT_14372d340;
    if (!(x7 > one)) {
        x7 = one;
    }
    float x3 = d;
    if (!(x3 > one)) {
        x3 = one;
    }
    float x0;
    if (!e && c >= 1) {
        x0 = static_cast<float>(c) * DAT_14372d358;
    } else {
        x0 = one;
    }
    float x1 = DAT_14372de38;
    x0 = powf_f(x0 * x3, x1);
    x7 = x7 * a;
    x0 = x0 * x7;
    float x6 = one;
    if (f) {
        x6 = DAT_14372d370;
    }
    return x6 * x0;
}
}   // namespace f4m_140665c90

// @f4 0x140665d40
// MagicFormulas::AdjustMagicSpellCost   magicformulas.cpp:290
namespace f4m_140665d50 {
extern "C" float powf(float value, float exponent);

extern float DAT_142c48d60;
extern float DAT_14372d388;
extern float DAT_14372d3a0;
extern float DAT_14372d3b8;
extern float DAT_14372d3d0;
extern float DAT_14372de50;
extern float DAT_14372de68;

struct Node_140665d50
{
    virtual void unk00(); 
    virtual void unk08(); 
    virtual void unk10(); 
    virtual void unk18(); 
    virtual void unk20(); 
    virtual void unk28(); 
    virtual void unk30(); 
    virtual void unk38(); 
    virtual void unk40(); 
    virtual void unk48(); 
    virtual bool unk50(); 
};

float MagicFormulas_AdjustMagicSpellCost(Node_140665d50* node, float value, int count)
{
    int clamped = count > 0 ? count : 0;
    float scaledCount = (float)clamped;

    if (node != 0 && node->unk50())
    {
        float probability = powf(DAT_14372d3b8 * scaledCount, DAT_14372de68);
        float adjustedValue = DAT_14372d3d0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
    else
    {
        float probability = powf(DAT_14372d388 * scaledCount, DAT_14372de50);
        float adjustedValue = DAT_14372d3a0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
}
}   // namespace f4m_140665d50

// @f4 0x140665e00
// MagicFormulas::CheckExplosionStrength   magicformulas.cpp:326
namespace f4m_140665e10 {
extern float DAT_142c48d60;
extern float DAT_14372d568;
extern float DAT_14372d550;
extern float DAT_14372d580;

float MagicFormulas_CheckExplosionStrength(int a, int b, float c, int d)
{
    float factor = DAT_142c48d60;
    if (b > 0) {
        float fb = (float)b;
        float ratio = c / fb;
        factor -= ratio * ratio;
    }
    float result = DAT_14372d568 * factor * (float)a;
    result += DAT_14372d550;
    result -= (float)d * DAT_14372d580;
    return result;
}
}   // namespace f4m_140665e10

// @f4 0x140665fe0
// MagicFormulas::CalcAccumulatingModifierEffectRate   magicformulas.cpp:490
namespace f4m_140665ff0 {
uint64_t BSTSingletonImplicit_QInstance();

extern float DAT_14372e1b0;
extern float DAT_14372e1e0;
extern float DAT_14372e1c8;

float MagicFormulas_CalcAccumulatingModifierEffectRate(uint64_t arg1, float arg2, float arg3)
{
    const float value1 = DAT_14372e1b0;
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x270);
    if (!(arg1 != value3)) {
        const float value4 = DAT_14372e1e0;
        const float value5 = DAT_14372e1c8;
        return (((value4 * arg3) + value5) * arg2);
    }
    return value1;
}
}   // namespace f4m_140665ff0

// @f4 0x140666050
// MagicFormulas::CalcActiveEffectMagnitude   magicformulas.cpp:461
namespace f4m_140666060 {
// MagicFormulas_CalcActiveEffectMagnitude: power-curve falloff: scales a_value by a_scale * (distance / range)^exponent,
// with distance clamped at zero. At or beyond the range the value is returned unchanged; a
// negative exponent at a positive distance yields the largest float of the value's sign.

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;

float MagicFormulas_CalcActiveEffectMagnitude(float a_value, float a_distance, float a_range, float a_scale, float a_exponent)
{
    if (!(a_distance >= 0.0f)) {
        a_distance = 0.0f;
    }
    if (!(a_distance >= a_range)) {
        if (a_distance > 0.0f && !(a_exponent >= 0.0f)) {
            return a_value > 0.0f ? DAT_142c48d68 : DAT_142c4b1f4;
        }
        a_value *= powf(a_distance / a_range, a_exponent) * a_scale;
    }
    return a_value;
}
}   // namespace f4m_140666060

// @f4 0x140666190
// MagicFormulas::CalcMaxPlayerRunes   magicformulas.cpp:563
namespace f4m_1406661a0 {
uint64_t BGSEntryPoint_HandleEntryPoint(uint32_t, uint64_t, uint64_t);

extern uint32_t DAT_14372e288;
extern uint64_t pPlayer;

uint32_t MagicFormulas_CalcMaxPlayerRunes()
{
    uint32_t outputValue1;
    const uint32_t value1 = DAT_14372e288;
    const uint64_t value2 = pPlayer;
    outputValue1 = value1;
    BGSEntryPoint_HandleEntryPoint(0x13, value2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    return value5;
}
}   // namespace f4m_1406661a0

// @f4 0x142a37c10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a37c20 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a37c20

// @f4 0x142a37c40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a37c50 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a37c50

// @f4 0x142a37c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a37c90 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a37c90

// @f4 0x142a37ce0
// `dynamic initializer for 'VANSpellObject''   magicformulas.cpp:248
namespace f4m_142a37cf0 {
extern unsigned char VANSpellObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VANSpellObject();

void init_VANSpellObject()
{
    BGSDefaultObject_ctor(VANSpellObject_f, "VANSpellObject", 0x19, "Spell used for the VANS perk effect. Should be Concentration on Self.");
    atexit_f(destroy_VANSpellObject);
}
}   // namespace f4m_142a37cf0

// @f4 0x142ba66e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142ba66f0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142ba66f0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142ba66f0

// @f4 0x142ba6770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142ba6780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142ba6780

// @f4 0x142ba6780
// `dynamic atexit destructor for 'VANSpellObject''
namespace f4m_142ba6790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VANSpellObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VANSpellObject() { BGSDefaultObject_dtor(&VANSpellObject_f); }
}   // namespace f4m_142ba6790
