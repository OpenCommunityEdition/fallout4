#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1428dad40
// BSShadowParabolicLight::~BSShadowParabolicLight   bsshadowparaboliclight.cpp:132
namespace f4m_1428dad50 {
uint64_t BSShadowLight_dtor(uint64_t);
class DispatchInterface1428dad50_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_14309e608[];

uint64_t BSShadowParabolicLight_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309e608);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value191 + 0xe0);
    if (!(value261 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value261);
        reinterpret_cast<DispatchInterface1428dad50_2e*>(value261)->Invoke(1);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    *reinterpret_cast<uint64_t*>(value521 + 0xe0) = static_cast<uint64_t>(0);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg1 + 0x190);
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = static_cast<uint64_t>(0);
    if (!(value681 != 2)) {
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
        *reinterpret_cast<uint64_t*>(value841 + 0x1d0) = static_cast<uint64_t>(0);
    }
    return BSShadowLight_dtor(arg1);
}
}   // namespace f4m_1428dad50

// @f4 0x1428db710
// BSShadowParabolicLight::Render   bsshadowparaboliclight.cpp:365
namespace f4m_1428db720 {
extern float BSShadowParabolicLight_fCurrentRenderRadius;  // the parabolic shadow range shared with the shaders (-1 when none)
extern float BSShadowParabolicLight_fCurrentDir;  // the facing of the parabolic map being drawn (+1 front, -1 back)

// src: reasoned layout. One shadow map of the light (0xF0 bytes).
struct ParabolicShadowMap {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
};

// src: reasoned layout. The light's shadow parameters (the range at +0x138).
struct ParabolicShadowParams {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    float range;  // 138
};

// src: RTTI (.?AVBSShadowParabolicLight@@); fields from this function
class BSShadowParabolicLight {
public:
    virtual ~BSShadowParabolicLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    ParabolicShadowParams* params;   // B8
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    uint32_t mapCount;               // 190
    uint32_t unk194;
    ParabolicShadowMap* maps;        // 198
};

void BSShadowLight_RenderShadowMap(BSShadowParabolicLight* light, ParabolicShadowMap* map);  // renders one shadow map

// src: RTTI (slot 10 of BSShadowParabolicLight's vtable) and a reasoned name. Renders the shadow maps selected in mask,
// the second facing backwards, with the light's range published for the shaders while each is drawn.
void RenderShadowMaps(BSShadowParabolicLight* light, uint32_t mask)
{
    for (uint32_t i = 0; i < light->mapCount; ++i) {
        if (mask & (1 << i)) {
            BSShadowParabolicLight_fCurrentDir = -1.0f;
            if (i != 1) {
                BSShadowParabolicLight_fCurrentDir = 1.0f;
            }
            BSShadowParabolicLight_fCurrentRenderRadius = light->params->range;
            BSShadowLight_RenderShadowMap(light, &light->maps[i]);
            BSShadowParabolicLight_fCurrentRenderRadius = -1.0f;
        }
    }
}
}   // namespace f4m_1428db720

// @f4 0x1428db7c0
// <lambda_0bcdae9107366f08cd3017310fea0edd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428db7d0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0bcdae91_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428db7d0

// @f4 0x1428db850
// <lambda_5837d9fb82e1c4e8b7a4713b611f4a4e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428db860 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5837d9fb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428db860

// @f4 0x1428db870
// <lambda_5837d9fb82e1c4e8b7a4713b611f4a4e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428db880 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5837d9fb(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428db880

// @f4 0x1428db8c0
// BSShadowParabolicLight::`scalar deleting destructor'
namespace f4m_1428db8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowParabolicLight_dtor(void*, int);

void* BSShadowParabolicLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShadowParabolicLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428db8d0

// @f4 0x1428db920
// BSShadowParabolicLight::GetIsDualParabolicLight   bsshadowparaboliclight.h:55
namespace f4m_1428db930 {
struct Light_1428db930
{
    char pad[0x190];
    int mode;
};

bool BSShadowParabolicLight_GetIsDualParabolicLight(Light_1428db930* self)
{
    return self->mode == 2;
}
}   // namespace f4m_1428db930

// @f4 0x1428db930
// BSShadowParabolicLight::GetIsOmniLight   bsshadowparaboliclight.h:69
namespace f4m_1428db940 {
struct Object_1428db940 {
    char pad00[0x190];
    uint32_t state;  // 190
};

// True when the state at +0x190 is 2.
bool BSShadowParabolicLight_GetIsOmniLight(Object_1428db940* object)
{
    return object->state == 2;
}
}   // namespace f4m_1428db940

// @f4 0x1428db940
// BSShadowParabolicLight::GetIsParabolicLight   bsshadowparaboliclight.h:52
namespace f4m_1428db950 {
class BSShadowParabolicLight;

bool BSShadowParabolicLight_GetIsParabolicLight(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace f4m_1428db950

// @f4 0x1428db950
// BSShadowParabolicLight::GetNeedsClipPlanes   bsshadowparaboliclight.h:49
namespace f4m_1428db960 {
class BSShadowParabolicLight;

bool BSShadowParabolicLight_GetNeedsClipPlanes(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace f4m_1428db960

// @f4 0x1428db960
// BSShadowParabolicLight::GetPassExtraParam   bsshadowparaboliclight.h:77
namespace f4m_1428db970 {
class BSShadowParabolicLight;

int BSShadowParabolicLight_GetPassExtraParam(const BSShadowParabolicLight*)
{
    return 0;
}
}   // namespace f4m_1428db970

// @f4 0x142c0bc00
// `BSShadowParabolicLight::Accumulate'::`7'::`dynamic atexit destructor for 'kpbculler''
namespace f4m_142c0bc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kpbculler_f;
void BSParabolicCullingProcess_dtor(void *object);

void Accumulate_7_destroy_kpbculler() { BSParabolicCullingProcess_dtor(&kpbculler_f); }
}   // namespace f4m_142c0bc10
