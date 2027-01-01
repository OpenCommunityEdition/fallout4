#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsqueuedresourcecollection.h"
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
    BaseLoadedInventoryModel(TESForm * apItemBase, TESBoundObject * apModelObj, NiPointer<NiAVObject> & aspModel, float afBoundRadius);
    ~BaseLoadedInventoryModel();
    void Update();
    void SetModelTranslate(NiPoint3 aLocation);
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;  // 0x0
    TESBoundObject * pModelObj;  // 0x8
    NiPointer<NiAVObject> spModel;  // 0x10
    NiPoint2 PanMinima;  // 0x18
    NiPoint2 PanMaxima;  // 0x20
    float fInitialDistance;  // 0x28
    float fBoundRadius;  // 0x2c
    float HorizontalBound;  // 0x30
    float VerticalBound;  // 0x34
    float VerticalBoundOffset;  // 0x38
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel {
    LoadedInventoryModel(TESForm * apItemBase, TESBoundObject * apModelObj, NiPointer<NiAVObject> & aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera * apRenderCamera);
    void Update();
    void SetModelTranslate(NiPoint3 aLocation);
    BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> LocationRotationInterp;  // 0x40
    NiNode * pLightOffsetNode;  // 0x88
    unsigned __int64 ItemHash;  // 0x90
    NiCamera * pRenderCamera;  // 0x98
};

class Inventory3DManager : public BSInputEventUser {
public:
    typedef BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelArray;
    Inventory3DManager();
    virtual ~Inventory3DManager();
    void Begin3D();
    void Display();
    void End3D();
    bool QActive() const;
    void LoadInventoryItem(TESForm * apItemBase, const ExtraDataList * apExtraData, unsigned int aCount);
    void LoadInventoryItem(const InventoryUserUIInterfaceEntry & arEntry);
    void UnloadInventoryItem();
    bool GetPositionAnimating();
    bool ToggleItemZoom();
    bool GetZoomedIn();
    bool GetZoomedOut();
    bool GetZooming();
    void Pan(const NiPoint2 & arDelta);
    void Zoom(float aDelta);
    void SetZoomMax(float);
    bool GetModelAvailable() const;
    NiPoint3 GetModelTranslate() const;
    NiMatrix3 GetModelRotation() const;
    void GetModelInitialRotation(NiMatrix3 & arMatrix);
    float GetModelScale() const;
    void SetModelScreenPosition(const NiPoint3 & arPosition, bool abScreenCoords);
    void SetModelScale(float aScale);
    void EnableInput();
    void DisableInput();
    bool QInputEnabled() const;
    void EnableRendering(const BSFixedString & aUserID);
    void DisableRendering(const BSFixedString & aUserID);
    bool QRenderingEnabled() const;
    void UpdateRenderingEnable();
    static void SetAllRenderingDisabled(bool aDisabled);
    void SetUseBoundForScale(bool abFlag);
    void SetCenterOnBoundCenter(bool abFlag);
    void StartMouseRotation();
    void StopMouseRotation();
    const LoadedInventoryModel * GetLastInventoryModel() const;
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    void HighlightPart(NiAVObject * auiIndex);
    void HighlightPart(unsigned int auiIndex);
    void StoreModelPosition();
    void StoreModelXRotation();
    void RotateStoredAmount();
    void RotateModel(const NiPoint2 & arXY);
    void SetInterface3DRenderer(const BSFixedString & astrRenderer);
    void ClearInterface3DRenderer();
    void CenterOnBoundCenter();
    void ClearModel();
    void QueueLoad3D(const BGSInventoryItem & arItem, unsigned int auiItemExtraIndex, TESForm * apItemBaseOverride);
    float QMinZoomModifier() const;
    float QMaxZoomModifier() const;
protected:
    TESBoundObject * GetBoundObj(TESForm * apItemBase) const;
    void AddLoadedModel(TESForm * apItemBase, TESBoundObject * apModelObj, NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash);
    void UpdateModelTransform(LoadedInventoryModel &, float);
    void UnloadModel(LoadedInventoryModel & aLoadedModel);
    void SetupItemForDisplay(TESForm * apItemBase);
    void FinishItemLoadTask();
    void StartItemInterpolation(LoadedInventoryModel & arModel, RotationPositionInfo start, RotationPositionInfo finish);
    void UpdateItemTransition();
    bool IsMagicalFormType(ENUM_FORM_ID aeFormType) const;
    static bool AllRenderingDisabled;
    static const unsigned int uiMaxLoadedModels_C;
    bool bUseBoundForScale : 1;  // 0x10
    bool bStartedZoomThisFrame : 1;  // 0x10
    bool bUseStoredModelPosition : 1;  // 0x10
    bool bRotating : 1;  // 0x10
    bool bModelPositionInScreenCoords : 1;  // 0x10
    bool bCenterOnBoundCenter : 1;  // 0x10
    NiPoint3 ModelPosition;  // 0x14
    float ModelScale;  // 0x20
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;  // 0x30
    NiPoint3 InitialPosition;  // 0x48
    NiPoint3 StoredPostion;  // 0x54
    NiMatrix3 InitialRotation;  // 0x60
    NiQuaternion StoredRotation;  // 0x90
    NiPoint2 PreviousInput;  // 0xa0
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;  // 0xa8
    TESObjectREFR * pTempRef;  // 0xb0
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spOriginalExtra;  // 0xb8
    BSFixedString str3DRendererName;  // 0xc0
    BGSInventoryItem QueuedDisplayItem;  // 0xc8
    unsigned int uiItemExtraIndex;  // 0xd8
    TESForm * pItemBase;  // 0xe0
    unsigned char DisableInputUserCount;  // 0xe8
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DisableRendererUsers;  // 0xf0
    float fStoredXRotation;  // 0x120
    float fZoomDirection;  // 0x124
    float fZoomProgress;  // 0x128
    float MinZoomModifier;  // 0x12c
    float MaxZoomModifier;  // 0x130
    unsigned int uiHightlightedPart;  // 0x134
    bool bQueueShowItem;  // 0x138
    bool bMouseRotation;  // 0x139
    bool bPrevUsesCursorFlag;  // 0x13a
    bool bPrevUpdateUsesCursorFlag;  // 0x13b
    bool AddedLightsToScene;  // 0x13c
};

