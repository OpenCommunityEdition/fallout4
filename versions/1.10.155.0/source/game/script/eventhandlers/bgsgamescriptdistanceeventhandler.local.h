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
    DistanceEventData(const GameScript::Internal::DistanceEventData &);
public:
    DistanceEventData(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, GameScript::Internal::DistanceEventData::EventType aeEventType, float afDistance);
    bool Update(const BSScript::IObjectHandlePolicy & aHandlePolicy, const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,TESObjectREFR *,TESObjectREFR *,float,enum GameScript::Internal::DistanceEventData::EventType)> & aSendEventFunctor) const;
    void ChangeDistance(float afNewDistance);
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apOtherObj, unsigned __int64 ahOtherObj1, unsigned __int64 ahOtherObj2, GameScript::Internal::DistanceEventData::EventType aeOtherEventType) const;
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apOtherObj, unsigned __int64 ahOtherObj1, unsigned __int64 ahOtherObj2) const;
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apOtherObj) const;
    bool Save(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter) const;
    static bool LoadAndCreate(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSScript::IVirtualMachine & arVM, BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> & arNewData);
    bool UsesObject(const unsigned __int64 aObject) const;
    void HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject);
    void ConvertToLogMessage(const BSScript::IObjectHandlePolicy & aHandlePolicy, BSFixedString & arsMessage) const;
    void DumpToLogIfMatches(const char * apLinePrefix, const unsigned __int64 aObject, const BSFixedString & aScriptName, const BSScript::IVirtualMachine & aVM) const;
private:
    GameScript::Internal::DistanceEventData & operator=(const GameScript::Internal::DistanceEventData &);
    static bool GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy & aHandlePolicy, TESObjectREFR *& arpReference);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;  // 0x8
    unsigned __int64 hObj1;  // 0x10
    unsigned __int64 hObj2;  // 0x18
    float fDistanceSq;  // 0x20
    GameScript::Internal::DistanceEventData::EventType eEventType;  // 0x24
};

}  // namespace Internal

}  // namespace GameScript
