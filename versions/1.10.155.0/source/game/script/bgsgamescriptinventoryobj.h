#pragma once
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class TESForm;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    FormOrInventoryObj(unsigned __int64 ahObj);
    FormOrInventoryObj();
    TESForm *GetForm() const;
    TESObjectREFR *GetContainer() const;
    unsigned short GetUniqueID() const;
private:
    TESForm *pFormOrContainer;
    unsigned short usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj(unsigned __int64 ahObj);
    RefrOrInventoryObj();
    TESObjectREFR *QReference() const { return pRef; }
    TESObjectREFR *QContainer() const { return pContainer; }
    unsigned short QUniqueID() const { return usUniqueID; }
private:
    TESObjectREFR *pRef;
    TESObjectREFR *pContainer;
    unsigned short usUniqueID;
};

bool IsInContainer(const FormOrInventoryObj &akObj);
bool IsInContainer(const RefrOrInventoryObj &akObj);
BSScript::Variable CreateVarFromValue(const FormOrInventoryObj &aValue, BSScript::IVirtualMachine &arVM);
BSScript::Variable CreateVarFromValue(const RefrOrInventoryObj &aValue, BSScript::IVirtualMachine &arVM);
void BindCObject(const BSTSmartPointer<BSScript::Object> &apScriptObj, const FormOrInventoryObj &aCObj, BSScript::IVirtualMachine &arVM);
void BindCObject(const BSTSmartPointer<BSScript::Object> &apScriptObj, const RefrOrInventoryObj &aCObj, BSScript::IVirtualMachine &arVM);

}  // namespace GameScript

namespace BSScript {

template <>
struct SelfTraits<GameScript::FormOrInventoryObj> {
    typedef GameScript::FormOrInventoryObj Type;

    static GameScript::FormOrInventoryObj *TypeToPointer(Type &arSelf) {
        return &arSelf;
    }

    static bool IsValid(Type &arSelf) {
        return arSelf.GetForm() != 0;
    }
};

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return TypeTraits<TESForm *>::QTypeInfo(arVM);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return TypeTraits<TESForm *>::TypeMatches(akVar, arVM);
    }

    static GameScript::FormOrInventoryObj ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        GameScript::FormOrInventoryObj obj;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj)
                obj = GameScript::FormOrInventoryObj(pObj->GetHandle());
        }
        return obj;
    }

    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                            IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint),
                                                                    arVM) : GameScript::FormOrInventoryObj();
    }

    static Variable CreateVarFromValue(const GameScript::FormOrInventoryObj &akValue, IVirtualMachine &arVM) {
        return GameScript::CreateVarFromValue(akValue, arVM);
    }
    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const GameScript::FormOrInventoryObj &akCObj,
                            IVirtualMachine &arVM) {
        GameScript::BindCObject(apScriptObj, akCObj, arVM);
    }
};

template <>
struct SelfTraits<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj Type;

    static GameScript::RefrOrInventoryObj *TypeToPointer(Type &arSelf) {
        return &arSelf;
    }

    static bool IsValid(Type &arSelf) {
        return arSelf.QReference() != 0 || GameScript::IsInContainer(arSelf);
    }
};

template <>
struct TypeTraits<GameScript::RefrOrInventoryObj> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return TypeTraits<TESObjectREFR *>::QTypeInfo(arVM);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return TypeTraits<TESObjectREFR *>::TypeMatches(akVar, arVM);
    }

    static GameScript::RefrOrInventoryObj ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        GameScript::RefrOrInventoryObj obj;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj)
                obj = GameScript::RefrOrInventoryObj(pObj->GetHandle());
        }
        return obj;
    }

    static GameScript::RefrOrInventoryObj GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                            IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint),
                                                                    arVM) : GameScript::RefrOrInventoryObj();
    }

    static Variable CreateVarFromValue(const GameScript::RefrOrInventoryObj &akValue, IVirtualMachine &arVM) {
        return GameScript::CreateVarFromValue(akValue, arVM);
    }
    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const GameScript::RefrOrInventoryObj &akCObj,
                            IVirtualMachine &arVM) {
        GameScript::BindCObject(apScriptObj, akCObj, arVM);
    }
};

}  // namespace BSScript
