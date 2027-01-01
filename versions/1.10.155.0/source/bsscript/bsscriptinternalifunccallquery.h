#pragma once
#include "bscore/bstarray.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class ObjectTypeInfo; class Variable; }
namespace BSScript { namespace Internal { class IFuncCallQuery; }}

namespace BSScript {

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    enum CallType {
        METHOD,
        STATIC,
        PROP_GET,
        PROP_SET,
        TYPE_MAX,
    };
    virtual ~IFuncCallQuery();
    virtual bool GetFunctionCallInfo(BSScript::Internal::IFuncCallQuery::CallType &, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, BSFixedString &, BSScript::Variable &, BSScrapArray<BSScript::Variable> &) const = 0;
    void PreSave(BSScript::IVMSaveLoadInterface & arkSaveLoadInterface) const;
    bool WriteQuery(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface) const;
    static bool ReadQuery(const BSStorage & akStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, bool & arbDataValid, BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> & arkNewQuery);
};

class RawFuncCallQuery : public BSScript::Internal::IFuncCallQuery {
public:
    RawFuncCallQuery(BSScript::Internal::IFuncCallQuery::CallType aeCallType, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & akObjType, const BSFixedString & asName, const BSScript::Variable & akSelf, const BSScrapArray<BSScript::Variable> & akArgs);
    virtual bool GetFunctionCallInfo(BSScript::Internal::IFuncCallQuery::CallType & areCallType, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arkObjectType, BSFixedString & arsName, BSScript::Variable & arkSelf, BSScrapArray<BSScript::Variable> & arkArguments) const;
private:
    BSScript::Internal::IFuncCallQuery::CallType eCallType;  // 0x10
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pObjType;  // 0x18
    BSFixedString sName;  // 0x20
    BSScript::Variable kSelf;  // 0x28
    BSTArray<BSScript::Variable, BSTArrayHeapAllocator> kArgs;  // 0x38
};

}  // namespace Internal

}  // namespace BSScript
