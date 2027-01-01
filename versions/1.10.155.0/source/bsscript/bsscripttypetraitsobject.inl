#pragma once
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"

// The classes of the game that scripts can use. Each has uiTypeID, by which the virtual machine knows its script type. A script variable
// holds an object of
// the script type, which is bound to the one of the game by a handle.

namespace BSScript {

namespace Internal {

template <class T>
static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const T *akCObj, const IObjectHandlePolicy &akHandlePolicy,
                        IVirtualMachine &arVM) {
    unsigned int uiTargetTypeID = 0;
    BSTSmartPointer<ObjectTypeInfo> pObjType;
    apScriptObj->QObjectType(pObjType);
    if (arVM.GetTypeIDForScriptObject(pObjType->QName(), uiTargetTypeID)) {
        unsigned __int64 hHandle = akHandlePolicy.GetHandleForObject(T::uiTypeID, akCObj);

        // the object can be of a type above the one that the script extends
        if (akHandlePolicy.HandleIsType(uiTargetTypeID, hHandle) || hHandle == akHandlePolicy.EmptyHandle())
            arVM.GetObjectBindPolicy().BindObject(apScriptObj, hHandle);
    }
}

template <class T>
static Variable CreateVarFromValue(const T *akValue, IVirtualMachine &arVM) {
    Variable var;

    if (akValue) {
        ObjectTypeInfo *pObjType = TypeTraits<const T *>::QTypeInfo(arVM).GetObjectTypeInfo();

        BSTSmartPointer<Object> pNewObj;
        unsigned __int64 hObjHandle = arVM.GetObjectHandlePolicy().GetHandleForObject(T::uiTypeID, akValue);
        if (!arVM.FindBoundObject(hObjHandle, pObjType->QName(), false, pNewObj, false)) {
            if (arVM.CreateObject(pObjType->QName(), pNewObj) && pNewObj)
                BindCObject(pNewObj, akValue, arVM.GetObjectHandlePolicy(), arVM);
        }

        if (pNewObj) {
            var = Variable(TypeInfo(pObjType, false));
            var.FromObject(pNewObj);
        }
    }
    return var;
}

}  // namespace Internal

template <>
struct TypeTraits<Object *> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(Constants::sBaseObjectNameC, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType().GetRawType() == QTypeInfo(arVM).GetRawType();
    }

    static Object *ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsObjectReference().GetPtr();
    }

    static Object *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }
};

template <>
struct TypeTraits<BSTSmartPointer<Object> > {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(Constants::sBaseObjectNameC, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType().GetRawType() == QTypeInfo(arVM).GetRawType();
    }

    static Variable CreateVarFromValue(const BSTSmartPointer<Object> &akValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromObject(akValue);
        return var;
    }
};

template <>
struct TypeTraits<const BSTSmartPointer<Object> &> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(Constants::sBaseObjectNameC, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType().GetRawType() == QTypeInfo(arVM).GetRawType();
    }

    static const BSTSmartPointer<Object> &ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsObjectReference();
    }

    static const BSTSmartPointer<Object> &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                            IVirtualMachine &arVM) {
        static const BSTSmartPointer<Object> pInvalidValue;
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : pInvalidValue;
    }

    static Variable CreateVarFromValue(const BSTSmartPointer<Object> &akValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromObject(akValue);
        return var;
    }
};

template <class T>
struct TypeTraits<T *> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(T::uiTypeID, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        bool bIsObj = akVar.QType().GetRawType() == TypeInfo::OBJECT;
        if (bIsObj) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            bIsObj = pObj != 0 && pObj->pHandlePolicy->HandleIsType(T::uiTypeID, pObj->GetHandle());
        }
        if (bIsObj)
            return true;
        return false;
    }

    static T *ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        T *pRetVal = 0;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj) {
                unsigned __int64 hHandle = pObj->GetHandle();
                if (pObj->pHandlePolicy->IsHandleLoaded(hHandle))
                    pRetVal = static_cast<T *>(pObj->pHandlePolicy->GetObjectForHandle(T::uiTypeID, hHandle));
            }
        }
        return pRetVal;
    }

    static T *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(T *akValue, IVirtualMachine &arVM) {
        return Internal::CreateVarFromValue<T>(akValue, arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, T *akCObj, IVirtualMachine &arVM) {
        Internal::BindCObject<T>(apScriptObj, akCObj, *apScriptObj->pHandlePolicy, arVM);
    }
};

