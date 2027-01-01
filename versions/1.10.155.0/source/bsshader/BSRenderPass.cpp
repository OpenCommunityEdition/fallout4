#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14287d290
// BSRenderPass::BSRenderPass   bsrenderpass.cpp:142
namespace f4m_14287d2a0 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned char u50;
};


Object* BSRenderPass_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_14287d2a0

// @f4 0x14287d2d0
// BSRenderPass::BSRenderPass   bsrenderpass.cpp:170
namespace f4m_14287d2e0 {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSRenderPass
{
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, uint32_t technique, uint8_t numLights, BSLight** lights);

    void SetLights(uint8_t numLights, BSLight** lights);

    void* unk00;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    void* unk20;
    struct PassLinks
    {
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void Clear() { unk00 = 0; unk08 = 0; unk10 = 0; unk18 = 0; }
    } links;
    uint32_t technique;
    uint16_t unk4C;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t numLights;
};

// src: reasoned (initialises every field of the pass and returns it; BSRenderPass::SetLights is named in the symbol map)
BSRenderPass::BSRenderPass(BSShader* newShader, BSShaderProperty* property, BSGeometry* newGeometry, uint32_t newTechnique, uint8_t count, BSLight** lights)
{
    shader = newShader;
    unk00 = 0;
    unk20 = 0;
    shaderProperty = property;
    geometry = newGeometry;
    links.Clear();
    unk4C = 0;
    unk4E = 3;
    unk4F = 0;
    numLights = count;
    technique = newTechnique;
    if (count)
        SetLights(count, lights);
}
}   // namespace f4m_14287d2e0

// @f4 0x14287d340
// BSRenderPass::~BSRenderPass   bsrenderpass.cpp:225
namespace f4m_14287d350 {
// src: PC_PDB_2019 0x14287d350 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146732b78;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t BSGraphics_gRenderer[];
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSGraphics_Renderer_CleanupCommandBuffer(uint8_t*, uint8_t*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(uint8_t*, uint8_t*);

void BSRenderPass_dtor(uint8_t* a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    int32_t r4;
    t0 = *(uint64_t*)(a0 + 0x30);
    *(uint32_t*)(a0 + 0x48) = 0;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint8_t*)(a0 + 0x50) <= (uint8_t)0x4)) {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate((uint8_t*)DAT_146732b78, (uint8_t*)t0);
        } else {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t0, false);
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)(a0);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint8_t*)(a0 + 0x4d) = (uint8_t)0x0;
    if ((t1 != (uint64_t)0)) {
        BSGraphics_Renderer_CleanupCommandBuffer(BSGraphics_gRenderer, (uint8_t*)t1);
        t2 = *(uint64_t*)(a0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t2, false);
        v1 = t2;
    } else {
        v1 = v0;
    }
    t3 = *(uint64_t*)(a0 + 0x28);
    *(uint64_t*)(a0) = (uint64_t)0;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace f4m_14287d350

// @f4 0x14287d420
// BSRenderPass::Set   bsrenderpass.cpp:186
namespace f4m_14287d430 {
class BSLight;

struct BSRenderPass
{
    uint8_t unknown000[0x08];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x28];
    uint32_t unknown048;
    uint8_t unknown04c;
    uint8_t unknown04d;
    uint8_t unknown04e;
    uint8_t unknown04f;
};

void BSRenderPass_SetLights(BSRenderPass* object, uint8_t count, BSLight** lights);

void BSRenderPass_Set(BSRenderPass* object, uint64_t source, uint64_t value, uint64_t data, uint32_t flags, uint8_t count, BSLight** lights)
{
    object->unknown008 = source;
    object->unknown010 = value;
    object->unknown048 = flags;
    object->unknown018 = data;
    object->unknown04c = 0;
    BSRenderPass_SetLights(object, count, lights);
    object->unknown04d = 0;
    object->unknown04e = 3;
    object->unknown04f = 0;
}
}   // namespace f4m_14287d430

// @f4 0x14287d470
// BSRenderPass::SetLights   bsrenderpass.cpp:203
namespace f4m_14287d480 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton
extern void* DAT_146732b78;         // small block pool for short light lists

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(void* pool, void* block);

