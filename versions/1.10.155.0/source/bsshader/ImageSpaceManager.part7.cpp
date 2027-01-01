#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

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
