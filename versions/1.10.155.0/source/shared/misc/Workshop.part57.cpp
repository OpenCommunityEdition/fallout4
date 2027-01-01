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

// @f4 0x14020b300
// Workshop::UpdateItemPanDistance   workshop.cpp:13887
namespace f4m_14020b310 {
// Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
struct ContextData;

extern float DAT_1436dbeb8;              // Workshop::fItemHoldDistantSpeed  // src: PDB 1.10.155
extern float Workshop_PlacementItemTranslLS;              // Workshop::PlacementItemTranslLS.x  // src: PDB 1.10.155

bool Workshop_CheckFreeMovePosition(const ContextData* arContext);  // Workshop::CheckFreeMovePosition  // src: PDB 1.10.155

void __fastcall Workshop_UpdateItemPanDistance(const ContextData* arContext, bool abLeft, float afGain) // Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
{
    float oldX = Workshop_PlacementItemTranslLS;
    float delta = DAT_1436dbeb8;
    delta = delta * afGain;
    if (!abLeft)
        delta = -delta;
    Workshop_PlacementItemTranslLS = delta + oldX;
    if (!Workshop_CheckFreeMovePosition(arContext))
        Workshop_PlacementItemTranslLS = oldX;
}
}   // namespace f4m_14020b310

// @f4 0x14020b360
// Workshop::UpdateItemVerticalDistance   workshop.cpp:13901
namespace f4m_14020b370 {
extern float DAT_1436dbeb8;
extern float DAT_1458dfe48;
bool Workshop_CheckFreeMovePosition();

void Workshop_UpdateItemVerticalDistance(void* self, bool increase, float delta) {
    float previous = DAT_1458dfe48;
    float step = DAT_1436dbeb8 * delta;
    if (!increase)
        step = -step;
    DAT_1458dfe48 = previous + step;
    if (!Workshop_CheckFreeMovePosition())
        DAT_1458dfe48 = previous;
}
}   // namespace f4m_14020b370

// @f4 0x14020b3c0
// Workshop::ResetItemLocalSpaceTransl   workshop.cpp:13912
namespace f4m_14020b3d0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da8;
extern float DAT_142c66a68;
extern float Workshop_PlacementItemTranslLS;
extern float DAT_1458dfe48;
extern float DAT_1458dfe44;

void Workshop_ResetItemLocalSpaceTransl()
{
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    DAT_1458dfe48 = DAT_145c08da8;
    DAT_1458dfe44 = DAT_142c66a68;
}
}   // namespace f4m_14020b3d0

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

