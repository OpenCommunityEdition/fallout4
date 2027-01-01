#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/ideferreddeleter.h"
#include "game/misc/bgsmovieplayer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSAnimationGraphManager;
class BSCloneReserver;
class BSTempEffect;
class BipedAnim;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class TESBoundObject;
class TESObjectREFR;
struct MovieResource;
struct PositionPlayerEvent;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace DeferredDeleter { class QueueStatusEvent; }

namespace {

// The items that a policy has processed wait in its own queue until the frame after.
template <class QueuePolicy>
class ProcessQueuePolicyBase {
    typedef typename QueuePolicy::ItemType ItemType;

    virtual bool ProcessItemImpl(const ItemType &aItem, ItemType &arProcessedItem) = 0;

public:
    bool Push(const ItemType &aItem);
    ProcessResult ProcessNow(const ItemType &aItem, ItemType &arProcessedItem);
    ProcessResult PopProcessedItem(ItemType &arItem);
    bool HasItems() const;
    unsigned int ItemCount() const;
    unsigned int QueueSize() const;

private:
    ProcessQueuePolicyBase(const ProcessQueuePolicyBase<QueuePolicy> &);

protected:
    ProcessQueuePolicyBase();
    ~ProcessQueuePolicyBase();

private:
    ProcessQueuePolicyBase<QueuePolicy> &operator=(const ProcessQueuePolicyBase<QueuePolicy> &);

    QueueWithOverflow<ItemType, QueuePolicy::iQueueSize> ItemQueue;
};

struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct BaseObjectQueuePolicy {
    typedef TESBoundObject *ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct ReferenceQueuePolicy {
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ItemType;
    static const int iQueueSize = 2048;

    static const char *QName();
};

struct Actor3DQueuePolicy {
    typedef NiPointer<NiAVObject> ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct BipedAnimQueuePolicy {
    typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct TempEffectQueuePolicy {
    typedef NiPointer<BSTempEffect> ItemType;
    static const int iQueueSize = 2048;

    static const char *QName();
};

struct QueuedFileQueuePolicy {
    typedef NiPointer<QueuedFile> ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct CloneReserverQueuePolicy {
    typedef NiPointer<BSCloneReserver> ItemType;
    static const int iQueueSize = 64;

    static const char *QName();
};

struct MuzzleFlashQueuePolicy {
    typedef const MuzzleFlash *ItemType;
    static const int iQueueSize = 32;

    static const char *QName();
};

struct MovieResourceQueuePolicy {
    typedef MovieResource ItemType;
    static const int iQueueSize = 4;

    static const char *QName();
};

template <class QueuePolicy>
class PointerCleanupPolicy {
public:
    bool CleanupItem(const typename QueuePolicy::ItemType &aItem);
};

template <class QueuePolicy>
class FormPointerCleanupPolicy {
public:
    bool CleanupItem(const typename QueuePolicy::ItemType &aItem);
};

template <class QueuePolicy>
class ReferenceHandleCleanupPolicy {
public:
    bool CleanupItem(const typename QueuePolicy::ItemType &aItem);
};

template <class QueuePolicy>
class MovieResourceCleanupPolicy {
public:
    bool CleanupItem(const typename QueuePolicy::ItemType &aItem);
};

template <class QueuePolicy>
class ReferenceHandleProcessPolicy : public ProcessQueuePolicyBase<QueuePolicy> {
    ReferenceHandleProcessPolicy(const ReferenceHandleProcessPolicy<QueuePolicy> &);

public:
    ReferenceHandleProcessPolicy();

private:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType &aItem, typename QueuePolicy::ItemType &arProcessedItem);
    ReferenceHandleProcessPolicy<QueuePolicy> &operator=(const ReferenceHandleProcessPolicy<QueuePolicy> &);
};

template <class QueuePolicy>
class TempEffectProcessPolicy : public ProcessQueuePolicyBase<QueuePolicy> {
    TempEffectProcessPolicy(const TempEffectProcessPolicy<QueuePolicy> &);

public:
    TempEffectProcessPolicy();

private:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType &aItem, typename QueuePolicy::ItemType &arProcessedItem);
    TempEffectProcessPolicy<QueuePolicy> &operator=(const TempEffectProcessPolicy<QueuePolicy> &);
};

template <class QueuePolicy>
class QueuePostCleanupPolicy {
    QueuePostCleanupPolicy(const QueuePostCleanupPolicy<QueuePolicy> &);

public:
    QueuePostCleanupPolicy();

    bool Push(const typename QueuePolicy::ItemType &aItem);
    bool Pop(typename QueuePolicy::ItemType &arItem);

private:
    QueuePostCleanupPolicy<QueuePolicy> &operator=(const QueuePostCleanupPolicy<QueuePolicy> &);

    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::iQueueSize> ItemQueue;
};

class DDQueueCollection : public BSTSingletonSDM<DDQueueCollection, BSTSingletonSDMOpStaticBuffer>,
        public BSTEventSink<PositionPlayerEvent>, public BSTEventSource<DeferredDeleter::QueueStatusEvent>, private IDDQueueCollection {
public:
    DDQueueCollection();
    void Add(const MovieResource &);
    void Add(const MuzzleFlash *);
    void Add(const NiPointer<BSCloneReserver> &);
    void Add(const NiPointer<QueuedFile> &);
    void Add(const NiPointer<BSTempEffect> &);
    void Add(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &);
    void Add(const NiPointer<NiAVObject> &);
    void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    void Add(TESBoundObject *);
    void Add(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &);
    bool PumpAllQueues();
    void DeleteAll();
    void DeleteAllTempEffects();
    bool HasItemsToDelete() const;
    void PostCleanupAllQueues();
    void EnableDeferredDelete(bool);
    void SendQueueUpdates();
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
private:
    virtual bool IsDeletingDefferred() const;
    bool bDefferedDeleteEnabled;
};

}  // namespace
