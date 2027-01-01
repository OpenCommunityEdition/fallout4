#pragma once
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSAnimationDBData;
class BSAnimationGraphManager;
class BSFixedString;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class hkbAnimationBindingWithTriggers;
struct LoadedIdleAnimData;
struct LoadingIdleAnimData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BShkbHkxDB { struct DBTraits; }

struct LoadedIdleAnimData {
private:
    LoadedIdleAnimData(const LoadedIdleAnimData &);
public:
    LoadedIdleAnimData(const BSFixedString & arAnimationFilename, const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > & arIdleHandle, unsigned __int64 auiAnimationGraph);
private:
    LoadedIdleAnimData & operator=(const LoadedIdleAnimData &);
public:
    BSFixedString AnimationFilename;  // 0x0
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > IdleHandle;  // 0x8
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;  // 0x10
    unsigned __int64 uiTemplate;  // 0x18
    const unsigned __int64 uiAnimationGraph;  // 0x20
};

struct LoadingIdleAnimData {
    LoadingIdleAnimData(const LoadingIdleAnimData & arCopyFrom);
    LoadingIdleAnimData(const BSFixedString & arEventName, const BSFixedString & arAnimationFilename, const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > & arIdleHandle, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimationGraph, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspManager);
private:
    LoadingIdleAnimData & operator=(const LoadingIdleAnimData &);
public:
    BSFixedString EventName;  // 0x0
    BSFixedString AnimationFilename;  // 0x8
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > IdleHandle;  // 0x10
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> spAnimGraph;  // 0x18
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;  // 0x20
};

namespace {

class LoadingHandleQueue {
public:
    unsigned int QSize() const { return LoadingHandleAndBindingQueue.QSize(); }
    void Push(const BSFixedString &, const BSFixedString &, const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    bool Pop(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &);
    bool IsLoading(const BSFixedString &, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &) const;
    bool RemoveLoadingIdle(const BSFixedString &, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    void PopAllForManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    void Clear();
    void AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> &);
private:
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> LoadingHandleAndBindingQueue;  // 0x0
};

}  // namespace
