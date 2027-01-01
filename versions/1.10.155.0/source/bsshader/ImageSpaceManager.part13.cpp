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

// @f4 0x1427d9a00
// ImageSpaceManager::~ImageSpaceManager   imagespacemanager.cpp:161
namespace f4m_1427d9a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

void NiFree(void* memory) throw();

class NiRefObject_1427d9a10
{
public:
    virtual ~NiRefObject_1427d9a10() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;   // 0x08
};

template <class T>
class NiPointer_1427d9a10
{
public:
    ~NiPointer_1427d9a10() throw()
    {
        T* p = pointer;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    T* pointer;
};

class ImageSpaceEffect;

template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() { NiFree(values); }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() { Allocator::Destroy(data); }
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

class Member_FUN_14048eb00
{
public:
    ~Member_FUN_14048eb00() throw();
    char pad[8];
};

struct ImageSpaceEffectOwner_1427d9a10;
void ImageSpaceManager_Shutdown(ImageSpaceEffectOwner_1427d9a10* owner) throw();

struct ImageSpaceEffectOwner_1427d9a10
{
    ~ImageSpaceEffectOwner_1427d9a10() throw();
    

    char pad00[0x10];
    NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*> > effects;  // 0x10
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr28;    // 0x28
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr30;    // 0x30
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr38;    // 0x38
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr40;    // 0x40
    char pad48[0x130 - 0x48];
    Member_FUN_14048eb00 tail;                           // 0x130
};

ImageSpaceEffectOwner_1427d9a10::~ImageSpaceEffectOwner_1427d9a10() throw()
{
    ImageSpaceManager_Shutdown(this);
}
}   // namespace f4m_1427d9a10

// @f4 0x1427d9c60
// ImageSpaceManager::Shutdown   imagespacemanager.cpp:815
namespace f4m_1427d9c70 {
extern "C" void ImageSpaceManager_ShutdownEffects(void* self);
extern "C" void ImageSpaceManager_ShutdownGeometry(void* self);
extern "C" void ImageSpaceShaderParam_ClearConstantGroup(void* self);
extern "C" void ImageSpaceEffectHUDGlass_KillSDM();
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t BSImagespaceShader_DefaultParam;

struct Cls_1427d9c70 {
    uint8_t unk00[0x78];
    void* unk78;
    uint8_t unk80[0x134];
    uint8_t unk1b4;
};

extern "C" void ImageSpaceManager_Shutdown(Cls_1427d9c70* self)
{
    if (self->unk1b4 == 0) {
        return;
    }
    ImageSpaceManager_ShutdownEffects(self);
    ImageSpaceManager_ShutdownGeometry(self);
    ImageSpaceShaderParam_ClearConstantGroup(&BSImagespaceShader_DefaultParam);
    ImageSpaceEffectHUDGlass_KillSDM();
    self->unk1b4 = 0;
    void* ptr = self->unk78;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1427d9c70

// @f4 0x1427d9ce0
// ImageSpaceManager::AddEffect   imagespacemanager.cpp:869
namespace f4m_1427d9cf0 {
struct SlotTable
{
    uint8_t unknown000[0x18];
    void** slots;
    uint8_t unknown020[2];
    uint16_t usedCount;
    uint16_t occupied;
};

void ImageSpaceManager_AddEffect(SlotTable* table, uint32_t index, void* value)
{
    if (index >= table->usedCount)
    {
        table->usedCount = (uint16_t)(index + 1);
        if (value)
            ++table->occupied;
    }
    else
    {
        if (value)
        {
            if (table->slots[index] == NULL)
                ++table->occupied;
        }
        else
        {
            if (table->slots[index] != NULL)
                table->occupied = (uint16_t)(table->occupied + 0xFFFF);
        }
    }
    table->slots[index] = value;
}
}   // namespace f4m_1427d9cf0

// @f4 0x1427d9d50
// ImageSpaceManager::IsEffectActive   imagespacemanager.cpp:894
namespace f4m_1427d9d60 {
class FUN_1427d9d60_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual bool Check(); // 0x40
};

// Reasoned: the check of item i (array at 0x18), false for an empty slot.
struct FUN_1427d9d60_List
{
    bool ImageSpaceManager_IsEffectActive(uint32_t index);

    uint8_t               unk00[0x18];
    FUN_1427d9d60_Item** items; // 0x18
};

bool FUN_1427d9d60_List::ImageSpaceManager_IsEffectActive(uint32_t index)
{
    if (FUN_1427d9d60_Item* item = items[index])
        return item->Check();
    return false;
}
}   // namespace f4m_1427d9d60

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
