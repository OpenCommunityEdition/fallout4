#pragma once
#include "bsscript/bsscripttypeinfo.h"

class BSFixedString;
class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTScrapSet;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class Array; class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class ObjectTypeInfo; class Struct; class Variable; }

namespace BSScript {

class Variable {
public:
    Variable(BSScript::Variable && arOther);
    Variable(const BSScript::Variable & arOther);
    Variable(const BSScript::TypeInfo & arOther);
    Variable();
    ~Variable();
    BSScript::Variable & operator=(BSScript::Variable && arOther);
    BSScript::Variable & operator=(const BSScript::Variable & arOther);
    void SetToNone();
    bool IsNone() const;
    const BSScript::TypeInfo & QType() const;
    int AsInt() const;
    const int * AsIntPointer() const;
    const int & AsIntReference() const;
    void FromInt(int aiValue);
    float AsFloat() const;
    const float * AsFloatPointer() const;
    const float & AsFloatReference() const;
    void FromFloat(float afValue);
    bool AsBool() const;
    void FromBool(bool abValue);
    const BSFixedString * AsStringPointer() const;
    const BSFixedString & AsStringReference() const;
    void FromString(const BSFixedString & asValue);
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & AsObjectReference() const;
    void FromObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apValue, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apVarType);
    void FromObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apValue);
    const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> & AsStructReference() const;
    void FromStruct(const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> & apValue);
    BSScript::Variable AsVar() const;
    void FromVar(const BSScript::Variable & apValue);
    const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & AsArrayReference() const;
    void FromArray(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> & apValue);
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool WriteVariable(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface) const;
    bool ReadVariable(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSScript::IVirtualMachine & arVM, bool & arbDataValid);
    void CastToString(char * asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;
    void DumpToLogIfObjIs(BSScript::ErrorLogger & arLogger, const BSTThreadScrapFunction<bool __cdecl(BSScript::Object const &)> & aPredicate, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aNameGenerator) const;
    static const BSScript::Variable & QNoneValue();
private:
    void ClearRefVariables();
    void Cleanup();
    void ClearIfRefTo(unsigned __int64 auiRef);
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> & arCountedRefs, unsigned int auiRecursionLeft) const;
    void Assign(const BSScript::Variable & arOther);
    void Swap(BSScript::Variable & arOther);
    BSScript::TypeInfo VarType;  // 0x0
    unsigned __int64 uiValue;  // 0x8
};

}  // namespace BSScript
