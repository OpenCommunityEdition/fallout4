#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "havok_base.h"

// @f4 0x1401ef120
// Workshop::GetObjectCount   workshop.cpp:15531
namespace f4m_1401ef130 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct VisitTarget;
struct Item;
struct VisitFilter;

struct Reference
{
    uint64_t objectPrefix[4];
    HandleRefCount handle;
    uint64_t referenceState[26];
    VisitTarget* target;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
        {
            HandleRefCount& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
            {
                handle.DeleteThis();
            }
        }
    }
};

struct VisitContext
{
    Item* item;
    uint32_t* result;
};

extern uint32_t Workshop_hCurrentWorkshop;
extern VisitFilter* DAT_1458dff40;

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, Reference*& reference);
void ExtraDataList_ForEachLinkedRefChild(VisitTarget* target, VisitContext* context, VisitFilter* filter);

uint32_t Workshop_GetObjectCount(Item* item)
{
    uint32_t result = 0;
    ReferencePointer resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, resolved.object);
    ReferencePointer found = resolved;
    if (found.object)
    {
        VisitContext context = {item, &result};
        ExtraDataList_ForEachLinkedRefChild(found.object->target, &context, DAT_1458dff40);
    }
    const uint32_t value = result;
    found.Release();
    return value;
}
}   // namespace f4m_1401ef130

// @f4 0x1401ef1c0
// Workshop::ToggleWorkshopMode   workshop.cpp:15309
namespace f4m_1401ef1d0 {
extern uint8_t Workshop_bEnabled;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;

void Workshop_StartWorkshop(void*);

void Workshop_ToggleWorkshopMode(void*, void* object)
{
    if (Workshop_bEnabled == 0) {
        Workshop_StartWorkshop(object);
        return;
    }
    Workshop_ExitSignaled = true;
    Workshop_AllowReentryOnExit = true;
}
}   // namespace f4m_1401ef1d0

// @f4 0x1401ef1f0
// Workshop::SetWorkshopAdjustInputMode   workshop.cpp:15323
namespace f4m_1401ef200 {
extern void* DAT_1458d0780;
extern uint32_t* Workshop_spInputLayer;

void BSInputEnableManager_EnableUserEvent(void* target, uint32_t value, int mode, uint8_t flag, int priority);

void Workshop_SetWorkshopAdjustInputMode(uint8_t enable)
{
    uint8_t disabled = (enable == 0);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *Workshop_spInputLayer, 1, disabled, 2);
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, *Workshop_spInputLayer, 2, disabled, 2);
}
}   // namespace f4m_1401ef200

// @f4 0x1401ef260
// Workshop::QEnabled   workshop.cpp:15331
namespace f4m_1401ef270 {
extern uint8_t Workshop_bEnabled;

uint32_t Workshop_QEnabled()
{
    return Workshop_bEnabled;
}
}   // namespace f4m_1401ef270

// @f4 0x1401ef270
// Workshop::InitSDM   workshop.cpp:16513
namespace f4m_1401ef280 {
extern unsigned char kReferenceEventSink[];
extern unsigned char DAT_1436dc2e0[];
extern unsigned char DAT_1436dc2e8[];
extern unsigned char DAT_1436dc2f0[];
extern unsigned char DAT_1436dc2f8[];
void TESHarvestEvent_RegisterSink(void*);
void Workshop_InitItemRecipeMaps();
void LocationLinked_RegisterSink(void*);
void TESObjectREFR_Events_RegisterForDestructionStageChanged(void*);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(void*);
void Bleedout_RegisterSink(void*);

void Workshop_InitSDM()
{
    TESObjectREFR_Events_RegisterForOpenCloseEvent(kReferenceEventSink);
    TESObjectREFR_Events_RegisterForDestructionStageChanged(DAT_1436dc2e0);
    TESHarvestEvent_RegisterSink(DAT_1436dc2e8);
    LocationLinked_RegisterSink(DAT_1436dc2f0);
    Workshop_InitItemRecipeMaps();
    Bleedout_RegisterSink(DAT_1436dc2f8);
}
}   // namespace f4m_1401ef280

