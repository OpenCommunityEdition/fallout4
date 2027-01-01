#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1427da090
// ImageSpaceManager::RenderEndOfFrameEffects   imagespacemanager.cpp:956
namespace f4m_1427da0a0 {
uint64_t ImageSpaceManager_RenderEffectRange(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t ImageSpaceManager_RenderEndOfFrameEffects(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = ImageSpaceManager_RenderEffectRange(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x15), static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
    return callResult1;
}
}   // namespace f4m_1427da0a0

// @f4 0x1427da0c0
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1093
namespace f4m_1427da0d0 {
extern __declspec(thread) uint32_t etMemContextS;
struct Object_1427da0d0 {
    char pad00[0x18];
    void** entries;  // 18
};
void ImageSpaceManager_RenderEffect(Object_1427da0d0* object, void* entry, void* a, void* b, void* c);

// Runs ImageSpaceManager_RenderEffect on entry index in allocation context 0x1f.
void ImageSpaceManager_RenderEffect_2(Object_1427da0d0* object, uint32_t index, void* a, void* b, void* c)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1F;
    ImageSpaceManager_RenderEffect(object, object->entries[index], a, b, c);
    etMemContextS = savedContext;
}
}   // namespace f4m_1427da0d0

// @f4 0x1427da120
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1107
namespace f4m_1427da130 {
// src: PC_PDB_2019 0x1427da130

struct BSTriShape { void* vtable; };

class ImageSpaceEffectParam { public: void* vtable; };

namespace BSGraphics { enum TextureFilterMode : int { FILTER_POINT = 0 }; }

class ImageSpaceTexture {
public:
    ~ImageSpaceTexture();

    bool bFlag0;        // +0x00
    void* pPtr8;        // +0x08
    int64_t iHandle10;  // +0x10
    int iField18;       // +0x18
    int iField1c;       // +0x1c
    int iField20;       // +0x20
    bool bFlag24;       // +0x24
};

void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* p, int target);

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* param) = 0;
    void SetTexture(int index, ImageSpaceTexture* texture, BSGraphics::TextureFilterMode filter);
    char pad[0xa0];
    bool bDynamic;              // +0xa8
};

struct EffectArray {
    void* unused;
    ImageSpaceEffect** data;    // +8
    void* pad;
};

extern bool DAT_143850cd7;
struct TlsGuard {
    uint32_t old;
    TlsGuard() { old = etMemContextS; etMemContextS = 0x1f; }
    void release() { etMemContextS = old; }
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum : int { EFFECT_NONE = 0 };
    void RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget, ImageSpaceEffectParam* apParam);

    int scissor[4];                          // 0x00
    EffectArray pEffectList;                 // 0x10 (data at 0x18)
    BSTriShape* spScreenTriShape;            // 0x28
    BSTriShape* spScreenTriShapeColors;      // 0x30
    BSTriShape* spDynamicScreenTriShape;     // 0x38
    BSTriShape* spPartialScreenTriShape;     // 0x40
    bool bEnablePartialRender;               // 0x48
    int iMainTarget;                         // 0x4c
};

void ImageSpaceManager::RenderEffect(ImageSpaceEffectEnum aiEffect, int aiDestTarget,
                                     ImageSpaceEffectParam* apParam) {
    TlsGuard guard;

    ImageSpaceEffect* pEffect = pEffectList.data[(unsigned int)aiEffect];

    __declspec(align(8)) unsigned char destStorage[0x28];
    ImageSpaceTexture& dest = reinterpret_cast<ImageSpaceTexture&>(destStorage);
    dest.bFlag0 = false;
    dest.pPtr8 = nullptr;
    dest.iHandle10 = -1;
    dest.iField18 = -1;
    dest.iField1c = 0;
    dest.iField20 = 0;
    dest.bFlag24 = false;
    ImageSpaceTexture_SetTextureRenderTarget(&dest, aiDestTarget);

    if (pEffect) {
        pEffect->SetTexture(0, &dest, (BSGraphics::TextureFilterMode)0);

        BSTriShape** shape = bEnablePartialRender
            ? &spPartialScreenTriShape
            : ((pEffect->bDynamic && DAT_143850cd7)
                ? &spDynamicScreenTriShape
                : &spScreenTriShape);

        pEffect->Render(*shape, apParam);
        pEffect->SetTexture(0, nullptr, (BSGraphics::TextureFilterMode)0);
    }

    dest.~ImageSpaceTexture();
    guard.release();
}
}   // namespace f4m_1427da130

// @f4 0x1427da550
// ImageSpaceManager::RenderEffect   imagespacemanager.cpp:1174
namespace f4m_1427da560 {
extern __declspec(thread) uint32_t etMemContextS;
struct Object_1427da560 {
    char pad00[0x18];
    void** entries;  // 18
};
void ImageSpaceManager_RenderEffect_3(Object_1427da560* object, void* entry, void* a, void* b, void* c);

// Runs ImageSpaceManager_RenderEffect_3 on entry index in allocation context 0x1f.
void ImageSpaceManager_RenderEffect_4(Object_1427da560* object, uint32_t index, void* a, void* b, void* c)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1F;
    ImageSpaceManager_RenderEffect_3(object, object->entries[index], a, b, c);
    etMemContextS = savedContext;
}
}   // namespace f4m_1427da560

