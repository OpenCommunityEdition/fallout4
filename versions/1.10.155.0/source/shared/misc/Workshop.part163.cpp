// @f4 0x140217de0
// Workshop::ProcessExitWorkshop   workshop.cpp:12225
// src: PC_PDB_2019 0x140217df0
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <stddef.h>
#include "NiPointer.h"
#include "Workshop_ContextData.h"
#include "MemoryManager.h"
#include "Setting.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_HandleEntries[];

// The handle lookup is an inline template in the game's headers: this unit sees its body and calls the kept copy.
// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PlayerCharacter : public Actor {
public:
    char unkActorEnd[0xb1c - sizeof(Actor)];
    ObjectRefHandle hWorkshopTarget;   // 0xb1c
};
static_assert(offsetof(PlayerCharacter, hWorkshopTarget) == 0xb1c, "PlayerCharacter::hWorkshopTarget");
extern NiPointer<PlayerCharacter> pPlayer;   // 0x145aa4388

class BGSKeyword;
class ExtraDataList;
class PlayerCamera {
public:
    void SetAllowAutoVanityMode(bool abAllow);   // 0x14124a850
    void Force3rdPerson();                       // 0x14124a520
};
class BSInputEnableLayer {
public:
    unsigned int DecRef();                       // 0x141b22460
};

struct ExtraDataVisitor {
    bool* pbFound;
};

namespace Workshop {
    struct WorkshopModeEvent {
        WorkshopModeEvent(TESObjectREFR* apWorkshop, bool abStart) : spWorkshop(apWorkshop), Start(abStart) {}
        NiPointer<TESObjectREFR> spWorkshop;
        bool Start;
    };
}
template<class T> class BSTEventSource;
template<> class BSTEventSource<Workshop::WorkshopModeEvent> {
public:
    void Notify(const Workshop::WorkshopModeEvent& arEvent);   // 0x1402478c0
};
namespace Workshop {
    template<class T> BSTEventSource<T>& QSource();             // 0x14022a520
}

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // BSUntypedPointerHandle<21,5>::hNull
extern bool Workshop_bActiveEdit;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;
extern bool Workshop_bEditMode;
extern ObjectRefHandle Workshop_hPlacementItem;
extern bool DAT_146721f54;
extern NiPoint3 Workshop_PlacementItemTranslLS;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hCurrentPowerConnection;
extern uint32_t Workshop_CurrentPowerConnectionType;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern uint32_t Workshop_FirstPowerConnectionType;
extern ObjectRefHandle Workshop_hLastPlacedSplineMarker;
extern uint32_t Workshop_LastPlacedSplineConnectionType;
// The placement Z rotation, a float: Workshop::RecenterPlacementRef (0x1401f4e50) reads it with a float load and adds
// the context's angle. The symbols have no entry for it. Reset here with 0.0f.
extern float Workshop_fItemZRotation;
extern bool Workshop_bDropMode;
extern bool Workshop_bSnapMode;
extern BSInputEnableLayer* Workshop_spInputLayer;
extern bool Workshop_bEnabled;
extern bool Workshop_ExpandActiveEditRequested;
extern BGSKeyword* DAT_1458e0970;
extern PlayerCamera* DAT_1458ceb28;
extern Setting DAT_1436dbcd0;
extern Setting DAT_1436dbcb8;
extern Setting DAT_1436dbca0;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern Setting DAT_1436dbc88;
extern Setting DAT_1436dbc40;
extern Setting DAT_1436dbc58;
extern Setting DAT_1436dbc70;
extern bool Workshop_bFirstPerson;
extern BSTArray<void*, BSTArrayHeapAllocator> Workshop_MovingStackedItemsA;
extern BSTArray<void*, BSTArrayHeapAllocator> Workshop_MovingStackedWiresA;

class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float afRed, float afGreen, float afBlue);   // 0x1428340f0
};
void ClearOverrideColor_FUN_142834180();
class VatsEffectControl {
public:
    static void Disable(bool abImmediate);   // 0x1401e82a0
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool abAllowReentry);   // 0x140befd70
};
// Stand-in for ExtraDataList::ForEachLinkedRefChild<lambda>(lambda&, BGSKeyword*): the lambda captures one bool by
// reference; its generated name cannot be written here, so the capture block is a named struct.
void VisitWorkshopExtraData_FUN_140226110(ExtraDataList* apList, ExtraDataVisitor* apVisitor, BGSKeyword* apKeyword);

