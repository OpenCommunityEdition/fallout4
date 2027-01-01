#pragma once
#include "bscore/bscoreutils.h"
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
    Variable() : uiValue(0) {}
    Variable(const TypeInfo &aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    Variable(const Variable &arOther) : uiValue(0) { Assign(arOther); }

    Variable &operator=(const Variable &arOther) {
        Assign(arOther);
        return *this;
    }

    Variable(Variable &&arOther) : uiValue(0) { Swap(arOther); }

    Variable &operator=(Variable &&arOther) {
        Swap(arOther);
        return *this;
    }

    void SetToNone();

    bool IsNone() const {
        TypeInfo::RawType eType = VarType.GetRawType();
        return eType == TypeInfo::NONE ||
               ((VarType.QIsArrayType() || eType == TypeInfo::OBJECT || eType == TypeInfo::VAR || eType == TypeInfo::STRUCT) && uiValue == 0);
    }

    const TypeInfo &QType() const { return VarType; }
    int AsInt() const { return VarType.GetRawType() == TypeInfo::INT ? *reinterpret_cast<const int *>(&uiValue) : 0; }
    const int *AsIntPointer() const;
    const int &AsIntReference() const;

    void FromInt(int aiValue) {
        if (VarType.GetRawType() == TypeInfo::INT)
            uiValue = static_cast<unsigned int>(aiValue);
    }

    float AsFloat() const { return VarType.GetRawType() == TypeInfo::FLOAT ? *reinterpret_cast<const float *>(&uiValue) : 0.0f; }
    const float *AsFloatPointer() const;
    const float &AsFloatReference() const;

    void FromFloat(float afValue) {
        if (VarType.GetRawType() == TypeInfo::FLOAT)
            uiValue = *reinterpret_cast<unsigned int *>(&afValue);
    }

    bool AsBool() const {
        bool bValue = false;
        if (VarType.GetRawType() == TypeInfo::BOOL)
            bValue = uiValue != 0;
        return bValue;
    }

    void FromBool(bool abValue) {
        if (VarType.GetRawType() == TypeInfo::BOOL)
            uiValue = abValue ? 1 : 0;
    }

    const BSFixedString *AsStringPointer() const;
    const BSFixedString &AsStringReference() const;
    void FromString(const BSFixedString &asValue);
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &AsObjectReference() const;
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apValue, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apVarType);
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apValue);
    const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> &AsStructReference() const;
    void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> &apValue);
    Variable AsVar() const;
    void FromVar(const Variable &apValue);
    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> &AsArrayReference() const;
    void FromArray(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> &apValue);
    void PreSave(IVMSaveLoadInterface &arSaveLoadInterface) const;
    bool WriteVariable(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface) const;
    bool ReadVariable(const BSStorage &aStorage, const IVMSaveLoadInterface &aSaveLoadInterface, IVirtualMachine &arVM, bool &arbDataValid);
    void CastToString(char *asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;
    void DumpToLogIfObjIs(ErrorLogger &arLogger, const BSTThreadScrapFunction<bool __cdecl(Object const &)> &aPredicate, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aNameGenerator) const;

    static const Variable &QNoneValue() {
        static const Variable noneVar;
        return noneVar;
    }

private:
    void ClearRefVariables();
    void Cleanup();
    void ClearIfRefTo(unsigned __int64 auiRef);
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> &arCountedRefs, unsigned int auiRecursionLeft) const;
    void Assign(const Variable &arOther);

    void Swap(Variable &arOther) {
        BSSwap(VarType, arOther.VarType);
        BSSwap(uiValue, arOther.uiValue);
    }

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

}  // namespace BSScript
