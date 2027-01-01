#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bstinterpolator.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryitem.h"

class BGSMaterialSwap;
class BSFixedString;
class BSTArrayHeapAllocator;
class ButtonEvent;
class EaseInEaseOutInterpolator;
class ExtraDataList;
class InputEvent;
class InventoryUserUIInterfaceEntry;
class MouseMoveEvent;
class NiAVObject;
class NiCamera;
class NiNode;
class NiPoint3;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class ThumbstickEvent;
struct LoadedInventoryModel;
struct RotationPositionInfo;
template <class T, class U> struct BSTTuple;
template <class T, int U> class BSTSmallArray;
template <class T> class GetCurrentRotationPositionFunctor;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSMaterialDB { struct DBTraits; }
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
namespace nsInventory3DManager { class NewInventoryMenuItemLoadTask; class NewInventoryMenuItemMaterialSwapMaterialLoadTask; class NewInventoryMenuItemMaterialSwapTextureLoadTask; }

struct BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(TESForm *apItemBase, TESBoundObject *apModelObj, NiPointer<NiAVObject> &aspModel, float afBoundRadius);
    ~BaseLoadedInventoryModel();
    void Update();
    void SetModelTranslate(NiPoint3 aLocation);
#ifdef BETAVERSION
    NiMatrix3 kOriginalRotation;
#endif
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject *pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima;
    NiPoint2 PanMaxima;
    float fInitialDistance;
    float fBoundRadius;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel {
    LoadedInventoryModel(TESForm *apItemBase, TESBoundObject *apModelObj, NiPointer<NiAVObject> &aspModel, float afBoundRadius,
                         unsigned __int64 hash, NiCamera *apRenderCamera);
    void Update();
    void SetModelTranslate(NiPoint3 aLocation);
    BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> LocationRotationInterp;
    NiNode *pLightOffsetNode;
    unsigned __int64 ItemHash;
    NiCamera *pRenderCamera;
};

class Inventory3DManager : public BSInputEventUser {
public:
    typedef BSTArray<LoadedInventoryModel> LoadedModelArray;
    Inventory3DManager();
    virtual ~Inventory3DManager();
    void Begin3D();
    void Display();
    void End3D();
    bool QActive() const { return pTempRef != nullptr; }
    void LoadInventoryItem(TESForm *apItemBase, const ExtraDataList *apExtraData, unsigned int aCount);
    void LoadInventoryItem(const InventoryUserUIInterfaceEntry &arEntry);
    void UnloadInventoryItem();
    bool GetPositionAnimating();
    bool ToggleItemZoom();
    bool GetZoomedIn();
    bool GetZoomedOut();
    bool GetZooming();
    void Pan(const NiPoint2 &arDelta);
    void Zoom(float aDelta);
    void SetZoomMax(float);
    bool GetModelAvailable() const;
    NiPoint3 GetModelTranslate() const;
    NiMatrix3 GetModelRotation() const;
    void GetModelInitialRotation(NiMatrix3 &arMatrix);
    float GetModelScale() const;
    void SetModelScreenPosition(const NiPoint3 &arPosition, bool abScreenCoords);
    void SetModelScale(float aScale);

    void EnableInput() {
        if (DisableInputUserCount > 0)
            --DisableInputUserCount;
    }