// @f4 0x14020b4a0
// Workshop::CanGoUp   workshop.cpp:14012
namespace f4m_14020b4b0 {
uint64_t Workshop_GetSelectedWorkshopMenuNode(uint32_t, uint64_t);

extern uint16_t Workshop_uiCurrentRow;

bool Workshop_CanGoUp()
{
    uint32_t outputValue1;
    const uint16_t value1 = Workshop_uiCurrentRow;
    outputValue1 = 0;
    const uint64_t callResult1 = Workshop_GetSelectedWorkshopMenuNode((static_cast<uint32_t>(value1) + 1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1 != 0;
}
}   // namespace f4m_14020b4b0

// @f4 0x14020b4e0
// Workshop::CanGoLeft   workshop.cpp:14013
namespace f4m_14020b4f0 {
extern "C" uint16_t Workshop_uiCurrentRow;
extern "C" void* Workshop_GetSelectedWorkshopMenuNode(uint32_t id, uint32_t* out);

extern "C" bool Workshop_CanGoLeft()
{
    uint32_t value = 0;
    void* result = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &value);
    if (result != nullptr && value > 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_14020b4f0

// @f4 0x14020b520
// Workshop::CanGoRight   workshop.cpp:14014
namespace f4m_14020b530 {
struct Local8;
struct Result0;
struct Type2_8;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x20];
	unsigned int u20;
};

extern unsigned short Workshop_uiCurrentRow;
Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned int, void*);

unsigned char Workshop_CanGoRight()
{
	Local8 kLocal8;
	unsigned int v0 = Workshop_uiCurrentRow;
	kLocal8.u0 = 0;
	Result0* r0 = Workshop_GetSelectedWorkshopMenuNode(v0, &kLocal8);
	if (r0)
	{
	Type2_8* v1 = r0->p8;
	if (kLocal8.u0 < (r0->p8->u20 - 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14020b530

// @f4 0x14020b570
// Workshop::ChangeFocusedRowSelection   workshop.cpp:14024
namespace f4m_14020b580 {
class TESObjectCELL;

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout for the cell field used here.
struct ContextData {
    uint8_t pad00[0x20];
    TESObjectCELL* pCell;  // 0x20
};

// src: PC_PDB_2019 (class name). Reasoned layout for parent, children array, count, and selection flag.
class WorkshopMenuNode {
public:
    uint8_t pad00[0x08];
    WorkshopMenuNode* pParent;     // 0x08
    WorkshopMenuNode** pChildren;  // 0x10
    uint8_t pad18[0x08];
    uint32_t uiChildCount;         // 0x20
    uint8_t pad24[0x24];
    bool bSelected;                // 0x48
};

// src: PC_PDB_2019 (class and member names).
class PlacementItemData {
public:
    void Clear();
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
bool GetAvailableCount(unsigned int& aruiCount, unsigned int auiRow, unsigned int auiIndex);
void CreateNewReference(const ContextData& arContext, bool abForce);
bool CanScrapPlacementRef(bool abCheck);
void ChangeVATSShaderBasedOnNewSelection(TESObjectCELL* apCell);

} // namespace Workshop

extern uint16_t Workshop_uiCurrentRow;                       // currently focused workshop menu row
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;    // active placement item data
extern bool Workshop_bEditMode;                           // suppresses automatic reference creation when set
extern uint32_t BSUntypedPointerHandle_hNull;                       // invalid ObjectRefHandle sentinel
extern uint32_t Workshop_hPlacementItem;                       // current placement reference handle

namespace Workshop {

// Moves selection left or right within the focused workshop row and updates the preview reference and VATS shader.
bool ChangeFocusedRowSelection(bool abLeft, const ContextData& arContext)
{
    bool bChanged = false;
    unsigned int uiIndex = 0;
    WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiIndex);
    if (pNode) {
        if ((!abLeft && uiIndex < pNode->pParent->uiChildCount - 1) || (abLeft && 0 != uiIndex)) {
            bChanged = true;
            unsigned int uiNewIndex = uiIndex + (abLeft ? -1 : 1);
            pNode->bSelected = false;
            pNode->pParent->pChildren[uiNewIndex]->bSelected = true;

            Workshop_CurrentPlacementItemData.Clear();

            uiIndex = 0;
            bool bHasAvailable = GetAvailableCount(uiIndex, Workshop_uiCurrentRow, uiNewIndex) && uiIndex > 0;
            if (!Workshop_bEditMode && bHasAvailable) {
                CreateNewReference(arContext, false);
            }

            if (Workshop_hPlacementItem != BSUntypedPointerHandle_hNull && (bHasAvailable || !CanScrapPlacementRef(true))) {
                ChangeVATSShaderBasedOnNewSelection(arContext.pCell);
            }
        }
    }

    return bChanged;
}

} // namespace Workshop
}   // namespace f4m_14020b580

// @f4 0x14020b680
// Workshop::HasActiveEditItem   workshop.cpp:14060
namespace f4m_14020b690 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint8_t Workshop_bActiveEdit;
extern uint32_t Workshop_hPlacementItem;

bool Workshop_HasActiveEditItem()
{
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_hNull) {
        if (Workshop_bActiveEdit != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14020b690

// @f4 0x14020b6b0
// Workshop::HasPlacementItem   workshop.cpp:14076
namespace f4m_14020b6c0 {
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int BSUntypedPointerHandle_hNull;
    extern int Workshop_hPlacementItem;
}

bool CountersDiffer()
{
    return Workshop_hPlacementItem != BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_14020b6c0
