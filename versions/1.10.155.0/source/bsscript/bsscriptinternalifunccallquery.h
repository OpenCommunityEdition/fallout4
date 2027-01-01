#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T> class BSScrapArray;

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class ObjectTypeInfo;
class Variable;
}

namespace BSScript {
namespace Internal {
class IFuncCallQuery;
}}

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
    virtual ~IFuncCallQuery() {  }
    virtual bool GetFunctionCallInfo(CallType &, BSTSmartPointer<ObjectTypeInfo> &, BSFixedString &, Variable &,
                                     BSScrapArray<Variable> &) const = 0;
    void PreSave(IVMSaveLoadInterface &arkSaveLoadInterface) const;
    bool WriteQuery(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;
    static bool ReadQuery(const BSStorage &akStorage, const IVMSaveLoadInterface &akSaveLoadInterface, IVirtualMachine &arkVM,
                          bool &arbDataValid, BSTSmartPointer<IFuncCallQuery> &arkNewQuery);
};

class RawFuncCallQuery : public IFuncCallQuery {
public:
    RawFuncCallQuery(IFuncCallQuery::CallType aeCallType, const BSTSmartPointer<ObjectTypeInfo> &akObjType, const BSFixedString &asName,
                     const Variable &akSelf, const BSScrapArray<Variable> &akArgs)
        : eCallType(aeCallType), pObjType(akObjType), sName(asName), kSelf(akSelf), kArgs(akArgs) {}
    virtual bool GetFunctionCallInfo(IFuncCallQuery::CallType &areCallType, BSTSmartPointer<ObjectTypeInfo> &arkObjectType,
                                     BSFixedString &arsName, Variable &arkSelf, BSScrapArray<Variable> &arkArguments) const {
        areCallType = eCallType;
        arkObjectType = pObjType;
        arsName = sName;
        arkSelf = kSelf;
        kArgs.CopyTo(arkArguments);
        return true;
    }
private:
    IFuncCallQuery::CallType eCallType;
    BSTSmartPointer<ObjectTypeInfo> pObjType;
    BSFixedString sName;
    Variable kSelf;
    BSTArray<Variable> kArgs;
};

}  // namespace Internal

}  // namespace BSScript
