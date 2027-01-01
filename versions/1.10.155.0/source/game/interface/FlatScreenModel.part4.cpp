#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140a01e50
// FlatScreenModel::~FlatScreenModel   flatscreenmodel.cpp:66
namespace f4m_140a01e60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_142d13320;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a600f0;
extern "C" void BSTEventSource_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
struct FlatScreenModel
{
    ~FlatScreenModel();
};

// src: PC_PDB_2019 0x140a01e60
FlatScreenModel::~FlatScreenModel()
{
    *(void**)this = &DAT_142d13320;

    void* source = DAT_145a600f8;
    if (source)
        BSTEventSource_UnregisterSink((char*)source + 0x10, this);

    void* name = (char*)this + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void**)((char*)this + 0x18);
    if (entry) {
        void* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            BSResource_EntryQueue_Push(queue, entry);
        }
    }

    BSFixedString_dtor(name);
    *(void**)this = &DAT_142d13308;
    DAT_145a600f0 = 0;
}
}   // namespace f4m_140a01e60

// @f4 0x140a01f20
// FlatScreenModel::ProcessEvent   flatscreenmodel.cpp:76
namespace f4m_140a01f30 {
// A named render target of the interface (enabled flag at +0x4c).
class UIRenderTarget
{
public:
    char m_pad[0x4c];
    bool enabled;  // +0x4c
};

class UI;

UIRenderTarget* Interface3D_Renderer_GetByName(const BSFixedString& name);
bool UI_CustomRendererHasQuads(UI* ui, const BSFixedString& menuName);
void Interface3D_Renderer_Enable(UIRenderTarget* target, bool flag);
void Interface3D_Renderer_Disable(UIRenderTarget* target);

extern UI* DAT_1458d0898;

// src: RTTI (FlatScreenModel vtable, slot 1)
class FlatScreenModel
{
public:
    int ProcessEvent(const void* event, void* source);

    char m_pad[0x10];
    BSFixedString menuName;  // +0x10
};

// src: reasoned name (event sink slot). Turns the menu's render target on or off to follow whether the menu is open.
int FlatScreenModel::ProcessEvent(const void* event, void* source)
{
    UIRenderTarget* target = Interface3D_Renderer_GetByName(menuName);
    if (target)
    {
        bool open = UI_CustomRendererHasQuads(DAT_1458d0898, menuName);
        if (open != target->enabled)
        {
            if (open)
                Interface3D_Renderer_Enable(target, false);
            else
                Interface3D_Renderer_Disable(target);
        }
    }
    return 0;
}
}   // namespace f4m_140a01f30

// @f4 0x140a01fa0
// FlatScreenModel::InitModel   flatscreenmodel.cpp:100
namespace f4m_140a01fb0 {
class NiNode;

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: RTTI (NiAVObject); layout src: modding community. Only the members used here are named.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void    DeleteThis();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual NiNode* IsNode();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount;     // 0x08
    uint8_t       unk0C[0x54];
    NiPoint3      translate;    // 0x60, local translation
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
};

// src: modding community (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : time(0.0f), camera(NULL), unk10(NULL), flags(0) {}

    float    time;
    void*    camera;
    void*    unk10;
    uint32_t flags;
};

void NiAVObject_Update(NiAVObject* object, NiUpdateData* data); // updates the object's world data

struct AttachedEffect
{
    uint8_t unk00[0x53];
    bool    unk53;
};

// Holds the attached effect; its layout is not known yet.
struct EffectSlot
{
    uint64_t unk00;
};

AttachedEffect* Interface3D_Renderer_GetByName(EffectSlot* slot);
void            Interface3D_Renderer_MainScreen_SetScreenAttached3D(AttachedEffect* effect, NiNode* target);
void            Interface3D_Renderer_Offscreen_SetDisplayMode(AttachedEffect* effect, uint32_t unk1, uint32_t unk2, const char* name);
void            Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(AttachedEffect* effect, const char* first, const char* second);
void            Interface3D_Renderer_Offscreen_SetPostEffect(AttachedEffect* effect, uint32_t unk);
void            Interface3D_Renderer_MainScreen_SetBackgroundMode(AttachedEffect* effect, bool unk);
void            Interface3D_Renderer_Offscreen_SetRenderTargetSize(AttachedEffect* effect, uint32_t unk);

// Setting values (the value fields of consecutive game settings).
extern float       DAT_14375abe8;
extern float       DAT_14375ac00;
extern float       DAT_14375ac18;
extern const char* DAT_14375abb8;
extern const char* DAT_14375abd0;
extern const char* DAT_14375aba0;

struct EffectRoot
{
    uint8_t     unk00[0x20];
    NiAVObject* object; // 0x20
};

struct EffectOwner
{
    void FlatScreenModel_InitModel();

    uint8_t     unk00[0x10];
    EffectSlot  slot;  // 0x10
    EffectRoot* root;  // 0x18
};

// Positions the root node from the settings and configures the effect attached to it.
void EffectOwner::FlatScreenModel_InitModel()
{
    NiNode* node = root->object->IsNode();
    if (node)
        node->IncRefCount();

    node->translate = NiPoint3(DAT_14375abe8, DAT_14375ac00, DAT_14375ac18);

    NiUpdateData updateData;
    NiAVObject_Update(node, &updateData);

    AttachedEffect* effect = Interface3D_Renderer_GetByName(&slot);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(effect, node);
    Interface3D_Renderer_Offscreen_SetDisplayMode(effect, 2, 0, DAT_14375abb8);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(effect, DAT_14375aba0, DAT_14375abd0);
    Interface3D_Renderer_Offscreen_SetPostEffect(effect, 2);
    effect->unk53 = true;
    Interface3D_Renderer_MainScreen_SetBackgroundMode(effect, false);
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(effect, 1);

    node->DecRefCount();
}
}   // namespace f4m_140a01fb0

// @f4 0x140a027a0
// FlatScreenModel::`scalar deleting destructor'
namespace f4m_140a027b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FlatScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FlatScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FlatScreenModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a027b0

// @f4 0x142a77840
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a77850 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77850()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a77850
