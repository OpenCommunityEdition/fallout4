#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IStackCallbackFunctor; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class Variable; }
namespace BSScript { namespace Internal { class EventRelay; }}

namespace BSScript {

namespace Internal {

class EventRelay : public BSIntrusiveRefCounted {
public:
    class TargetList : public BSIntrusiveRefCounted {
    public:
        BSTSet<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> kTargets;
    };
    class RemoveObjectFunctor {
        RemoveObjectFunctor(const RemoveObjectFunctor &apTargetObj);
    public:
        RemoveObjectFunctor(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj) : pTargetObj(apTargetObj) {}
        BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &, bool &);
    private:
        RemoveObjectFunctor &operator=(const RemoveObjectFunctor &);
        BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> pTargetObj;
    };
    class PreSaveRelayFunctor {
        PreSaveRelayFunctor(const PreSaveRelayFunctor &arkSaveLoadInterface);
    public:
        PreSaveRelayFunctor(IVMSaveLoadInterface &arkSaveLoadInterface) : rkSaveLoadInterface(arkSaveLoadInterface) {}
        BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &);
    private:
        PreSaveRelayFunctor &operator=(const PreSaveRelayFunctor &);
        IVMSaveLoadInterface &rkSaveLoadInterface;
    };
    class SaveRelayFunctor {
        SaveRelayFunctor(const SaveRelayFunctor &);
    public:
        SaveRelayFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) {
                        : rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}
        }
        bool QSuccess() const { return bSuccess; }
        BSContainer::ForEachResult operator()(const BSFixedString &asEventName, const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &apTargetList);
    private:
        SaveRelayFunctor &operator=(const SaveRelayFunctor &);
        BSStorage &rkStorage;
        const IVMSaveLoadInterface &kSaveLoadInterface;
        bool bSuccess;
    };
    typedef BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> TargetListSmartPtr;
private:
    EventRelay(const EventRelay &);
public:
    EventRelay() {  }
    void AddRelay(const BSFixedString &asEventName, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apDestObj);
    void RemoveRelay(const BSFixedString &asEventName, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apDestObj);
    void RemoveAllRelays(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apDestObj);
    bool QHasRelays() const { return kEvents.QSize() > 0; }
    void RelayEvent(unsigned __int64 aEventSource, const BSFixedString &aEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable> &)> &aArguments, IVirtualMachine &arVM, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object,BSTSmartPointerIntrusiveRefCount> const &)> &apFilter, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &aspCallback) const;
    void PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const;
    bool Save(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;
    static bool Load(const BSStorage &akStorage, const IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM, bool &arbDataValid, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> &arkNewRelay);
    void DumpEventsSentToObj(const char *aLinePrefix, unsigned __int64 aSourceObject, unsigned __int64 aTargetObject, const BSFixedString &aScriptName, const IVirtualMachine &arVM);
private:
    EventRelay &operator=(const EventRelay &);
    BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
};

}  // namespace Internal

}  // namespace BSScript
