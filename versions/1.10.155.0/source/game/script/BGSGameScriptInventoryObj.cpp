#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript {

FormOrInventoryObj::FormOrInventoryObj() : pFormOrContainer(0), usUniqueID(0) {}

FormOrInventoryObj::FormOrInventoryObj(unsigned __int64 ahObj) : pFormOrContainer(0), usUniqueID(0) {
    TESObjectREFR *pREFR = 0;
    GameVM::QInstance().QHandlePolicy().GetInventoryObjOrFormFromHandle(ahObj, pREFR, usUniqueID, pFormOrContainer);
    if (pREFR)
        pFormOrContainer = pREFR;
}

TESForm *FormOrInventoryObj::GetForm() const {
    if (usUniqueID == 0)
        return pFormOrContainer;
    return 0;
}

TESObjectREFR *FormOrInventoryObj::GetContainer() const {
    if (usUniqueID != 0)
        return pFormOrContainer->IsReference();
    return 0;
}

unsigned short FormOrInventoryObj::GetUniqueID() const {
    return usUniqueID;
}

RefrOrInventoryObj::RefrOrInventoryObj() : pRef(0), pContainer(0), usUniqueID(0) {}

RefrOrInventoryObj::RefrOrInventoryObj(unsigned __int64 ahObj) : pRef(0), pContainer(0), usUniqueID(0) {
    GameVM::QInstance().QHandlePolicy().GetInventoryObjFromHandle(ahObj, pContainer, usUniqueID, pRef);
}

BSScript::Variable CreateVarFromValue(const FormOrInventoryObj &aValue, BSScript::IVirtualMachine &arVM) {
    BSScript::Variable RetVar;
    TESForm *const pForm = aValue.GetForm();
    if (pForm) {
        RetVar = BSScript::TypeTraits<const TESForm *>::CreateVarFromValue(pForm, arVM);
    } else if (IsInContainer(aValue)) {
        // the object has no form of its own, only its place in the container
        BSScript::ObjectTypeInfo *const pObjType = BSScript::TypeTraits<const TESForm *>::QTypeInfo(arVM).GetObjectTypeInfo();
        BSTSmartPointer<BSScript::Object> pNewObj;
        const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(aValue.GetUniqueID(), aValue.GetContainer()->GetFormID());
        if (!arVM.FindBoundObject(hObjHandle, pObjType->QName(), false, pNewObj, false)) {
            if (arVM.CreateObject(pObjType->QName(), pNewObj) && pNewObj)
                BindCObject(pNewObj, aValue, arVM);
        }
        if (pNewObj) {
            RetVar = BSScript::Variable(BSScript::TypeInfo(pObjType, false));
            RetVar.FromObject(pNewObj);
        }
    }
    return RetVar;
}

BSScript::Variable CreateVarFromValue(const RefrOrInventoryObj &aValue, BSScript::IVirtualMachine &arVM) {
    BSScript::Variable RetVar;
    if (aValue.QReference()) {
        RetVar = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(aValue.QReference(), arVM);
    } else if (IsInContainer(aValue)) {
        // the object has no form of its own, only its place in the container
        BSScript::ObjectTypeInfo *const pObjType = BSScript::TypeTraits<const TESObjectREFR *>::QTypeInfo(arVM).GetObjectTypeInfo();
        BSTSmartPointer<BSScript::Object> pNewObj;
        const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(aValue.QUniqueID(), aValue.QContainer()->GetFormID());
        if (!arVM.FindBoundObject(hObjHandle, pObjType->QName(), false, pNewObj, false)) {
            if (arVM.CreateObject(pObjType->QName(), pNewObj) && pNewObj)
                BindCObject(pNewObj, aValue, arVM);
        }
        if (pNewObj) {
            RetVar = BSScript::Variable(BSScript::TypeInfo(pObjType, false));
            RetVar.FromObject(pNewObj);
        }
    }
    return RetVar;
}

void BindCObject(const BSTSmartPointer<BSScript::Object> &apScriptObj, const FormOrInventoryObj &aCObj, BSScript::IVirtualMachine &arVM) {
    TESForm *const pForm = aCObj.GetForm();
    if (pForm) {
        BSScript::TypeTraits<const TESForm *>::BindCObject(apScriptObj, pForm, arVM);
    } else if (IsInContainer(aCObj)) {
        unsigned int uiTargetTypeID = 0;
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        apScriptObj->QObjectType(pObjType);
        if (arVM.GetTypeIDForScriptObject(pObjType->QName(), uiTargetTypeID)) {
            const HandlePolicy &HandlePolicy = GameVM::QInstance().QHandlePolicy();
            const unsigned __int64 hHandle = HandlePolicy::GetHandleForInventoryID(aCObj.GetUniqueID(), aCObj.GetContainer()->GetFormID());
            if (HandlePolicy.HandleIsType(uiTargetTypeID, hHandle) || hHandle == HandlePolicy.EmptyHandle())
                arVM.GetObjectBindPolicy().BindObject(apScriptObj, hHandle);
        }
    }
}

void BindCObject(const BSTSmartPointer<BSScript::Object> &apScriptObj, const RefrOrInventoryObj &aCObj, BSScript::IVirtualMachine &arVM) {
    if (aCObj.QReference()) {
        BSScript::TypeTraits<const TESObjectREFR *>::BindCObject(apScriptObj, aCObj.QReference(), arVM);
    } else if (IsInContainer(aCObj)) {
        unsigned int uiTargetTypeID = 0;
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        apScriptObj->QObjectType(pObjType);
        if (arVM.GetTypeIDForScriptObject(pObjType->QName(), uiTargetTypeID)) {
            const HandlePolicy &HandlePolicy = GameVM::QInstance().QHandlePolicy();
            const unsigned __int64 hHandle = HandlePolicy::GetHandleForInventoryID(aCObj.QUniqueID(), aCObj.QContainer()->GetFormID());
            if (HandlePolicy.HandleIsType(uiTargetTypeID, hHandle) || hHandle == HandlePolicy.EmptyHandle())
                arVM.GetObjectBindPolicy().BindObject(apScriptObj, hHandle);
        }
    }
}

bool IsInContainer(const FormOrInventoryObj &aValue) {
    return aValue.GetContainer() && aValue.GetUniqueID() != 0;
}

bool IsInContainer(const RefrOrInventoryObj &aValue) {
    return aValue.QContainer() && aValue.QUniqueID() != 0;
}

}  // namespace GameScript
