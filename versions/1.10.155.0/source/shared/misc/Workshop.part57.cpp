#include "f4_common.h"
#include "NiPoint3.h"
#include <atomic>
#include <stdint.h>

// @f4 0x14020b090
// Workshop::ToggleEditMode   workshop.cpp:12348
namespace f4m_14020b0a0 {
namespace Workshop {
    struct ContextData;
    void CancelActiveEdit(const ContextData& arContext) throw();
    void DestroyCurrentItem(const ContextData& arContext, bool aPreExisting) throw();
    void CreateNewReference(const ContextData& arContext, bool aPreExisting) throw();
    void ToggleEditMode(const ContextData& arContext);
}

struct PlayerCharacter {
    char pad[0xb1c];
    unsigned actorDoingPlayerCommand;
};

extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;
extern unsigned Workshop_hPlacementItem;
extern PlayerCharacter *pPlayer;
extern unsigned BSUntypedPointerHandle_hNull;
extern bool DAT_1436dbca8, DAT_1436dbc90;
extern float DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78;
extern float DAT_1436dbcd8, DAT_1436dbcc0, ImageSpaceEffectVatsTarget_fBurstAmount;
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float aRed, float aGreen, float aBlue) throw();
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor() throw();
extern void VatsEffectControl_Disable(bool abClearTargets) throw();

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? DAT_1436dbcc0 : DAT_1436dbcd8;
}
static inline void setDefaultColor() {
    if (DAT_1436dbc90)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

// src: PC_PDB_2019 0x14020b0a0
void Workshop::ToggleEditMode(const ContextData& arContext)
{
    bool bWasPlacing = Workshop_bActiveEdit;
    Workshop_bEditMode = !Workshop_bEditMode;
    CancelActiveEdit(arContext);
    if (Workshop_bEditMode) {
        HighlightMode mode = Default;
        const unsigned& invalid = BSUntypedPointerHandle_hNull;
        if (pPlayer->actorDoingPlayerCommand != invalid)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        VatsEffectControl_Disable(true);
        DestroyCurrentItem(arContext, false);
        Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
    } else {
        Workshop_hPlacementItem = !bWasPlacing ? BSUntypedPointerHandle_hNull : Workshop_hPlacementItem;
        CreateNewReference(arContext, false);
    }
}
}   // namespace f4m_14020b0a0

// @f4 0x14020b400
// Workshop::SetAdjustmentMode   workshop.cpp:13921
namespace f4m_14020b410 {
// src: PC_PDB_2019 0x14020b410

struct TESObjectCELL;
struct TESWorldSpace;

namespace Workshop
{
struct ContextData
{
    NiPoint3 LookPos;
    NiPoint3 LookDir;
    float fZAngle;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
};

void SetAdjustmentMode(ContextData const& arContext, bool abUseAdjust);
void UpdatePlacementItemTransl(NiPoint3 const& arTransl, ContextData const& arContext);
}

// The reference-count block a handle-referenced object carries at +0x20.
struct BSHandleRefObject
{
    void** vtable;
    std::atomic<long> refCount;

    // Drops one reference; every 0x400th release deletes the object.
    void DecRefCount()
    {
        long count = refCount.fetch_sub(1) - 1;
        if ((count & 0x3ff) == 0)
        {
            void** vt = vtable;
            ((void (*)(BSHandleRefObject*))vt[1])(this);
        }
    }
};

struct TESForm
{
    void** vtable;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;  // 0x20
};

extern bool Workshop_bAdjustMode;    // adjustment mode flag
extern void* Workshop_hPlacementItem;   // handle of the reference being grabbed
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(void* apHandle, void** appOut);
extern "C" void CalcPreferredGrabPtWS(TESObjectREFR* apRef, NiPoint3* apOut);

// Stores the adjustment mode, then moves the placement item to the preferred grab point of the grabbed reference.
void Workshop::SetAdjustmentMode(Workshop::ContextData const& arContext, bool abUseAdjust)
{
    Workshop_bAdjustMode = abUseAdjust;

    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, (void**)&spref);
    TESObjectREFR* ref = spref;
    if (ref)
    {
        NiPoint3 grabPtWS;
        CalcPreferredGrabPtWS(ref, &grabPtWS);
        Workshop::UpdatePlacementItemTransl(grabPtWS, arContext);
        ref->handleRef.DecRefCount();
    }
}
}   // namespace f4m_14020b410

// @f4 0x14020b480
// Workshop::CanGoDown   workshop.cpp:14011
namespace f4m_14020b490 {
extern uint16_t Workshop_uiCurrentRow;

// Reasoned: whether the global 16-bit counter is nonzero.
bool Workshop_CanGoDown()
{
    return Workshop_uiCurrentRow > 0;
}
}   // namespace f4m_14020b490