// @f4 0x1427da8e0
// ImageSpaceManager::Copy   imagespacemanager.cpp:1065
namespace f4m_1427da8f0 {
struct Holder
{
    uint8_t unknown000[0x240];
    uint64_t unknown240;
};

struct Root
{
    uint8_t unknown000[0x18];
    Holder* unknown018;
};

extern Root* ImageSpaceManager_pInstance;

void BSImagespaceShaderCopy_CopyRenderTarget(uint64_t object, void* context, uint32_t value);

void ImageSpaceManager_Copy(uint32_t value, void* context)
{
    Root* root = ImageSpaceManager_pInstance;
    Holder* holder = root->unknown018;
    uint64_t field = holder->unknown240;
    if (field == 0)
        return;
    uint64_t adjusted = field - 0x118;
    if (adjusted == 0)
        return;
    BSImagespaceShaderCopy_CopyRenderTarget(adjusted, context, value);
}
}   // namespace f4m_1427da8f0

// @f4 0x1427da920
// ImageSpaceManager::Gamma   imagespacemanager.cpp:1075
namespace f4m_1427da930 {
struct Type_1467220e8;
struct Type1_18;

struct Type_1467220e8
{
	char pad00[0x18];
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 a0[1];
};

extern __declspec(thread) unsigned int etMemContextS;
extern Type_1467220e8* ImageSpaceManager_pInstance;
void ImageSpaceManager_RenderEffect(Type_1467220e8*, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void ImageSpaceManager_Gamma(unsigned int auiArg0, unsigned int auiArg1, unsigned char auiArg2)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x1f;
	ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, ImageSpaceManager_pInstance->p18->a0[(unsigned __int64)((unsigned char)auiArg2 ? 0x10 : 0xe)], (unsigned int)auiArg0, (unsigned int)auiArg1, 0);
	etMemContextS = v0;
}
}   // namespace f4m_1427da930

// @f4 0x1427daa60
// ImageSpaceManager::SetBaseData   imagespacemanager.cpp:1307
namespace f4m_1427daa70 {
// ImageSpaceManager_SetBaseData: 8-byte field setter at offset 0x60.
// src: reasoned â€” plain qword setter shape.
struct Self1427daa70 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38; void* f40; void* f48; void* f50; void* f58;
    long long value;
};

void ImageSpaceManager_SetBaseData(Self1427daa70* self, long long value) {
    self->value = value;
}
}   // namespace f4m_1427daa70

// @f4 0x1427daa70
// ImageSpaceManager::SetOverrideBaseData   imagespacemanager.cpp:1416
namespace f4m_1427daa80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void ImageSpaceManager_SetOverrideBaseData(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_1427daa80

// @f4 0x1427daa80
// ImageSpaceManager::SetUnderwaterBaseData   imagespacemanager.cpp:1427
namespace f4m_1427daa90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void ImageSpaceManager_SetUnderwaterBaseData(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1427daa90

// @f4 0x1427dabd0
// ImageSpaceManager::ResetToBaseData   imagespacemanager.cpp:1435
namespace f4m_1427dabe0 {
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t ImageSpaceData_ClearModData(uint64_t);
uint64_t ImageSpaceData_SetBaseData(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

extern unsigned char ImageSpaceManager_kBaseDataLock[];

uint64_t ImageSpaceManager_ResetToBaseData(uint64_t arg1)
{
    BSReadWriteLock_LockForRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
    ImageSpaceData_ClearModData(arg1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (value3 != 0) {
        const uint64_t callResult3 = ImageSpaceData_SetBaseData(arg1 + 0x80, value3);
        const uint64_t callResult4 = ImageSpaceData_ClearModData(arg1 + 0x80);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x124) = value6;
        *reinterpret_cast<uint8_t*>(arg1 + 0x1b6) = 0;
        return BSReadWriteLock_UnlockRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t callResult3 = ImageSpaceData_SetBaseData(arg1 + 0x80, value4);
    const uint64_t callResult4 = ImageSpaceData_ClearModData(arg1 + 0x80);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x124) = value7;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1b6) = 0;
    return BSReadWriteLock_UnlockRead(reinterpret_cast<uintptr_t>(ImageSpaceManager_kBaseDataLock));
}
}   // namespace f4m_1427dabe0

// @f4 0x1427dac50
// ImageSpaceManager::PushEOFData   imagespacemanager.cpp:1453
namespace f4m_1427dac60 {
extern char DAT_146722150[];
struct Object_1427dac60 {
    char pad00[0x80];
    char block[0xb0];  // 80
};

// Copies the 0xb0-byte block at +0x80 into the global at 0x146722150.
void ImageSpaceManager_PushEOFData(Object_1427dac60* object)
{
    memcpy_s(DAT_146722150, 0xB0, object->block, 0xB0);
}
}   // namespace f4m_1427dac60

// @f4 0x1427dad30
// ImageSpaceManager::ApplyModData   imagespacemanager.cpp:1487
namespace f4m_1427dad40 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void ImageSpaceData_ApplyModifierData(void*);

void ImageSpaceManager_ApplyModData(Object* apArg1)
{
    ImageSpaceData_ApplyModifierData(&apArg1->m80);
}
}   // namespace f4m_1427dad40

// @f4 0x1427dad40
// ImageSpaceManager::ApplyModDataLimited   imagespacemanager.cpp:1498
namespace f4m_1427dad50 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void ImageSpaceData_ApplyModifierDataLimited(void*);

void ImageSpaceManager_ApplyModDataLimited(Object* apArg1)
{
    ImageSpaceData_ApplyModifierDataLimited(&apArg1->m80);
}
}   // namespace f4m_1427dad50