    void DisableInput() { ++DisableInputUserCount; }
    bool QInputEnabled() const { return DisableInputUserCount == 0; }
    void EnableRendering(const BSFixedString &aUserID);
    void DisableRendering(const BSFixedString &aUserID);
    bool QRenderingEnabled() const;
    void UpdateRenderingEnable();
    static void SetAllRenderingDisabled(bool aDisabled);
    void SetUseBoundForScale(bool abFlag) { bUseBoundForScale = abFlag; }
    void SetCenterOnBoundCenter(bool abFlag) { bCenterOnBoundCenter = abFlag; }
    void StartMouseRotation();
    void StopMouseRotation();
    const LoadedInventoryModel *GetLastInventoryModel() const { return LoadedModelsA.QSize() > 0 ? &LoadedModelsA.GetLast() : nullptr; }
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    void HighlightPart(NiAVObject *auiIndex);
    void HighlightPart(unsigned int auiIndex);
    void StoreModelPosition();
    void StoreModelXRotation();
    void RotateStoredAmount();
    void RotateModel(const NiPoint2 &arXY);
    void SetInterface3DRenderer(const BSFixedString &astrRenderer) { str3DRendererName = astrRenderer; }
    void ClearInterface3DRenderer() { str3DRendererName = BSFixedString::QEmptyString(); }
    void CenterOnBoundCenter();
    void ClearModel();
    void QueueLoad3D(const BGSInventoryItem &arItem, unsigned int auiItemExtraIndex, TESForm *apItemBaseOverride);
    float QMinZoomModifier() const { return MinZoomModifier; }
    float QMaxZoomModifier() const { return MaxZoomModifier; }
protected:
    TESBoundObject *GetBoundObj(TESForm *apItemBase) const;
    void AddLoadedModel(TESForm *apItemBase, TESBoundObject *apModelObj, NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash);
    void UpdateModelTransform(LoadedInventoryModel &, float);
    void UnloadModel(LoadedInventoryModel &aLoadedModel);
    void SetupItemForDisplay(TESForm *apItemBase);
    void FinishItemLoadTask();
    void StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start, RotationPositionInfo finish);
    void UpdateItemTransition();
    bool IsMagicalFormType(ENUM_FORM_ID aeFormType) const { return aeFormType == SPEL_ID || aeFormType == SHOU_ID || aeFormType == MGEF_ID; }
    static bool AllRenderingDisabled;
    static const unsigned int uiMaxLoadedModels_C;
    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) BSTArray<LoadedInventoryModel> LoadedModelsA;  // 8 bytes further than its type needs: the reason is not known
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR *pTempRef;
    BSTSmartPointer<ExtraDataList> spOriginalExtra;
    BSFixedString str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    TESForm *pItemBase;
    unsigned char DisableInputUserCount;
    BSTSet<BSFixedString> DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    unsigned int uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

namespace nsInventory3DManager {

class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemLoadTask(TESForm *apFormToLoad, TESBoundObject *apBound, TESObjectREFR *apTempRef, unsigned int auiUniqueIndex,
                                 float afAlpha, unsigned int aCount)
        : BSQueuedResourceCollection(IO_TASK_PRIORITY_MID, nullptr, true), ItemHash(0), pFormToLoad(apFormToLoad), pBound(apBound),
          pTempRef(apTempRef), fAlpha(afAlpha), uiUniqueIndex(auiUniqueIndex), Count(aCount) {}

    TESForm *QFormToLoad() const { return pFormToLoad; }
    TESBoundObject *QBound() const { return pBound; }
    TESObjectREFR *QTempREFR() const { return pTempRef; }
    const BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> &QModelHandles() const {
        return QRequestedHandles();
    }

    float QAlpha() const { return fAlpha; }
    void SetAlpha(float afAlpha) { fAlpha = afAlpha; }
    unsigned int QID() const { return uiUniqueIndex; }
    unsigned int QCount() const;
protected:
    virtual void DoRequestHandles();
public:
    unsigned __int64 ItemHash;
protected:
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialSwapMaterialTask;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask> spMaterialSwapTextureTask;
    TESForm *pFormToLoad;
    TESBoundObject *pBound;
    TESObjectREFR *pTempRef;
    float fAlpha;
    unsigned int uiUniqueIndex;
    unsigned int Count;
};

class WorkshopMenuItemLoadTask : public nsInventory3DManager::NewInventoryMenuItemLoadTask {
public:
    WorkshopMenuItemLoadTask(TESForm *apFormToLoad, TESBoundObject *apBound, TESObjectREFR *apTempRef, unsigned int auiUniqueIndex,
                             float afAlpha, unsigned int aCount)
        : NewInventoryMenuItemLoadTask(apFormToLoad, apBound, apTempRef, auiUniqueIndex, afAlpha, aCount) {}

    virtual ~WorkshopMenuItemLoadTask();
};

class NewInventoryMenuItemMaterialSwapTextureLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(nsInventory3DManager::NewInventoryMenuItemLoadTask *apParent)
        : BSQueuedResourceCollection(IO_TASK_PRIORITY_MID, apParent, true) {}

    void AddTexture(const char *apTextureName, bool asRGB) { TexturesToLoadA.Add(BSTTuple<BSFixedString, bool>(BSFixedString(apTextureName), asRGB)); }
protected:
    virtual void DoRequestHandles();
private:
    BSTArray<BSTTuple<BSFixedString, bool> > TexturesToLoadA;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *apParent)
        : BSQueuedResourceCollection(IO_TASK_PRIORITY_MID, apParent, true) {}

    void QueueMaterialSwap(const BGSMaterialSwap *apSwap);
protected:
    virtual void DoRequestHandles();
    virtual void DoOnCollectionFinished();
private:
    BSTArray<BSFixedString> MaterialsToLoadA;
};

}  // namespace nsInventory3DManager
