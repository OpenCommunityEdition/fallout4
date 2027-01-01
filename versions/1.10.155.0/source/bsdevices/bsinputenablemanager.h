#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/usereventdefines.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSInputEnableLayer;
class BSInputEnableManager;
class BSStorage;
class BSTArrayHeapAllocator;
class InputEnableLayerDestroyedEvent;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSink;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class UserEventEnabledEvent {
    UserEventEnabledEvent(const UserEventEnabledEvent &);
public:
    UserEventEnabledEvent(int aiEventFlag, int aiOldEventFlag, UserEvents::SENDER_ID aeSenderID) :
        iNewUserEventFlag(aiEventFlag),
        iOldUserEventFlag(aiOldEventFlag),
        eSenderID(aeSenderID) {
    }
    int QUserEventFlag() const { return iNewUserEventFlag; }
    int QOldUserEventFlag() const { return iOldUserEventFlag; }
    UserEvents::SENDER_ID QSenderID() const { return eSenderID; }
private:
    UserEventEnabledEvent & operator=(const UserEventEnabledEvent &);
    int iNewUserEventFlag;  // 0x0
    int iOldUserEventFlag;  // 0x4
    UserEvents::SENDER_ID eSenderID;  // 0x8
};

class OtherEventEnabledEvent {
    OtherEventEnabledEvent(const OtherEventEnabledEvent &);
public:
    OtherEventEnabledEvent(int aiEventFlag, int aiOldEventFlag, UserEvents::SENDER_ID aeSenderID) :
        iNewOtherEventFlag(aiEventFlag),
        iOldOtherEventFlag(aiOldEventFlag),
        eSenderID(aeSenderID) {
    }
    int QOtherEventFlag() const { return iNewOtherEventFlag; }
    int QOldOtherEventFlag() const { return iOldOtherEventFlag; }
    UserEvents::SENDER_ID QSenderID() const;
private:
    OtherEventEnabledEvent & operator=(const OtherEventEnabledEvent &);
    int iNewOtherEventFlag;  // 0x0
    int iOldOtherEventFlag;  // 0x4
    UserEvents::SENDER_ID eSenderID;  // 0x8
};

class InputEnableLayerDestroyedEvent {
    InputEnableLayerDestroyedEvent(const InputEnableLayerDestroyedEvent & auiLayerID);
public:
    InputEnableLayerDestroyedEvent(unsigned int auiLayerID) : uiLayerID(auiLayerID) {}
    unsigned int QLayerID() const { return uiLayerID; }
private:
    InputEnableLayerDestroyedEvent & operator=(const InputEnableLayerDestroyedEvent &);
    unsigned int uiLayerID;  // 0x0
};

namespace OtherInputEvents {

enum OTHER_EVENT_FLAG {
    OEF_JOURNAL_TABS = 1,
    OEF_ACTIVATION,
    OEF_FAST_TRAVEL = 4,
    OEF_POV_CHANGE = 8,
    OEF_VATS = 16,
    OEF_FAVORITES = 32,
    OEF_PIPBOY_LIGHT = 64,
    OEF_Z_KEY = 128,
    OEF_RUNNING = 256,
    OEF_CURSOR = 512,
    OEF_SPRINTING = 0x400,
    OEF_ALL = -1,
};

}  // namespace OtherInputEvents

class BSInputEnableManager : public BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>, private BSTEventSource<UserEventEnabledEvent>, private BSTEventSource<OtherEventEnabledEvent>, private BSTEventSource<InputEnableLayerDestroyedEvent> {
    friend class BSInputEnableLayer;

public:
    class IDebugNameFunctor {
    public:
        virtual void operator()(BSFixedString &) const = 0;
    private:
        IDebugNameFunctor(const BSInputEnableManager::IDebugNameFunctor &);
    protected:
        IDebugNameFunctor() {}
    private:
        BSInputEnableManager::IDebugNameFunctor & operator=(const BSInputEnableManager::IDebugNameFunctor &);
    };

