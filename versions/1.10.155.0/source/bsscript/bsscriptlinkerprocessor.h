#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptiobjectprocessor.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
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
        unsigned int uiFlags;  // 0x0
        BSScript::TypeInfo Type;  // 0x8
    };
    LinkedType();
    ~LinkedType();
    BSFixedString sName;  // 0x0
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;  // 0x8
    BSTScrapHashMap<BSFixedString, unsigned char> UserFlagCrossRef;  // 0x10
    BSFixedString sDocString;  // 0x40
    BSTScrapHashMap<BSFixedString, BSScript::TypeInfo> VariablesTypes;  // 0x48
    BSTScrapHashMap<BSFixedString, unsigned int> VariablesFlags;  // 0x78
    BSTScrapHashMap<BSFixedString, bool> VariableConst;  // 0xa8
    BSTScrapHashMap<BSFixedString, unsigned int> VariableOrder;  // 0xd8
    BSTScrapHashMap<BSFixedString, BSScript::PropertyTypeInfo> Properties;  // 0x108
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> > StaticFunctions;  // 0x138
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> > EmptyState;  // 0x168
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> > *> States;  // 0x198
    BSScrapArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> > PropertyGroupsA;  // 0x1c8
    BSFixedString sInitialState;  // 0x1e8
    BSTScrapHashMap<BSFixedString, BSScript::Variable> InitialValues;  // 0x1f0
    unsigned int uiUserFlags;  // 0x220
    bool bValid;  // 0x224
    bool bConst;  // 0x225
};

}  // namespace Internal

class LinkerProcessor : public BSScript::IObjectProcessor {
protected:
    LinkerProcessor(const BSScript::LinkerProcessor &);
public:
    LinkerProcessor(BSScript::ErrorLogger & arErrorHandler, BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & arClassMap, BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & arStructMap);
    void ForceReload(bool abForce);
    void SetLinkedCallback(BSScript::ITypeLinkedCallback * apTypeLinkedCallback);
    bool ConvertVariableType(const BSFixedString & asType, BSScript::TypeInfo & arType);
    virtual BSScript::IObjectProcessor * Clone() const;
    virtual void SetLoader(BSScript::ILoader * apNewLoader);
    virtual bool Process(const BSFixedString & asName);
protected:
    BSScript::LinkerProcessor & operator=(const BSScript::LinkerProcessor &);
    void LoadAndLinkClass(const BSFixedString & asName, bool abForceReload);
    bool LinkParent(BSScript::Internal::LinkedType & arLinkerOutput, const BSFixedString & asParent);
    bool ConvertObjectVariables(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, BSScript::Internal::LinkedType & arLinkerOutput);
    bool ConvertProperties(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, BSScript::Internal::LinkedType & arLinkerOutput);
    bool ConvertStaticFunctions(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, BSScript::Internal::LinkedType & arLinkerOutput);
    bool ConvertState(BSScript::UnlinkedTypes::Object & aUnlinkedClass, const BSFixedString & asStateName, BSScript::Internal::LinkedType & arLinkerOutput);
    void ConvertPropertyGroupData(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, BSScript::Internal::LinkedType & arObjectTypeInfo);
    bool ConvertFunction(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, BSScript::UnlinkedTypes::Function & aFunction, const BSFixedString & asName, const BSFixedString & asStateName, const BSTScrapHashMap<BSFixedString, unsigned int> * apMemberVariableLookup, BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFuncOut);
    void ConvertChildStructs(const BSScript::UnlinkedTypes::Object & aUnlinkedClass, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apParentType, bool abForceReload);
    bool ConvertVarTypeAndValue(const BSFixedString & aType, const BSScript::ByteCode::Argument & aValue, BSScript::TypeInfo & arConvertedType, BSScript::Variable & arConvertedValue, const BSTThreadScrapFunction<BSFixedString __cdecl(void)> & aNameFunctor);
    void TypeCheckObjects();
    bool TypeCheckProperties(const BSScript::ObjectTypeInfo & aObjectType);
    bool TypeCheckParents(const BSScript::ObjectTypeInfo & aObjectType);
    bool TypeCheckStates(const BSScript::ObjectTypeInfo & aObjectType);
    bool InheritedFunctionMatch(const BSScript::IFunction & aFunc, const BSScript::ObjectTypeInfo & aObjectTypeInfo, bool abMustExist);
    bool FunctionSignaturesMatch(const BSScript::IFunction & aFunc1, const BSScript::IFunction & aFunc2);
    bool AddFunction(const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> & apFunc, BSScript::Internal::LinkedType & arObjectTypeInfo);
    BSScript::IVirtualMachine * pVM;  // 0x8
    BSScript::ErrorLogger & rErrorHandler;  // 0x10
    BSScript::ILoader * pLoader;  // 0x18
    BSScript::ITypeLinkedCallback * pTypeLinkedCallback;  // 0x20
    bool bForceReload;  // 0x28
    BSScrapArray<BSFixedString> LoadedParentsA;  // 0x30
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;  // 0x50
    BSScrapArray<BSFixedString> ProcessQueueA;  // 0x70
    BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & rClassMap;  // 0x90
    BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & rStructMap;  // 0x98
};

}  // namespace BSScript
