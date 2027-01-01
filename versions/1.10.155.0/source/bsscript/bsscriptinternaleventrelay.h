#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IStackCallbackFunctor; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace BSScript { namespace Internal { class EventRelay; }}

namespace BSScript {

namespace Internal {

class EventRelay : public BSIntrusiveRefCounted {
public:
    class TargetList : public BSIntrusiveRefCounted {
    public:
        BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> kTargets;  // 0x8
    };
    class RemoveObjectFunctor {
        RemoveObjectFunctor(const BSScript::Internal::EventRelay::RemoveObjectFunctor & apTargetObj);
    public:
        RemoveObjectFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
        BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, BSTSmartPointerIntrusiveRefCount> &, bool &);
    private:
        BSScript::Internal::EventRelay::RemoveObjectFunctor & operator=(const BSScript::Internal::EventRelay::RemoveObjectFunctor &);
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pTargetObj;  // 0x0
    };
    class PreSaveRelayFunctor {
        PreSaveRelayFunctor(const BSScript::Internal::EventRelay::PreSaveRelayFunctor & arkSaveLoadInterface);
    public:
        PreSaveRelayFunctor(BSScript::IVMSaveLoadInterface & arkSaveLoadInterface);
        BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, BSTSmartPointerIntrusiveRefCount> &);
    private:
        BSScript::Internal::EventRelay::PreSaveRelayFunctor & operator=(const BSScript::Internal::EventRelay::PreSaveRelayFunctor &);
        BSScript::IVMSaveLoadInterface & rkSaveLoadInterface;  // 0x0
    };
    class SaveRelayFunctor {
        SaveRelayFunctor(const BSScript::Internal::EventRelay::SaveRelayFunctor &);
    public:
        SaveRelayFunctor(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface);
        bool QSuccess() const;
        BSContainer::ForEachResult operator()(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, BSTSmartPointerIntrusiveRefCount> & apTargetList);
    private:
        BSScript::Internal::EventRelay::SaveRelayFunctor & operator=(const BSScript::Internal::EventRelay::SaveRelayFunctor &);
        BSStorage & rkStorage;  // 0x0
        const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
        bool bSuccess;  // 0x10
    };
    typedef BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, BSTSmartPointerIntrusiveRefCount> TargetListSmartPtr;
private:
    EventRelay(const BSScript::Internal::EventRelay &);
public:
    EventRelay();
    void AddRelay(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    void RemoveRelay(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    void RemoveAllRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    bool QHasRelays() const;
    void RelayEvent(unsigned __int64 aEventSource, const BSFixedString & aEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, BSScript::IVirtualMachine & arVM, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & apFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback) const;
    void PreSave(BSScript::IVMSaveLoadInterface & arkSaveLoadInterface) const;
    bool Save(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface) const;
    static bool Load(const BSStorage & akStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, bool & arbDataValid, BSTSmartPointer<BSScript::Internal::EventRelay, BSTSmartPointerIntrusiveRefCount> & arkNewRelay);
    void DumpEventsSentToObj(const char * aLinePrefix, unsigned __int64 aSourceObject, unsigned __int64 aTargetObject, const BSFixedString & aScriptName, const BSScript::IVirtualMachine & arVM);
private:
    BSScript::Internal::EventRelay & operator=(const BSScript::Internal::EventRelay &);
    BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::Internal::EventRelay::TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;  // 0x8
};

}  // namespace Internal

}  // namespace BSScript