class BSLight;

class BSRenderPass
{
public:
    static BSLight** AllocateLightArray_f(unsigned int count);  // allocates a light list

    void SetLights(unsigned char numLights, BSLight** lights);

    char m_pad[0x30];
    BSLight** m_SceneLights;    // +0x30
    char m_pad2[0x18];
    unsigned char m_NumLights;  // +0x50
};

// src: reasoned name (Skyrim/Fallout 4 BSRenderPass keeps its scene light list at this spot; the
// render pass setup function stores its light count argument here).
// Reuses the light list when it is big enough, otherwise frees it and allocates one for numLights.
void BSRenderPass::SetLights(unsigned char numLights, BSLight** lights)
{
    BSLight** sceneLights = m_SceneLights;
    if (sceneLights && numLights > m_NumLights)
    {
        if (m_NumLights <= 4)
        {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(DAT_146732b78, sceneLights);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, sceneLights, false);
        }
        m_SceneLights = 0;
    }
    if (!m_SceneLights && numLights)
        m_SceneLights = AllocateLightArray_f(numLights);
    m_NumLights = numLights;
    for (unsigned char i = 0; i < numLights; ++i)
        m_SceneLights[i] = lights[i];
}
}   // namespace f4m_14287d480

// @f4 0x14287d560
// BSRenderPass::GetAlphaProperty   bsrenderpass.cpp:180
namespace f4m_14287d570 {
struct RenderResource;

struct RenderState {
    uint64_t state[38];
    RenderResource* resource;
};

struct RenderContext {
    uint64_t contextState[3];
    RenderState* state;

    RenderResource* BSRenderPass_GetAlphaProperty() const;
};

RenderResource* RenderContext::BSRenderPass_GetAlphaProperty() const
{
    return state->resource;
}
}   // namespace f4m_14287d570

// @f4 0x14287d580
// BSRenderPass::SetNext   bsrenderpass.cpp:255
namespace f4m_14287d590 {
struct Node
{
    uint8_t unknown000[0x38];
    Node* next;
};

void BSRenderPass_SetNext(Node* object, Node* next)
{
    if (next != nullptr)
    {
        next->next = object->next;
    }
    object->next = next;
}
}   // namespace f4m_14287d590

// @f4 0x14287d5a0
// BSRenderPass::operator new   bsrenderpass.cpp:89
namespace f4m_14287d5b0 {
extern __declspec(thread) uint32_t etMemContextS;
struct Counter_14287d770 {
    char pad00[0x34];
    volatile long count;  // 34
};
extern Counter_14287d770* DAT_146732b70;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(Counter_14287d770* counter);

// Runs BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate on the object at 0x146732b70 in allocation context 0x1c.
void BSRenderPass_op_new()
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x1C;
    BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(DAT_146732b70);
    etMemContextS = savedContext;
}
}   // namespace f4m_14287d5b0

// @f4 0x14287d5f0
// BSRenderPass::operator delete   bsrenderpass.cpp:108
namespace f4m_14287d600 {
extern void* DAT_146732b70;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(void*, void*);

void BSRenderPass_op_delete(void* apArg1)
{
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(DAT_146732b70, apArg1);
}
}   // namespace f4m_14287d600