    template <class FunctorType>
    class DebugNameFunctor : public IDebugNameFunctor {
    public:
        DebugNameFunctor(const FunctorType &aFunctor) : rFunctor(aFunctor) {}
        virtual ~DebugNameFunctor() {}
        virtual void operator()(BSFixedString &arsDebugName) const { rFunctor(arsDebugName); }

    private:
        const FunctorType &rFunctor;
    };

    struct ActiveDisableLayerInfo {
        ActiveDisableLayerInfo(unsigned int auiLayerID, const BSFixedString & asDebugName, unsigned int auiUserEventDisables, unsigned int auiOtherEventDisables);
        unsigned int uiLayerID;  // 0x0
        BSFixedString sDebugName;  // 0x8
        unsigned int uiUserEventFlags;  // 0x10
        unsigned int uiOtherEventFlags;  // 0x14
    };
    class EnableLayer {
        EnableLayer(const BSInputEnableManager::EnableLayer &);
    public:
        EnableLayer() : uiInputUserEvents(0), uiOtherInputEvents(0) {}
        unsigned int QInputUserEventFlags() const { return uiInputUserEvents; }
        unsigned int QOtherInputEventFlags() const { return uiOtherInputEvents; }
        void Reset() {
            uiInputUserEvents = 0xFFFFFFFF;
            uiOtherInputEvents = 0xFFFFFFFF;
        }
        void MergeWithFlags(unsigned int & aruiUserFlags, unsigned int & aruiOtherFlags) const {
            aruiUserFlags &= uiInputUserEvents;
            aruiOtherFlags &= uiOtherInputEvents;
        }
        void SetUserFlag(unsigned int auiFlags, bool abSet) {
            if (abSet)
                uiInputUserEvents |= auiFlags;
            else
                uiInputUserEvents &= ~auiFlags;
        }
        bool UserFlagsSet(unsigned int auiUserEventFlags) const { return (uiInputUserEvents & auiUserEventFlags) == auiUserEventFlags; }
        void SetOtherFlag(unsigned int auiFlags, bool abSet) {
            if (abSet)
                uiOtherInputEvents |= auiFlags;
            else
                uiOtherInputEvents &= ~auiFlags;
        }
        bool OtherFlagsSet(unsigned int auiOtherEventFlags) const {
            return (uiOtherInputEvents & auiOtherEventFlags) == auiOtherEventFlags;
        }
        bool Save(BSStorage & arkSaveBuffer) const;
        bool Load(const BSStorage & akLoadBuffer);
    private:
        BSInputEnableManager::EnableLayer & operator=(const BSInputEnableManager::EnableLayer &);
        unsigned int uiInputUserEvents;  // 0x0
        unsigned int uiOtherInputEvents;  // 0x4
    };
private:
    BSInputEnableManager(const BSInputEnableManager & abEnableDebugNames);
public:
    BSInputEnableManager(bool abEnableDebugNames);
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> * apSink);
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> * apSink);
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> * apSink);
    void UnregisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent> * apSink);
    void RegisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> * apSink);
    void UnregisterForLayerDestroyed(BSTEventSink<InputEnableLayerDestroyedEvent> * apSink);
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> & arpNewLayer, const char * asDebugName);

    // The functor makes the name, and is only called when the layers have names.
    template <class FunctorType>
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> &arpNewLayer, const FunctorType &aFunctor) {
        return AllocateNewLayerImpl(arpNewLayer, DebugNameFunctor<FunctorType>(aFunctor));
    }

    bool IsLayerInUse(unsigned int auiLayerID);
    bool GetLayer(unsigned int auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> & arpLayer);
    bool GetLayerFromIDAlways(unsigned int auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> & arpNewLayer);
private:
    bool UserEventEnabled(unsigned int auiLayer, unsigned int auiUserEventFlags) const;
public:
    bool UserEventEnabled(unsigned int auiUserEventFlags) const;
private:
    bool OtherEventEnabled(unsigned int auiLayer, unsigned int auiOtherEventFlags) const;
