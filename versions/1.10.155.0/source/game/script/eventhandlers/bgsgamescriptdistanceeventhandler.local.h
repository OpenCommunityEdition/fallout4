#pragma once
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class TESObjectREFR;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; struct IObjectHandlePolicy; }
namespace GameScript { namespace Internal { class DistanceEventData; }}

namespace GameScript {

namespace Internal {

class DistanceEventData : public BSIntrusiveRefCounted {
public:
    enum EventType {
        TYPE_LESS_THAN,
        TYPE_GREATER_THAN,
        TYPE_COUNT,
    };
private:
    DistanceEventData();
    DistanceEventData(const DistanceEventData &);
public:
    DistanceEventData(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, EventType aeEventType, float afDistance);
    bool Update(const BSScript::IObjectHandlePolicy &aHandlePolicy, const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum EventType)> &aSendEventFunctor) const;
    void ChangeDistance(float afNewDistance);
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apOtherObj, unsigned __int64 ahOtherObj1, unsigned __int64 ahOtherObj2, EventType aeOtherEventType) const;
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apOtherObj, unsigned __int64 ahOtherObj1, unsigned __int64 ahOtherObj2) const;
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apOtherObj) const;
    bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter) const;
    static bool LoadAndCreate(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSScript::IVirtualMachine &arVM, BSTSmartPointer<DistanceEventData, BSTSmartPointerIntrusiveRefCount> &arNewData);
    bool UsesObject(const unsigned __int64 aObject) const;
    void HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject);
    void ConvertToLogMessage(const BSScript::IObjectHandlePolicy &aHandlePolicy, BSFixedString &arsMessage) const;
    void DumpToLogIfMatches(const char *apLinePrefix, const unsigned __int64 aObject, const BSFixedString &aScriptName, const BSScript::IVirtualMachine &aVM) const;
private:
    DistanceEventData &operator=(const DistanceEventData &);
    static bool GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy &aHandlePolicy, TESObjectREFR *& arpReference);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    EventType eEventType;
};

}  // namespace Internal

}  // namespace GameScript