namespace nsInventory3DManager {

class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemLoadTask(TESForm * apFormToLoad, TESBoundObject * apBound, TESObjectREFR * apTempRef, unsigned int auiUniqueIndex, float afAlpha, unsigned int aCount);
    TESForm * QFormToLoad() const;
    TESBoundObject * QBound() const;
    TESObjectREFR * QTempREFR() const;
    const BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> & QModelHandles() const;
    float QAlpha() const;
    void SetAlpha(float afAlpha);
    unsigned int QID() const;
    unsigned int QCount() const;
protected:
    virtual void DoRequestHandles();
public:
    unsigned __int64 ItemHash;  // 0xb8
protected:
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialSwapMaterialTask;  // 0xc0
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask> spMaterialSwapTextureTask;  // 0xc8
    TESForm * pFormToLoad;  // 0xd0
    TESBoundObject * pBound;  // 0xd8
    TESObjectREFR * pTempRef;  // 0xe0
    float fAlpha;  // 0xe8
    unsigned int uiUniqueIndex;  // 0xec
    unsigned int Count;  // 0xf0
};

class WorkshopMenuItemLoadTask : public nsInventory3DManager::NewInventoryMenuItemLoadTask {
public:
    WorkshopMenuItemLoadTask(TESForm * apFormToLoad, TESBoundObject * apBound, TESObjectREFR * apTempRef, unsigned int auiUniqueIndex, float afAlpha, unsigned int aCount);
    virtual ~WorkshopMenuItemLoadTask();
};

class NewInventoryMenuItemMaterialSwapTextureLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(nsInventory3DManager::NewInventoryMenuItemLoadTask * apParent);
    void AddTexture(const char * apTextureName, bool asRGB);
protected:
    virtual void DoRequestHandles();
private:
    BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator> TexturesToLoadA;  // 0xb8
    NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;  // 0xd0
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask * apParent);
    void QueueMaterialSwap(const BGSMaterialSwap * apSwap);
protected:
    virtual void DoRequestHandles();
    virtual void DoOnCollectionFinished();
private:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> MaterialsToLoadA;  // 0xb8
};

}  // namespace nsInventory3DManager
