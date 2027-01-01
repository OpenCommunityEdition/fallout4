#include "f4_common.h"
#include <intrin.h>

// @f4 0x14123d330
// CombatAIFormulas::CalcOrbitTime   combataiformulas_flight.cpp:40
namespace f4m_14123d340 {
// Returns the current time factor.  src: traced callee
extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult();

// Blends the two factors.  src: symbol (?LerpByFactor@@YAMMMM@Z)
float LerpByFactor(float fFrom, float fTo, float fFactor);

// Applies the blended factor.  src: traced callee
extern "C" float BSRandom_Float(float fTarget, float fValue);

// The end factor.  src: data in the executable (3.0f)
extern "C" const float DAT_1437219e0;
// The start factor.  src: data in the executable (12.0f)
extern "C" const float DAT_1437219f8;

// Blends the time factor and applies it.  src: reasoned name
float CombatAIFormulas_CalcOrbitTime()
{
    float fTime = CombatAIFormulas_CalcModifiedOffensiveMult();
    float fBlended = LerpByFactor(fTime, DAT_1437219f8, DAT_1437219e0);

    return BSRandom_Float(DAT_1437219e0, fBlended);
}
}   // namespace f4m_14123d340

// @f4 0x14123d370
// CombatAIFormulas::CalcDiveBombChance   combataiformulas_flight.cpp:51
namespace f4m_14123d380 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721a10;
extern float DAT_143721a28;

// src: reasoned name (passes the float at offset 0xC4 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721a10 and DAT_143721a28, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcDiveBombChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC4), DAT_143721a10, DAT_143721a28);
}
}   // namespace f4m_14123d380

// @f4 0x14123d3a0
// CombatAIFormulas::CalcHoverChance   combataiformulas_flight.cpp:62
namespace f4m_14123d3b0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721a70;
extern float DAT_143721a88;

// src: reasoned name (passes the float at offset 0xC0 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721a70 and DAT_143721a88, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcHoverChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC0), DAT_143721a70, DAT_143721a88);
}
}   // namespace f4m_14123d3b0

// @f4 0x14123d3d0
// CombatAIFormulas::CalcHoverTime   combataiformulas_flight.cpp:73
namespace f4m_14123d3e0 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721a58;
extern "C" float DAT_143721a40;

extern "C" float CombatAIFormulas_CalcHoverTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, DAT_143721a40, DAT_143721a58);
    return BSRandom_Float(DAT_143721a40, v);
}
}   // namespace f4m_14123d3e0

// @f4 0x14123d410
// CombatAIFormulas::CalcHoverStrafeTime   combataiformulas_flight.cpp:85
namespace f4m_14123d420 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721b30;
extern "C" float DAT_143721b18;

extern "C" float CombatAIFormulas_CalcHoverStrafeTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, DAT_143721b18, DAT_143721b30);
    return BSRandom_Float(DAT_143721b18, v);
}
}   // namespace f4m_14123d420

// @f4 0x14123d450
// CombatAIFormulas::CalcGroundAttackChance   combataiformulas_flight.cpp:97
namespace f4m_14123d460 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721b78;
extern float DAT_143721b90;

// src: reasoned name (passes the float at offset 0xC8 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721b78 and DAT_143721b90, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcGroundAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC8), DAT_143721b78, DAT_143721b90);
}
}   // namespace f4m_14123d460

// @f4 0x14123d480
// CombatAIFormulas::CalcGroundAttackTime   combataiformulas_flight.cpp:108
namespace f4m_14123d490 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721bc0;
extern "C" float DAT_143721ba8;

extern "C" float CombatAIFormulas_CalcGroundAttackTime()
{
    void* obj = Actor_GetCombatStyle();
    float xmm0 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    float result = CombatAIFormulas_Interpolate(xmm0, DAT_143721ba8, DAT_143721bc0);
    return BSRandom_Float(DAT_143721ba8, result);
}
}   // namespace f4m_14123d490

// @f4 0x14123d4c0
// CombatAIFormulas::CalcPerchAttackChance   combataiformulas_flight.cpp:120
namespace f4m_14123d4d0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721bd8;
extern float DAT_143721bf0;

// src: reasoned name (passes the float at offset 0xD4 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721bd8 and DAT_143721bf0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcPerchAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xD4), DAT_143721bd8, DAT_143721bf0);
}
}   // namespace f4m_14123d4d0

// @f4 0x14123d4f0
// CombatAIFormulas::CalcPerchAttackTime   combataiformulas_flight.cpp:131
namespace f4m_14123d500 {
float LerpByFactor(float value, float from, float factor);

extern const float DAT_143721c08;
extern const float DAT_143721c20;

struct Settings_14123d500
{
    uint8_t unk00[0xd8];
    float   unkD8; // 0xd8
};

Settings_14123d500* Actor_GetCombatStyle();
float BSRandom_Float(float a, float b);

float CombatAIFormulas_CalcPerchAttackTime()
{
    Settings_14123d500* settings = Actor_GetCombatStyle();
    return BSRandom_Float(DAT_143721c08, LerpByFactor(settings->unkD8, DAT_143721c08, DAT_143721c20));
}
}   // namespace f4m_14123d500

// @f4 0x14123d530
// CombatAIFormulas::CalcFlyingAttackChance   combataiformulas_flight.cpp:143
namespace f4m_14123d540 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721c98;
extern float DAT_143721cb0;

// src: reasoned name (passes the float at offset 0xDC of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721c98 and DAT_143721cb0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcFlyingAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xDC), DAT_143721c98, DAT_143721cb0);
}
}   // namespace f4m_14123d540

// @f4 0x142ac1c30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1c40 {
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
}   // namespace f4m_142ac1c40

// @f4 0x142ac1c60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1c70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1c70

// @f4 0x142bee0d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee0e0 {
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
void DestroyNiPtrArray_142bee0e0() {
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
}   // namespace f4m_142bee0e0