// @f4 0x14287d610
// BSRenderPass::InitSDM   bsrenderpass.cpp:267
namespace f4m_14287d620 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438ca048;
extern void* DAT_1438ccdb0;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) UserPoolBase_FUN_141b1be00
{
public:
    UserPoolBase_FUN_141b1be00(void* manager, uint32_t size, uint32_t count) throw();
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public UserPoolBase_FUN_141b1be00
    {
    public:
        TLockingUserPool(void* manager, uint32_t count) throw()
            : UserPoolBase_FUN_141b1be00(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool58;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool20;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;

extern uint8_t DAT_146732b80;
extern Pool58 renderPassCacheAllocInstanceBuffer;
extern Pool20 lightArrayCacheAllocInstanceBuffer;
extern Pool58* DAT_146732b70;
extern Pool20* DAT_146732b78;

void BSRenderPass_InitSDM()
{
    if (!DAT_146732b80)
    {
        uint32_t count = DAT_1438ca048;
        DAT_146732b80 = 1;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        new (&renderPassCacheAllocInstanceBuffer) Pool58(DAT_1438ccdb0, count);
        DAT_146732b70 = &renderPassCacheAllocInstanceBuffer;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        new (&lightArrayCacheAllocInstanceBuffer) Pool20(DAT_1438ccdb0, 0x1000);
        DAT_146732b78 = &lightArrayCacheAllocInstanceBuffer;
    }
}
}   // namespace f4m_14287d620

// @f4 0x14287d700
// BSRenderPass::KillSDM   bsrenderpass.cpp:289
namespace f4m_14287d710 {
struct Object_14287d710
{
    virtual ~Object_14287d710();
};

extern Object_14287d710* DAT_146732b70;
extern Object_14287d710* DAT_146732b78;
extern bool              DAT_146732b80; // set while the two objects exist

// Destroys the two objects in place, when they exist.
void BSRenderPass_KillSDM()
{
    if (DAT_146732b80)
    {
        DAT_146732b70->~Object_14287d710();
        DAT_146732b70 = NULL;
        DAT_146732b78->~Object_14287d710();
        DAT_146732b78 = NULL;
        DAT_146732b80 = false;
    }
}
}   // namespace f4m_14287d710

// @f4 0x14287d760
// BSRenderPass::EnableBatchAllocMode   bsrenderpass.cpp:306
namespace f4m_14287d770 {
struct RefCounted_14287d770
{
    char pad00[0x34];
    long refCount;   
};

extern RefCounted_14287d770* DAT_146732b70;
extern RefCounted_14287d770* DAT_146732b78;

void BSRenderPass_EnableBatchAllocMode(bool enable)
{
    if (enable)
    {
        _InterlockedIncrement(&DAT_146732b70->refCount);
        _InterlockedIncrement(&DAT_146732b78->refCount);
    }
    else
    {
        _InterlockedDecrement(&DAT_146732b78->refCount);
        _InterlockedDecrement(&DAT_146732b70->refCount);
    }
}
}   // namespace f4m_14287d770

// @f4 0x14287d7a0
// `anonymous namespace'::AllocateLightArray   bsrenderpass.cpp:56
namespace f4m_14287d7b0 {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(void* heap);

extern void* DAT_146732b78;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct PoolSlot {
    void* value;

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
    }
};

// Returns a shared small-array block for counts up to four, otherwise allocates count pointer slots from the pool.
void* AllocateLightArray_f(unsigned int count)
{
    if (count <= 4) {
        return BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(DAT_146732b78);
    }
    return new PoolSlot[count];
}
}   // namespace f4m_14287d7b0

// @f4 0x14287d820
// `anonymous namespace'::DeallocateLightArray   bsrenderpass.cpp:71
namespace f4m_14287d830 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_146732b78;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(void*, void*);

void DeallocateLightArray_f(void* object, uint32_t value)
{
    if (value <= 4) {
        BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(DAT_146732b78, object);
        return;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, object, 0);
}
}   // namespace f4m_14287d830

// @f4 0x142b4e190
// `anonymous namespace'::`dynamic initializer for 'iRenderPassCacheSize''   bsrenderpass.cpp:48
namespace f4m_142b4e1a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438ca040;   // INISetting "iRenderPassCacheSize:Display"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iRenderPassCacheSize();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iRenderPassCacheSize:Display": registers it with the INISettingCollection.
// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at DAT_1438ca040)
void InitINISetting_iRenderPassCacheSize_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438ca040);
    etMemContextS = uiSaved;
    atexit_f(destroy_iRenderPassCacheSize);
}
}   // namespace f4m_142b4e1a0

// @f4 0x142c0ada0
// `anonymous namespace'::`dynamic atexit destructor for 'iRenderPassCacheSize''
namespace f4m_142c0adb0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438ca040;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at DAT_1438ca040)
void DestroyINISetting_iRenderPassCacheSize_Display()
{
	DAT_1438ca040 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ca040));
	Setting_dtor(&DAT_1438ca040);
}
}   // namespace f4m_142c0adb0
