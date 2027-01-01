#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class BGSRefAlias;
class BSStorage;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IObjectHandlePolicy; }
namespace GameScript { class SortBySaveIDFunctor; struct SuspendedScript; template <class T> class DispatchAndClean; }

namespace GameScript {

struct SuspendedScript {
    SuspendedScript(const GameScript::SuspendedScript & akOther);
    SuspendedScript(unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    SuspendedScript();
    GameScript::SuspendedScript & operator=(const GameScript::SuspendedScript &);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
    unsigned int uiStackID;  // 0x0
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x8
};

class SortBySaveIDFunctor {
    SortBySaveIDFunctor(const GameScript::SortBySaveIDFunctor & aSaveLoadInterface);
public:
    SortBySaveIDFunctor(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface);
    int operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj1, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObj2) const;
private:
    GameScript::SortBySaveIDFunctor & operator=(const GameScript::SortBySaveIDFunctor &);
    const BSScript::IVMSaveLoadInterface & SaveLoadInterface;  // 0x0
};

template <class T>
class DispatchAndClean : public TESObjectREFRDef::IAliasFunctor {
    DispatchAndClean(const GameScript::DispatchAndClean<T> &);
public:
    virtual ~DispatchAndClean();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias & arRefAlias);
private:
    GameScript::DispatchAndClean<T> & operator=(const GameScript::DispatchAndClean<T> &);
    // TODO Functor: its type differs between instantiations, such as ?
    const BSScript::IObjectHandlePolicy & HandlePolicy;
    BSTHashMap<unsigned __int64, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & rMap;
};

}  // namespace GameScript
