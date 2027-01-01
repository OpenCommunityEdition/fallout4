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
    enum { iProcessQueueSize = 2048 };

protected:
    virtual bool ProcessItemImpl(const ItemType &aItem, ItemType &arProcessedItem) const = 0;

public:
    bool Push(const ItemType &aItem);
    ProcessResult ProcessNow(const ItemType &aItem, ItemType &arProcessedItem) const;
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

    QueueWithOverflow<ItemType, iProcessQueueSize> ItemQueue;
};

struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_HAVOK_BEHAVIOR };

    static const char *QName();
};

struct BaseObjectQueuePolicy {
    typedef TESBoundObject *ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct ReferenceQueuePolicy {
    typedef BSPointerHandle<TESObjectREFR> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct Actor3DQueuePolicy {
    typedef NiPointer<NiAVObject> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct BipedAnimQueuePolicy {
    typedef BSTSmartPointer<BipedAnim> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct TempEffectQueuePolicy {
    typedef NiPointer<BSTempEffect> ItemType;
    enum { iQueueSize = 16, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct QueuedFileQueuePolicy {
    typedef NiPointer<QueuedFile> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct CloneReserverQueuePolicy {
    typedef NiPointer<BSCloneReserver> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct MuzzleFlashQueuePolicy {
    typedef const MuzzleFlash *ItemType;
    enum { iQueueSize = 32, iMemContext = MC_GAME_SYSTEM };

    static const char *QName();
};

struct MovieResourceQueuePolicy {
    typedef MovieResource ItemType;
    enum { iQueueSize = 4, iMemContext = MC_UI_MOVIE };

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

protected:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType &aItem, typename QueuePolicy::ItemType &arProcessedItem) const;

private:
    ReferenceHandleProcessPolicy<QueuePolicy> &operator=(const ReferenceHandleProcessPolicy<QueuePolicy> &);
};

template <class QueuePolicy>
class TempEffectProcessPolicy : public ProcessQueuePolicyBase<QueuePolicy> {
    TempEffectProcessPolicy(const TempEffectProcessPolicy<QueuePolicy> &);

public:
    TempEffectProcessPolicy();

protected:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType &aItem, typename QueuePolicy::ItemType &arProcessedItem) const;

private:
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

typedef CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> AnimationQueue;
typedef CleanupQueue<BaseObjectQueuePolicy, FormPointerCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> BaseObjectQueue;
typedef CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy, ReferenceHandleProcessPolicy, QueuePostCleanupPolicy> ReferenceQueue;
typedef CleanupQueue<Actor3DQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> Actor3DQueue;
typedef CleanupQueue<BipedAnimQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> BipedAnimQueue;
typedef CleanupQueue<TempEffectQueuePolicy, DoNothingCleanupPolicy, TempEffectProcessPolicy, DoNothingPostCleanupPolicy> TempEffectQueue;
typedef CleanupQueue<QueuedFileQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> QueuedFileQueue;
typedef CleanupQueue<CloneReserverQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> CloneReserverQueue;
typedef CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> MuzzleFlashQueue;
typedef CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy, QueuePostCleanupPolicy> MovieResourceQueue;

class DDQueueCollection : public BSTSingletonSDM<DDQueueCollection, BSTSingletonSDMOpStaticBuffer>,
        public BSTEventSink<PositionPlayerEvent>, public BSTEventSource<DeferredDeleter::QueueStatusEvent>, private IDDQueueCollection {
public:
    using BSTSingletonSDM<DDQueueCollection, ::BSTSingletonSDMOpStaticBuffer>::QInstance;

    DDQueueCollection();
    void Add(const MovieResource &);
    void Add(const MuzzleFlash *);
    void Add(const NiPointer<BSCloneReserver> &);
    void Add(const NiPointer<QueuedFile> &);
    void Add(const NiPointer<BSTempEffect> &);
    void Add(const BSTSmartPointer<BipedAnim> &);
    void Add(const NiPointer<NiAVObject> &);
    void Add(const BSPointerHandle<TESObjectREFR> &);
    void Add(TESBoundObject *);
    void Add(const BSTSmartPointer<BSAnimationGraphManager> &);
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
