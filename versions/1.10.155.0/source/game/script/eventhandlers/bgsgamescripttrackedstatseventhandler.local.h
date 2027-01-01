#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { namespace Internal { class StatsEventList; }}

namespace GameScript {

namespace Internal {

class StatsEventList : public BSIntrusiveRefCounted {
public:
    typedef BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int> RegisteredObject;
private:
    StatsEventList(const GameScript::Internal::StatsEventList &);
public:
    StatsEventList();
    void Register(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, int aThreshold);
    void Unregister(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    void DispatchEvents(const BSFixedString & aStat, int aValue, BSScript::IVirtualMachine & arVM);
    bool QEmpty() const;
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char * apLinePrefix, const char * apEvent, const unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::StatsEventList & operator=(const GameScript::Internal::StatsEventList &);
    BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator> Objects;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