namespace Workshop {
    namespace { void RemovePhysicsForScrappableWorkshopReferences(); }
    void CancelActiveEdit(const ContextData& arContext);                 // 0x14020b6e0
    void DestroyCurrentItem(const ContextData& arContext, bool abFlag);  // 0x14020cce0
    void DestroySharedWorkshopContainer();                               // 0x14020e1f0
    void DropUnsupportedItems(const ContextData& arContext);             // 0x14020fc00
    void ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry);
}

void Workshop::ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry)
{
    RemovePhysicsForScrappableWorkshopReferences();

    Workshop_ExitSignaled = false;
    Workshop_AllowReentryOnExit = false;
    bool bResetSelection = !Workshop_bActiveEdit && Workshop_bEditMode;

    CancelActiveEdit(arContext);
    if (bResetSelection) {
        Workshop_hPlacementItem.iBits = BSUntypedPointerHandle_hNull.iBits;
    }
    DAT_146721f54 = true;
    DestroyCurrentItem(arContext, false);

    Workshop_PlacementItemTranslLS.x = NiPoint3::ZERO.x;
    Workshop_PlacementItemTranslLS.z = NiPoint3::ZERO.z;
    Workshop_hPlacementItem.iBits = BSUntypedPointerHandle_hNull.iBits;
    Workshop_PlacementItemTranslLS.y = 300.0f;
    Workshop_hCurrentPowerConnection.iBits = BSUntypedPointerHandle_hNull.iBits;
    Workshop_CurrentPowerConnectionType = 0;
    Workshop_hFirstPowerConnection.iBits = BSUntypedPointerHandle_hNull.iBits;
    Workshop_FirstPowerConnectionType = 0;
    Workshop_hLastPlacedSplineMarker.iBits = BSUntypedPointerHandle_hNull.iBits;
    Workshop_LastPlacedSplineConnectionType = 0;
    Workshop_fItemZRotation = 0.0f;
    Workshop_bDropMode = false;
    Workshop_bSnapMode = false;

    NiPointer<TESObjectREFR> spworkshop;
    ObjectRefHandleManager::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    Workshop_hCurrentWorkshop.iBits = BSUntypedPointerHandle_hNull.iBits;

    VatsEffectControl::Disable(true);
    DestroySharedWorkshopContainer();

    BSInputEnableLayer* pLayer = Workshop_spInputLayer;
    if (pLayer) {
        Workshop_spInputLayer = 0;
        if (pLayer->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pLayer, false);
        }
    }

    bool bWasThirdPerson = Workshop_bEnabled;
    Workshop_bEditMode = true;
    Workshop_bEnabled = false;
    WorkshopMenu::HideWorkshopMenu(aAllowReentry);
    Workshop_ExpandActiveEditRequested = false;

    if (spworkshop) {
        bool bFound = false;
        if (DAT_1458e0970) {
            ExtraDataList* pList = spworkshop->spExtraList.pPtr;
            ExtraDataVisitor kVisitor = { &bFound };
            VisitWorkshopExtraData_FUN_140226110(pList, &kVisitor, DAT_1458e0970);
        }
    }

    DAT_1458ceb28->SetAllowAutoVanityMode(true);
    // highlight for the current workshop selection
    int32_t iMode = 6;
    if (pPlayer->hWorkshopTarget.iBits != BSUntypedPointerHandle_hNull.iBits) {
        iMode = 1;
    }
    ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca0.uValue.b ? DAT_1436dbcb8.uValue.f : DAT_1436dbcd0.uValue.f;
    switch (iMode) {
    case 1:
        ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca0.uValue.b ? DAT_1436dbcd0.uValue.f : DAT_1436dbcb8.uValue.f;
    case 0:
        if (DAT_1436dbc88.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        ClearOverrideColor_FUN_142834180();
        break;
    case 2:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.Float(), DAT_1436dbc58.Float(), DAT_1436dbc70.Float());
        break;
    case 4:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.Float() - 0.1f, DAT_1436dbc58.Float() - 0.1f, DAT_1436dbc70.Float() - 0.1f);
        break;
    case 3:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case 5:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ClearOverrideColor_FUN_142834180();
        break;
    }
    DropUnsupportedItems(arContext);
    if (bWasThirdPerson && !Workshop_bFirstPerson) {
        DAT_1458ceb28->Force3rdPerson();
    }

    if (Workshop_MovingStackedItemsA.data) {
        Workshop_MovingStackedItemsA.Deallocate();
        Workshop_MovingStackedItemsA.size = 0;
    }
    if (Workshop_MovingStackedWiresA.data) {
        Workshop_MovingStackedWiresA.Deallocate();
        Workshop_MovingStackedWiresA.size = 0;
    }

    QSource<WorkshopModeEvent>().Notify(WorkshopModeEvent(spworkshop, false));
}
