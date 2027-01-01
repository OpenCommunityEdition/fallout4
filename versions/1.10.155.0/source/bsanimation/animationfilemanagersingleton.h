#pragma once
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"

class AnimationFileManagerSingleton;
class BSAnimationGraphManager;
class BSFixedString;
class BShkbAnimationGraph;
class hkBool;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;
struct RequestIdleFunctor;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton, public BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer> {
    AnimationFileManagerSingleton(const AnimationFileManagerSingleton &);
public:
    AnimationFileManagerSingleton();
    virtual ~AnimationFileManagerSingleton();
    static void InitSDM();
    static void KillSDM();
    bool RequestIdles(const BSFixedString & arEventName, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimationGraph, const BSFixedString & arAnimationFilename, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManager);
    void CancelAllLoadingIdlesForGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManagerC);
    bool ClearAllLoadedIdlesForGraphManager(const BSAnimationGraphManager & arManagerC);
    void ClearAllUnclaimedLoadedIdlesForGraphManager(const BSAnimationGraphManager & arManagerC);
    bool CancelIdle(const BSFixedString & arAnimationFilename, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManager);
    bool IsLoading(const BSFixedString & arAnimationFilename, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManager) const;
    bool LoadSavedIdle(const BSFixedString & arAnimationFilename, unsigned __int64 auiAnimationGraph) const;
    void Update();
    void UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManagerC);
private:
    virtual hkbAnimationBindingWithTriggers * GetBindingForClipGeneratorImpl(const hkbContext & arContext, hkbClipGenerator & arClipGen);
    virtual hkbAnimationBindingWithTriggers * GetBindingForDynamicClipImpl(const hkbContext & arContext, hkbClipGenerator & arClipGen);
    virtual void DeactivateDynamicClipImpl(const hkbContext & arContext, hkbClipGenerator & arClipGen);
    virtual hkBool CheckLoadingClipImpl(const hkbContext & arContext, hkbClipGenerator & arClipGen);
    AnimationFileManagerSingleton & operator=(const AnimationFileManagerSingleton &);
};

struct RequestIdleFunctor {
private:
    RequestIdleFunctor(const RequestIdleFunctor &);
public:
    RequestIdleFunctor(const BSFixedString & arEventName, const BSFixedString & arAnimFilePath, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManager);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph) const;
    bool QSucceeded() const { return bSuccess; }
private:
    RequestIdleFunctor & operator=(const RequestIdleFunctor &);
    BSFixedString EventName;  // 0x0
    BSFixedString AnimFilePath;  // 0x8
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;  // 0x10
    bool bSuccess;  // 0x18
};
