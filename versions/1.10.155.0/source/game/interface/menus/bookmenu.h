#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"

class BSFixedString;
class BSGeometry;
class BSScaleformExternalTexture;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class ExtraDataList;
class ExtraTextDisplayData;
class InputEvent;
class NiMatrix3;
class NiNode;
class NiPoint3;
class TESObjectBOOK;
class TESObjectREFR;
class UIMessage;
struct BSAnimationGraphEvent;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    BookMenu(const UIMessage &);
    virtual ~BookMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &arParams);
    void SetButtonVisibility(int aiPrev, int aiTake, int aiNext);
    static void OpenBookMenu(const BSStringT<char, -1, DynamicMemoryManagementPol> &astrBookText, const ExtraDataList *apExtraDataList,
                             TESObjectREFR *apBookREFR, TESObjectBOOK *apBookObject, NiPoint3 aLocation, const NiMatrix3 &aRotation,
                             float afScale, bool abInWorld);
    static void SetBookVisibility(bool aVisible);
protected:
    void SetBookText();
    void AnimatePageFlip(bool abNextPage);
    void PrepareBookText(char *astrBookText, unsigned __int64 auiStrLength);
    void GetIMGTagFilename(char *astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char *astrFilename);
    void InitBook();
    void LoadBook();
private:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspNewGraph);
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual void BackgroundTaskFinishedLoading();
    static BSStringT<char, -1, DynamicMemoryManagementPol> strBookText;
    static const ExtraTextDisplayData *pTextExtra;
    static const ExtraDataList *pBookExtraDataList;
    static TESObjectBOOK *pBookObject;
    static NiPointer<TESObjectREFR> spBookREFR;
    static NiPoint3 BookLoc;
    static NiMatrix3 BookRot;
    static float fScale;
    static bool bFromInventory;
    static const unsigned int uiNumPagesC;
    BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator> BookTextures;
    NiPointer<NiNode> spBookModel;
    NiPointer<BSGeometry> spTextSpecifierGeom;
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};
