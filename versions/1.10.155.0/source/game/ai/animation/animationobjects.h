#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"

class AnimationObject;
class AnimationObjects;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSInputEnableLayer;
class BSTArrayHeapAllocator;
class IDebugText;
class NiAVObject;
class QueuedAnimationObject;
class TESObjectANIO;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted {
public:
    AnimationObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, TESObjectANIO * apTESAnimObj, const NiPointer<QueuedAnimationObject> & arspQueued);
    AnimationObject(const AnimationObject & arRhs);
    AnimationObject();
    virtual ~AnimationObject();
    AnimationObject & operator=(const AnimationObject & arRhs);
private:
    virtual void BackgroundTaskFinishedLoading();
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x1c
    TESObjectANIO * pTESAnimObject;  // 0x20
    NiPointer<NiAVObject> spLoaded3D;  // 0x28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;  // 0x30
    unsigned __int64 BackupCheckOnRelease;  // 0x38
    bool bAttachVisible;  // 0x40
    bool bLoadOnFinishLoadSave;  // 0x41
};

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationObjects();
    ~AnimationObjects();
    void QueueAnimationObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, TESObjectANIO * apTESAnimObject);
    void DrawAnimationObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, TESObjectANIO * apTESAnimObject);
    void ReleaseAnimationObjectForRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ReleaseAnimationObjects();
    bool GetUsingAnimationObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool Loaded(QueuedAnimationObject * apQueuedAnimObj, bool abFinishLoadGame);
    void CheckEvent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BSFixedString & arTestEvent);
    void ShowDebugText(IDebugText * apDebugText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    unsigned int QCount() const { return AnimObject.QSize(); }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame();
    void SaveAnimation(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadAnimation(BGSLoadGameBuffer * apLoadGameBuffer);
    void Update();
private:
    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;  // 0x8
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;  // 0x20
    unsigned int iInputLayerID;  // 0x28
    BSNonReentrantSpinLock ObjectALock;  // 0x2c
#ifdef BETAVERSION
    unsigned int uiHighCount;  // 0x30
#endif
};
