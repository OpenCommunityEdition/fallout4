#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, class U> struct BSTTuple;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
struct IHandleReaderWriter;
}

namespace GameScript {
namespace Internal {
class StatsEventList;
}}

namespace GameScript {

namespace Internal {

class StatsEventList : public BSIntrusiveRefCounted {
public:
    typedef BSTTuple<BSTSmartPointer<BSScript::Object>, int> RegisteredObject;
private:
    StatsEventList(const StatsEventList &);
public:
    StatsEventList() {}
    void Register(const BSTSmartPointer<BSScript::Object> &aspObject, int aThreshold);
    void Unregister(const BSTSmartPointer<BSScript::Object> &aspObject);
    void DispatchEvents(const BSFixedString &aStat, int aValue, BSScript::IVirtualMachine &arVM);
    bool QEmpty() const;
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char *apLinePrefix, const char *apEvent, const unsigned __int64 aObject,
                                   const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    StatsEventList &operator=(const StatsEventList &);
    BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object>, int>> Objects;
};

}  // namespace Internal

}  // namespace GameScript