public:
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
    void ForceUserEventEnabled(unsigned int auiUserEventFlags, bool abEnable);
    void ForceOtherEventEnabled(unsigned int auiOtherEventFlags, bool abEnable);
    void ClearForcedState();
    void StartSaveLoad();
    void EndSaveLoad();
    bool SaveGame(BSStorage & arkSaveBuffer) const;
    bool LoadGame(const BSStorage & akLoadBuffer);
    void Revert();
    void GetAllActiveDisables(BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32> & arkActiveDisables, unsigned int & aruiForceEnabledUserFlags, unsigned int & aruiForceEnabledOtherFlags) const;
    static void UserEventFlagsToStrings(unsigned int auiUserEventFlags, bool abFlagsAreForceEnable, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arsFlagsAsStrings);
    static void OtherEventFlagsToStrings(unsigned int auiUserEventFlags, bool abFlagsAreForceEnable, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arsFlagsAsStrings);
private:
    BSInputEnableManager & operator=(const BSInputEnableManager &);
    void LayerFreed(unsigned int auiLayer);
    void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID);
    void EnableOtherEvent(unsigned int auiLayer, unsigned int auiOtherEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID);
    void ResetLayer(unsigned int auiLayer);
    void GetLayerDebugName(unsigned int auiLayerID, BSFixedString & arsDebugName) const;
    bool AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> & arpNewLayer, const BSInputEnableManager::IDebugNameFunctor & arDebugNameFunctor);
    void UpdateCachedResults();
    mutable BSSpinLock kCacheLock;  // 0x110
    unsigned int uiCachedInputUserEventsFlags;  // 0x118
    unsigned int uiCachedOtherInputEventsFlags;  // 0x11c
    unsigned int uiForceEnableInputUserEventsFlags;  // 0x120
    unsigned int uiForceOtherInputEventsFlags;  // 0x124
    mutable BSSpinLock kLayerLock;  // 0x128
    BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator> kLayers;  // 0x130
    BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLayerWrappers;  // 0x148
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kDebugNames;  // 0x160
    bool IsCurrentlyInSaveLoad;  // 0x178
};

class BSInputEnableLayer {
public:
    unsigned int QLayerID() const { return uiLayerID; }
    bool UserEventEnabled(unsigned int auiUserEventFlags) const {
        return BSInputEnableManager::QInstance().UserEventEnabled(uiLayerID, auiUserEventFlags);
    }
    void EnableUserEvent(unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID) const {
        BSInputEnableManager::QInstance().EnableUserEvent(uiLayerID, auiUserEventFlags, abEnable, aeSenderID);
    }
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const {
        bool bOtherEventEnabled = BSInputEnableManager::QInstance().OtherEventEnabled(uiLayerID, auiOtherEventFlags);
        return bOtherEventEnabled;
    }
    void EnableOtherEvent(unsigned int auiOtherEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID) {
        BSInputEnableManager::QInstance().EnableOtherEvent(uiLayerID, auiOtherEventFlags, abEnable, aeSenderID);
    }
    void GetDebugName(BSFixedString & arsDebugName) const { BSInputEnableManager::QInstance().GetLayerDebugName(uiLayerID, arsDebugName); }
    void Reset() const { BSInputEnableManager::QInstance().ResetLayer(uiLayerID); }
    void IncRef() { BSAtomicIncrement(uiRefCount); }
    unsigned int DecRef();
    bool QInUse() const { return uiRefCount > 1; }
private:
    BSInputEnableLayer(const BSInputEnableLayer & auiLayerID);
protected:
    BSInputEnableLayer(unsigned int auiLayerID) : uiLayerID(auiLayerID), uiRefCount(0) {}
private:
    BSInputEnableLayer & operator=(const BSInputEnableLayer &);
public:
    static const unsigned int uiInvalidLayerIDC;
private:
    unsigned int uiLayerID;  // 0x0
    unsigned int uiRefCount;  // 0x4
};
