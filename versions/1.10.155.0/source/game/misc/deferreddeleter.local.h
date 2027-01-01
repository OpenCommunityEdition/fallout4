#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/ideferreddeleter.h"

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

namespace `anonymous-namespace' {

template <class T>
class ProcessQueuePolicyBase {
    // TODO ProcessItemImpl: bool ProcessItemImpl(const DEPENDENT &, DEPENDENT &)
    // TODO Push: bool Push(const DEPENDENT &)
    // TODO ProcessNow: ProcessResult ProcessNow(const DEPENDENT &, DEPENDENT &)
    // TODO PopProcessedItem: ProcessResult PopProcessedItem(DEPENDENT &)
public:
    bool HasItems() const;
    unsigned int ItemCount() const;
    unsigned int QueueSize() const;
private:
    ProcessQueuePolicyBase(const `anonymous-namespace'::ProcessQueuePolicyBase<T> &);
protected:
    ProcessQueuePolicyBase();
    ~ProcessQueuePolicyBase();
private:
    `anonymous-namespace'::ProcessQueuePolicyBase<T> & operator=(const `anonymous-namespace'::ProcessQueuePolicyBase<T> &);
    // TODO ItemQueue: its type differs between instantiations, such as ?
};

struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ItemType;
    static const char * QName();
};

struct BaseObjectQueuePolicy {
    typedef TESBoundObject * ItemType;
    static const char * QName();
};

struct ReferenceQueuePolicy {
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ItemType;
    static const char * QName();
};

struct Actor3DQueuePolicy {
    typedef NiPointer<NiAVObject> ItemType;
    static const char * QName();
};

struct BipedAnimQueuePolicy {
    typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> ItemType;
    static const char * QName();
};

struct TempEffectQueuePolicy {
    typedef NiPointer<BSTempEffect> ItemType;
    static const char * QName();
};

struct QueuedFileQueuePolicy {
    typedef NiPointer<QueuedFile> ItemType;
    static const char * QName();
};

struct CloneReserverQueuePolicy {
    typedef NiPointer<BSCloneReserver> ItemType;
    static const char * QName();
};

struct MuzzleFlashQueuePolicy {
    typedef const MuzzleFlash * ItemType;
    static const char * QName();
};

struct MovieResourceQueuePolicy {
    typedef MovieResource ItemType;
    static const char * QName();
};

template <class T>
class PointerCleanupPolicy {
    // TODO CleanupItem: DEPENDENT CleanupItem(const MuzzleFlash * const &)
};

template <class T>
class FormPointerCleanupPolicy {
    // TODO CleanupItem: DEPENDENT CleanupItem(TESBoundObject * const &)
};

template <class T>
class ReferenceHandleCleanupPolicy {
    // TODO CleanupItem: DEPENDENT CleanupItem(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<DEPENDENT, DEPENDENT> > &)
};

template <class T>
class MovieResourceCleanupPolicy {
    // TODO CleanupItem: DEPENDENT CleanupItem(const MovieResource &)
};

template <class T>
class ReferenceHandleProcessPolicy : public `anonymous-namespace'::ProcessQueuePolicyBase<T> {
    // TODO ReferenceHandleProcessPolicy: DEPENDENT ReferenceHandleProcessPolicy(const `anonymous-namespace'::ReferenceHandleProcessPolicy<T> &)
    // TODO ReferenceHandleProcessPolicy: DEPENDENT ReferenceHandleProcessPolicy()
    // TODO ProcessItemImpl: DEPENDENT ProcessItemImpl(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<DEPENDENT, DEPENDENT> > &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<DEPENDENT, DEPENDENT> > &)
    `anonymous-namespace'::ReferenceHandleProcessPolicy<T> & operator=(const `anonymous-namespace'::ReferenceHandleProcessPolicy<T> &);
};

template <class T>
class TempEffectProcessPolicy : public `anonymous-namespace'::ProcessQueuePolicyBase<T> {
    // TODO TempEffectProcessPolicy: DEPENDENT TempEffectProcessPolicy(const `anonymous-namespace'::TempEffectProcessPolicy<T> &)
    // TODO TempEffectProcessPolicy: DEPENDENT TempEffectProcessPolicy()
    // TODO ProcessItemImpl: DEPENDENT ProcessItemImpl(const NiPointer<BSTempEffect> &, NiPointer<BSTempEffect> &)
    `anonymous-namespace'::TempEffectProcessPolicy<T> & operator=(const `anonymous-namespace'::TempEffectProcessPolicy<T> &);
};

template <class T>
class QueuePostCleanupPolicy {
    QueuePostCleanupPolicy(const `anonymous-namespace'::QueuePostCleanupPolicy<T> &);
public:
    QueuePostCleanupPolicy();
    // TODO Push: bool Push(const DEPENDENT &)
    // TODO Pop: bool Pop(DEPENDENT &)
private:
    `anonymous-namespace'::QueuePostCleanupPolicy<T> & operator=(const `anonymous-namespace'::QueuePostCleanupPolicy<T> &);
    // TODO ItemQueue: its type differs between instantiations, such as ?
};

class DDQueueCollection : public BSTSingletonSDM<DDQueueCollection, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<PositionPlayerEvent>, public BSTEventSource<DeferredDeleter::QueueStatusEvent>, private IDDQueueCollection {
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
    bool bDefferedDeleteEnabled;  // 0x88
};

}  // namespace `anonymous-namespace'
