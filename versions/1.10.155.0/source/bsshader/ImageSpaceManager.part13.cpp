#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427d9940
// ImageSpaceManager::ImageSpaceManager   imagespacemanager.cpp:152
namespace f4m_1427d9950 {
extern "C" void* DAT_143086cb0;
extern "C" void* DAT_143086cc0;
void* NiMalloc(uint64_t size);
void ImageSpaceBaseData_ctor(void* self);
void ImageSpaceLUTData_ctor(void* self);
void ImageSpaceManager_Initialize(void* self);

template <typename T>
struct NiRect {
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;

    NiRect()
        : m_left(0)
        , m_right(0)
        , m_top(0)
        , m_bottom(0)
    {
    }
};

struct NiTArray {
    void* vftable;
    void* m_pBase;
    uint32_t m_usMaxSize;
    uint32_t m_usGrowBy;

    NiTArray()
    {
        vftable = &DAT_143086cb0;
        m_usMaxSize = 0xe8;
        m_usGrowBy = 0x10000;
        m_pBase = NiMalloc(0x740);
    }
};

struct NiTPrimitiveArray : NiTArray {
    NiTPrimitiveArray()
    {
        vftable = &DAT_143086cc0;
    }
};

template <typename T>
struct NiPointer {
    T* m_pObject;

    NiPointer()
        : m_pObject(0)
    {
    }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;

    NiColorA()
        : r(0.0f)
        , g(0.0f)
        , b(0.0f)
        , a(0.0f)
    {
    }
};

struct ImageSpaceData {
    uint8_t data[0xb0];

    ImageSpaceData()
    {
        ImageSpaceBaseData_ctor(this);
    }
};

struct ImageSpaceLUTData {
    uint8_t data[0x70];

    ImageSpaceLUTData()
    {
        ImageSpaceLUTData_ctor(this);
    }
};

class ImageSpaceManager {
public:
    NiRect<int32_t> ScissorRect;
    NiTPrimitiveArray pEffectList;
    NiPointer<void> spScreenTriShape;
    NiPointer<void> spScreenTriShapeColors;
    NiPointer<void> spDynamicScreenTriShape;
    NiPointer<void> spPartialScreenTriShape;
    bool bEnablePartialRender;
    int32_t iMainTarget;
    NiColorA kRefractionTint;
    const void* pBaseData;
    const void* pOverRideBaseData;
    const void* pUnderwaterBaseData;
    void* pConsoleBaseData;
    ImageSpaceData kCurrentEOFData;
    ImageSpaceLUTData LUTData;
    ImageSpaceLUTData* pOverrideLUTData;
    float MotionBlurIntensity;
    float MotionBlurMaxBlur;
    uint32_t ForceNoBokehDepthOfField;
    bool bIsReady;
    bool bSaveTarget;
    bool UseBokehDepthOfField;

    ImageSpaceManager();
};

ImageSpaceManager::ImageSpaceManager()
    : ScissorRect()
    , pEffectList()
    , spScreenTriShape()
    , spScreenTriShapeColors()
    , spDynamicScreenTriShape()
    , spPartialScreenTriShape()
    , bEnablePartialRender(false)
    , kRefractionTint()
    , pOverRideBaseData(0)
    , pUnderwaterBaseData(0)
    , pConsoleBaseData(0)
    , kCurrentEOFData()
    , LUTData()
    , pOverrideLUTData(0)
    , ForceNoBokehDepthOfField(0)
    , bIsReady(false)
    , bSaveTarget(false)
    , UseBokehDepthOfField(false)
{
    ImageSpaceManager_Initialize(this);
}
}   // namespace f4m_1427d9950

// @f4 0x1427d9d70
// ImageSpaceManager::SetupEffects   imagespacemanager.cpp:878
namespace f4m_1427d9d80 {
struct FUN_1427d9d80_Object;

struct FUN_1427d9d80_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(FUN_1427d9d80_Object* self, FUN_1427d9d80_Object* obj, uint32_t flags);
};

struct FUN_1427d9d80_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FUN_1427d9d80_Object** unk18;
};

extern "C" void ImageSpaceManager_SetupEffects(FUN_1427d9d80_Object* self)
{
    for (int64_t offset = 0; offset < 0x240; offset += 8) {
        FUN_1427d9d80_Object* obj = *reinterpret_cast<FUN_1427d9d80_Object**>(
            reinterpret_cast<uint8_t*>(self->unk18) + offset);
        if (obj != nullptr) {
            FUN_1427d9d80_VTable* vtable = *reinterpret_cast<FUN_1427d9d80_VTable**>(obj);
            vtable->unk18(obj, self, 0);
        }
    }
}
}   // namespace f4m_1427d9d80

// @f4 0x1427d9dc0
// ImageSpaceManager::ReloadShaders   imagespacemanager.cpp:910
namespace f4m_1427d9dd0 {
class PrimaryPart {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void Reset(bool keep);

    uint8_t unk08[0x110];
};

class ResetInterface {
public:
    virtual void v00();
};

class Resettable : public PrimaryPart, public ResetInterface {
};

struct ResetContainer {
    uint8_t unk00[0x78];
    ResetInterface* second;
    uint64_t unk80;
    ResetInterface* first;
    uint8_t unk90[0x1b0];
    ResetInterface* items[0xa0];
};

struct ResetOwner {
    void ImageSpaceManager_ReloadShaders();

    uint8_t unk00[0x18];
    ResetContainer* container;
};

// Resets every element, then the two fixed ones.
void ResetOwner::ImageSpaceManager_ReloadShaders() {
    for (uint32_t i = 0; i < 0xa0; ++i) {
        ResetInterface* item = container->items[i];
        if (item) {
            static_cast<Resettable*>(item)->Reset(false);
        }
    }
    static_cast<Resettable*>(container->first)->Reset(false);
    static_cast<Resettable*>(container->second)->Reset(false);
}
}   // namespace f4m_1427d9dd0
