#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

template <class T> struct TypeTraits;

// A script variable that holds an array of T, or none for an empty one.
template <class T>
class ArrayWrapper {
public:
    ArrayWrapper(IVirtualMachine &arVM) {
        kWrappedVar = Variable(QTypeInfo(arVM));
    }

    template <class Allocator>
    ArrayWrapper(const BSTArray<T, Allocator> &arsNewArray, IVirtualMachine &arVM) {
        ReplaceArray(arsNewArray, arVM);
    }

    ArrayWrapper(const Variable &akVarToWrap, IVirtualMachine &arVM) {
        if (akVarToWrap.QType() == QTypeInfo(arVM))
            kWrappedVar = akVarToWrap;
        else
            kWrappedVar = Variable(QTypeInfo(arVM));
    }

    ArrayWrapper(const ArrayWrapper<T> &arOther) : kWrappedVar(arOther.kWrappedVar) {}

    ArrayWrapper<T> &operator=(const ArrayWrapper<T> &arOther) {
        kWrappedVar = arOther.kWrappedVar;
        return *this;
    }

    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return TypeInfo(TypeTraits<T>::QTypeInfo(arVM), true);
    }

    Variable QVariable() const {
        return kWrappedVar;
    }

    template <class Allocator>
    void GetArrayCopy(BSTArray<T, Allocator> &arsArrayOut, IVirtualMachine &arVM) const {
        if (!kWrappedVar.IsNone()) {
            BSTSmartPointer<Array> pArray(kWrappedVar.AsArrayReference());
            if (pArray) {
                BSAutoLock<Array> kLock(*pArray);
                arsArrayOut.SetSize(pArray->QElementCount());
                for (unsigned int uiCurElement = 0; uiCurElement < pArray->QElementCount(); uiCurElement++)
                    arsArrayOut[uiCurElement] = TypeTraits<T>::ExtractFromVariable(pArray->GetElementViaIndex(uiCurElement), arVM);
            }
        } else
            arsArrayOut.Clear(true);
    }

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator> &arsNewArray, IVirtualMachine &arVM) {
        kWrappedVar = Variable(QTypeInfo(arVM));
        if (arsNewArray.QSize() > 0) {
            BSTSmartPointer<Array> pNewArray;
            if (arVM.CreateArray(QTypeInfo(arVM), arsNewArray.QSize(), pNewArray) && pNewArray) {
                for (unsigned int uiCurElement = 0; uiCurElement < arsNewArray.QSize(); uiCurElement++)
                    pNewArray->GetElementViaIndex(uiCurElement) = TypeTraits<T>::CreateVarFromValue(arsNewArray[uiCurElement], arVM);
                kWrappedVar.FromArray(pNewArray);
            }
        }
    }

private:
    Variable kWrappedVar;
};

}  // namespace BSScript

#include "bsscript/bsscripttypetraits.h"
