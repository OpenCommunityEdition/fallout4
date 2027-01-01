#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptiobjectprocessor.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IFunction; class ITypeLinkedCallback; class IVirtualMachine; class LinkerProcessor; class ObjectTypeInfo; class PropertyGroupInfo; class PropertyTypeInfo; class StructTypeInfo; class TypeInfo; class Variable; struct ILoader; }
namespace BSScript { namespace ByteCode { class Argument; }}
namespace BSScript { namespace Internal { struct LinkedType; }}
namespace BSScript { namespace UnlinkedTypes { class Function; struct Object; }}

namespace BSScript {

namespace Internal {

struct LinkedType {
    struct VariableInfo {
        unsigned int uiFlags;
        TypeInfo Type;
    };
    LinkedType() : uiUserFlags(0), bValid(false), bConst(false) {}
    ~LinkedType();
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    BSTScrapHashMap<BSFixedString, unsigned char> UserFlagCrossRef;
    BSFixedString sDocString;
    BSTScrapHashMap<BSFixedString, TypeInfo> VariablesTypes;
    BSTScrapHashMap<BSFixedString, unsigned int> VariablesFlags;
    BSTScrapHashMap<BSFixedString, bool> VariableConst;
    BSTScrapHashMap<BSFixedString, unsigned int> VariableOrder;
    BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > StaticFunctions;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > EmptyState;
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > *> States;
    BSScrapArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> > PropertyGroupsA;
    BSFixedString sInitialState;
    BSTScrapHashMap<BSFixedString, Variable> InitialValues;
    unsigned int uiUserFlags;
    bool bValid;
    bool bConst;
};

}  // namespace Internal

class LinkerProcessor : public IObjectProcessor {
protected:
    LinkerProcessor(const LinkerProcessor &);
public:
    LinkerProcessor(ErrorLogger &arErrorHandler, BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arClassMap, BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &arStructMap);
    void ForceReload(bool abForce) { bForceReload = abForce; }
    void SetLinkedCallback(ITypeLinkedCallback *apTypeLinkedCallback) { pTypeLinkedCallback = apTypeLinkedCallback; }
    bool ConvertVariableType(const BSFixedString &asType, TypeInfo &arType);
    virtual IObjectProcessor *Clone() const;
    virtual void SetLoader(ILoader *apNewLoader);
    virtual bool Process(const BSFixedString &asName);
protected:
    LinkerProcessor &operator=(const LinkerProcessor &);
    void LoadAndLinkClass(const BSFixedString &asName, bool abForceReload);
    bool LinkParent(Internal::LinkedType &arLinkerOutput, const BSFixedString &asParent);
    bool ConvertObjectVariables(const UnlinkedTypes::Object &aUnlinkedClass, Internal::LinkedType &arLinkerOutput);
    bool ConvertProperties(const UnlinkedTypes::Object &aUnlinkedClass, Internal::LinkedType &arLinkerOutput);
    bool ConvertStaticFunctions(const UnlinkedTypes::Object &aUnlinkedClass, Internal::LinkedType &arLinkerOutput);
    bool ConvertState(UnlinkedTypes::Object &aUnlinkedClass, const BSFixedString &asStateName, Internal::LinkedType &arLinkerOutput);
    void ConvertPropertyGroupData(const UnlinkedTypes::Object &aUnlinkedClass, Internal::LinkedType &arObjectTypeInfo);
    bool ConvertFunction(const UnlinkedTypes::Object &aUnlinkedClass, UnlinkedTypes::Function &aFunction, const BSFixedString &asName, const BSFixedString &asStateName, const BSTScrapHashMap<BSFixedString, unsigned int> *apMemberVariableLookup, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFuncOut);
    void ConvertChildStructs(const UnlinkedTypes::Object &aUnlinkedClass, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apParentType, bool abForceReload);
    bool ConvertVarTypeAndValue(const BSFixedString &aType, const ByteCode::Argument &aValue, TypeInfo &arConvertedType, Variable &arConvertedValue, const BSTThreadScrapFunction<BSFixedString __cdecl(void)> &aNameFunctor);
    void TypeCheckObjects();
    bool TypeCheckProperties(const ObjectTypeInfo &aObjectType);
    bool TypeCheckParents(const ObjectTypeInfo &aObjectType);
    bool TypeCheckStates(const ObjectTypeInfo &aObjectType);
    bool InheritedFunctionMatch(const IFunction &aFunc, const ObjectTypeInfo &aObjectTypeInfo, bool abMustExist);
    bool FunctionSignaturesMatch(const IFunction &aFunc1, const IFunction &aFunc2);
    bool AddFunction(const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> &apFunc, Internal::LinkedType &arObjectTypeInfo);
    IVirtualMachine *pVM;
    ErrorLogger &rErrorHandler;
    ILoader *pLoader;
    ITypeLinkedCallback *pTypeLinkedCallback;
    bool bForceReload;
    BSScrapArray<BSFixedString> LoadedParentsA;
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;
    BSScrapArray<BSFixedString> ProcessQueueA;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &rClassMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &rStructMap;
};

}  // namespace BSScript
