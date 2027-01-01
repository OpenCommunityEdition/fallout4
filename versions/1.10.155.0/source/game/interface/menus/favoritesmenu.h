#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"

class BGSConstructibleObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class ButtonEvent;
class FavoritesManager;
class InputEvent;
class PipboyObject;
class QueuedFile;
class QuickContainerStateEvent;
class TESBoundObject;
class UIMessage;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BGSInventoryListEvent { struct Event; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace InventoryInterface { class Handle; struct FavoriteChangedEvent; }

namespace FavoriteMgr_Events {

struct ComponentFavoriteEvent {
    ComponentFavoriteEvent(const TESBoundObject *apComponent, bool aIsFavorited) : pComponent(apComponent), IsFavorited(aIsFavorited) {}
    const TESBoundObject *pComponent;
    bool IsFavorited;
};

}  // namespace FavoriteMgr_Events

class FavoritesManager : public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>, public BSInputEventSingleUser,
        public BSTEventSink<BGSInventoryListEvent::Event>, public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
        public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    enum FAVORITE_SLOT {
        FS_LEFT_3,
        FS_LEFT_2,
        FS_LEFT_1,
        FS_RIGHT_1,
        FS_RIGHT_2,
        FS_RIGHT_3,
        FS_UP_3,
        FS_UP_2,
        FS_UP_1,
        FS_DOWN_1,
        FS_DOWN_2,
        FS_DOWN_3,
        FS_COUNT,
    };
    FavoritesManager();
    virtual ~FavoritesManager();
    void RegisterPlayer();
    void UnregisterPlayer();
    unsigned int QNumFavorites() const { return 12; }
    void SetAllowStimpak(bool aFlag) { AllowStimpakUse = aFlag; }
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual BSEventNotifyControl ProcessEvent(const InventoryInterface::FavoriteChangedEvent &,
                                              BSTEventSource<InventoryInterface::FavoriteChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &, BSTEventSource<BGSInventoryListEvent::Event> *);
    bool CanFavorite(const TESBoundObject *apObj);
    bool UseQuickkeyItem(int aQuickkeyIndex);
    void ClearCurrentAmmoCount();
    void SetQuickkeyItem(const InventoryInterface::Handle &arHandleID, const BSTArray<unsigned int, BSTArrayHeapAllocator> &auiStackID,
                         int aQuickkeyIdx);
    void SetQuickkeyItem(const InventoryInterface::Handle &arHandleID, unsigned int auiStackID, int aQuickkeyIdx);
    void QueueBufferedGeometry(int aStoredSlot);
    void ToggleModFavorite(const BGSConstructibleObject *apRecipe);
    void ToggleComponentFavorite(const TESBoundObject *apComponent);
    bool IsModFavorite(const BGSConstructibleObject *apRecipe) const;
    bool IsComponentFavorite(const TESBoundObject *apComponent) const;
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const;
    unsigned int GetFavoritedComponentCount() const { return FavoritedComponents.QSize(); }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void PreloadFavoritesGeometry();
private:
    FavoritesManager::FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString &aEventName);
    const PipboyObject *GetQuickkeyInvEntry(int aQuickkeyIndex);
    FavoritesManager::FAVORITE_SLOT GetStoredFavSlot(TESBoundObject *apBaseObj);
    void SetStoredFavSlot(TESBoundObject *apBaseObj, FavoritesManager::FAVORITE_SLOT aStoredSlot);
    TESBoundObject *StoredFavTypes[12];
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];
    BSTSet<const BGSConstructibleObject *, BSTScatterTableDefaultHashPolicy> FavoriteModsA;
    BSTHashMap<const TESBoundObject *, unsigned int, BSTDefaultScatterTable> FavoritedComponents;
    BSTSmallArray<int, 12> WeaponLoadedAmmo;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;
    bool AllowStimpakUse;
};

class FavoritesMenu : public GameMenuBase {
public:
    FavoritesMenu(const UIMessage &);
    virtual ~FavoritesMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual bool CanHandleWhenDisabled(const ButtonEvent *apEvent);
protected:
    void PopulateFavorites();
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > FavEntryClipTargets[12];
    bool PreviousMovementToDirectionalValue;
};