// @f4 0x1427dad50
// ImageSpaceManager::FinishApplyModifiers   imagespacemanager.cpp:1507
namespace f4m_1427dad60 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void ImageSpaceData_NormalizeColors(void*);

void ImageSpaceManager_FinishApplyModifiers(Object* apArg1)
{
    ImageSpaceData_NormalizeColors(&apArg1->m80);
}
}   // namespace f4m_1427dad60

// @f4 0x1427dad60
// ImageSpaceManager::SetLUTData   imagespacemanager.cpp:1367
namespace f4m_1427dad70 {
struct Object_1427dad70 {
    char pad00[0x130];
    char member[1];  // 130
};
void ImageSpaceManager_UpdateLUTData(void* member, void* argument);

// Calls ImageSpaceManager_UpdateLUTData on the member at +0x130 when an argument is given.
void ImageSpaceManager_SetLUTData(Object_1427dad70* object, void* argument)
{
    if (argument) {
        ImageSpaceManager_UpdateLUTData(object->member, argument);
    }
}
}   // namespace f4m_1427dad70

// @f4 0x1427dad80
// ImageSpaceManager::SetOverrideLUTData   imagespacemanager.cpp:1375
namespace f4m_1427dad90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct Handle
{
    void* data;
};

struct Resolved
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

extern void* DAT_146542018;

void BSFixedString_op_assign(Handle* a_dst, const Handle* a_src);
int BSFixedString_QLength(const Handle* a_handle);
void ImageSpaceManager_GetOrCreateLUTDataTexture(Resolved** a_dst, const Handle* a_src);

struct SlotSet
{
    Handle handles[4];
    uint32_t flags[4];
    Resolved* resolved[4];
    void* values[4];
};

SlotSet* ImageSpaceLUTData_ctor(SlotSet* a_this);
void ImageSpaceLUTData_dtor(SlotSet* a_this);

struct Owner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    SlotSet* slots;
};

void ImageSpaceManager_UpdateLUTData(SlotSet* a_dst, const SlotSet* a_src);

void ImageSpaceManager_SetOverrideLUTData(Owner* a_owner, const SlotSet* a_src)
{
    if (a_src) {
        if (!a_owner->slots) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            SlotSet* mem = (SlotSet*)DAT_1438cc980.Allocate(sizeof(SlotSet), 0, false);
            a_owner->slots = mem ? ImageSpaceLUTData_ctor(mem) : 0;
            for (uint32_t i = 0; i < 4; ++i) {
                a_owner->slots->flags[i] = a_src->flags[i];
                BSFixedString_op_assign(&a_owner->slots->handles[i], &a_src->handles[i]);
                if (BSFixedString_QLength(&a_src->handles[i])) {
                    ImageSpaceManager_GetOrCreateLUTDataTexture(&a_owner->slots->resolved[i], &a_src->handles[i]);
                    a_owner->slots->values[i] = a_owner->slots->resolved[i]->value;
                } else {
                    a_owner->slots->values[i] = DAT_146542018;
                }
            }
        } else {
            ImageSpaceManager_UpdateLUTData(a_owner->slots, a_src);
        }
    } else {
        SlotSet* old = a_owner->slots;
        if (old) {
            ImageSpaceLUTData_dtor(old);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
        a_owner->slots = 0;
    }
}
}   // namespace f4m_1427dad90

// @f4 0x1427daf40
// ImageSpaceManager::GetRadialBlurCenterFromWorldBound   imagespacemanager.cpp:1516
namespace f4m_1427daf50 {
void* ImageSpaceEffectRadialBlur_GetBoundParams(void* a, void* b, void* scratch);

// Calls ImageSpaceEffectRadialBlur_GetBoundParams with a scratch value in the third argument's slot.
void* ImageSpaceManager_GetRadialBlurCenterFromWorldBound(void* a, void* b)
{
    char scratch;
    return ImageSpaceEffectRadialBlur_GetBoundParams(a, b, &scratch);
}
}   // namespace f4m_1427daf50