// @f4 0x1401ef2c0
// Workshop::KillSDM   workshop.cpp:16527
namespace f4m_1401ef2d0 {
// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    uint8_t unk000[0xB1C];
    uint32_t uiGrabbedHandle;  // B1C
};

extern TESObjectREFR* pPlayer;       // the player
extern const uint32_t BSUntypedPointerHandle_hNull;       // the invalid handle
extern hkReferencedObject* DAT_1458e09a0;  // the workshop's placement shape
extern float ImageSpaceEffectVatsTarget_fBurstAmount;                // the highlight's fade value

extern Setting DAT_1436dbc40;  // highlight colour red
extern Setting DAT_1436dbc58;  // highlight colour green
extern Setting DAT_1436dbc70;  // highlight colour blue
extern Setting DAT_1436dbc88;  // a bool: use the placement colour
extern Setting DAT_1436dbca0;  // a bool: fade direction
extern Setting DAT_1436dbcb8;  // fade value A
extern Setting DAT_1436dbcd0;  // fade value B

// src: PC_PDB_2019 (class and member names)
class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float afRed, float afGreen, float afBlue);
};

namespace Workshop {
    // src: PC_PDB_2019 (class and member names)
    class PlacementItemData {
    public:
        void Clear();
    };

    void KillSDM();
}

// Workshop helpers (unnamed in the shared symbol map)
void Workshop_RemovePhysicsForScrappableWorkshopReferences();
void ImageSpaceEffectVatsTarget_ClearOverrideColor();
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(void* apObject);
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(void* apObject);
void TESHarvestEvent_UnregisterSink(void* apObject);
void LocationLinked_UnregisterSink(void* apObject);
void Bleedout_UnregisterSink(void* apObject);

extern char kReferenceEventSink[8];
extern char DAT_1436dc2e0[8];
extern char DAT_1436dc2e8[8];
extern char DAT_1436dc2f0[8];
extern char DAT_1436dc2f8[8];
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;

enum HighlightMode_1401ef2d0 {
    kHighlight_Placement,
    kHighlight_Grabbed,
    kHighlight_Invalid,
    kHighlight_Selected,
    kHighlight_Faded,
    kHighlight_Scrap,
    kHighlight_None
};

// src: PC_PDB_2019 0x1401ef2d0
void Workshop::KillSDM()
{
    Workshop_RemovePhysicsForScrappableWorkshopReferences();
    const bool bHasShape = DAT_1458e09a0 != nullptr;
    if (bHasShape) {
        DAT_1458e09a0->removeReference();
    }
    DAT_1458e09a0 = nullptr;
    const HighlightMode_1401ef2d0 aeMode = pPlayer->uiGrabbedHandle != BSUntypedPointerHandle_hNull ? kHighlight_Grabbed : kHighlight_None;
    ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca0.uValue.b ? DAT_1436dbcb8.uValue.f : DAT_1436dbcd0.uValue.f;
    switch (aeMode) {
    case kHighlight_Grabbed:
        ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca0.uValue.b ? DAT_1436dbcd0.uValue.f : DAT_1436dbcb8.uValue.f;
    case kHighlight_Placement:
        if (DAT_1436dbc88.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        break;
    case kHighlight_Invalid:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.uValue.f, DAT_1436dbc58.uValue.f,
                                                     DAT_1436dbc70.uValue.f);
        break;
    case kHighlight_Faded:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.uValue.f - 0.1f, DAT_1436dbc58.uValue.f - 0.1f,
                                                     DAT_1436dbc70.uValue.f - 0.1f);
        break;
    case kHighlight_Selected:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case kHighlight_Scrap:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        break;
    }
    TESObjectREFR_Events_UnregisterForOpenCloseEvent(kReferenceEventSink);
    TESObjectREFR_Events_UnregisterForDestructionStageChanged(DAT_1436dc2e0);
    TESHarvestEvent_UnregisterSink(DAT_1436dc2e8);
    LocationLinked_UnregisterSink(DAT_1436dc2f0);
    Bleedout_UnregisterSink(DAT_1436dc2f8);
    Workshop_CurrentPlacementItemData.Clear();
}
}   // namespace f4m_1401ef2d0