template <class T>
struct TypeTraits<const T *> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(T::uiTypeID, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        bool bIsObj = akVar.QType().GetRawType() == TypeInfo::OBJECT;
        if (bIsObj) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            bIsObj = pObj != 0 && pObj->pHandlePolicy->HandleIsType(T::uiTypeID, pObj->GetHandle());
        }
        if (bIsObj)
            return true;
        return false;
    }

    static const T *ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        const T *pRetVal = 0;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj) {
                unsigned __int64 hHandle = pObj->GetHandle();
                if (pObj->pHandlePolicy->IsHandleLoaded(hHandle))
                    pRetVal = static_cast<const T *>(pObj->pHandlePolicy->GetObjectForHandle(T::uiTypeID, hHandle));
            }
        }
        return pRetVal;
    }

    static const T *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(const T *akValue, IVirtualMachine &arVM) {
        return Internal::CreateVarFromValue<T>(akValue, arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const T *akCObj, IVirtualMachine &arVM) {
        Internal::BindCObject<T>(apScriptObj, akCObj, *apScriptObj->pHandlePolicy, arVM);
    }
};

template <class T>
struct TypeTraits<T &> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(T::uiTypeID, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        bool bIsObj = akVar.QType().GetRawType() == TypeInfo::OBJECT;
        if (bIsObj) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            bIsObj = pObj != 0 && pObj->pHandlePolicy->HandleIsType(T::uiTypeID, pObj->GetHandle());
        }
        if (bIsObj)
            return true;
        return false;
    }

    static T &ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        static T kInvalidValue;

        T *pRetVal = &kInvalidValue;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj) {
                unsigned __int64 hHandle = pObj->GetHandle();
                if (pObj->pHandlePolicy->IsHandleLoaded(hHandle))
                    pRetVal = static_cast<T *>(pObj->pHandlePolicy->GetObjectForHandle(T::uiTypeID, hHandle));
            }
        }
        return *pRetVal;
    }

    static T &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        static T kInvalidValue;

        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : kInvalidValue;
    }

    static Variable CreateVarFromValue(T &akValue, IVirtualMachine &arVM) {
        return Internal::CreateVarFromValue<T>(&akValue, arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, T &akCObj, IVirtualMachine &arVM) {
        Internal::BindCObject<T>(apScriptObj, &akCObj, *apScriptObj->pHandlePolicy, arVM);
    }
};

template <class T>
struct TypeTraits<const T &> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        BSTSmartPointer<ObjectTypeInfo> pObjType;
        return arVM.GetScriptObjectType(T::uiTypeID, pObjType) ? TypeInfo(pObjType, false) : TypeInfo(TypeInfo::OBJECT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        bool bIsObj = akVar.QType().GetRawType() == TypeInfo::OBJECT;
        if (bIsObj) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            bIsObj = pObj != 0 && pObj->pHandlePolicy->HandleIsType(T::uiTypeID, pObj->GetHandle());
        }
        if (bIsObj)
            return true;
        return false;
    }

    static const T &ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        static T kInvalidValue;

        const T *pRetVal = &kInvalidValue;
        if (TypeMatches(akVar, arVM)) {
            const BSTSmartPointer<Object> &pObj = akVar.AsObjectReference();
            if (pObj) {
                unsigned __int64 hHandle = pObj->GetHandle();
                if (pObj->pHandlePolicy->IsHandleLoaded(hHandle))
                    pRetVal = static_cast<const T *>(pObj->pHandlePolicy->GetObjectForHandle(T::uiTypeID, hHandle));
            }
        }
        return *pRetVal;
    }

    static const T &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        static T kInvalidValue;

        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : kInvalidValue;
    }

    static Variable CreateVarFromValue(const T &akValue, IVirtualMachine &arVM) {
        return Internal::CreateVarFromValue<T>(&akValue, arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const T &akCObj, IVirtualMachine &arVM) {
        Internal::BindCObject<T>(apScriptObj, &akCObj, *apScriptObj->pHandlePolicy, arVM);
    }
};

}  // namespace BSScript
