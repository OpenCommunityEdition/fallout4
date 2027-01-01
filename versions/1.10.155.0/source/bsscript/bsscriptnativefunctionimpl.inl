// The native functions, as class templates: NativeFunction0 for no parameters up to NativeFunction11. This file includes itself once for
// each number of
// parameters, in NF_NUM_PARAMS.

#ifndef NF_NUM_PARAMS

#ifndef BSSCRIPTNATIVEFUNCTIONIMPL_INL
#define BSSCRIPTNATIVEFUNCTIONIMPL_INL

#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptnativefunction.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

// The class of the functions that are not called on an object. What they get in its place is always null.
struct StaticFunctionTag;

namespace NF_util {

template <class T>
struct StubSelf {
    typedef T *PointerType;
    enum { IsStatic = 0 };
};

template <>
struct StubSelf<StaticFunctionTag> {
    typedef void *PointerType;
    enum { IsStatic = 1 };
};

}  // namespace NF_util

}  // namespace BSScript

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptNativeFunctionImpl.inl"

#define NF_CONCAT_IMPL(a, b) a##b
#define NF_CONCAT(a, b) NF_CONCAT_IMPL(a, b)

#define NF_LIST_0(m)
#define NF_LIST_1(m) m(1)
#define NF_LIST_2(m) NF_LIST_1(m) m(2)
#define NF_LIST_3(m) NF_LIST_2(m) m(3)
#define NF_LIST_4(m) NF_LIST_3(m) m(4)
#define NF_LIST_5(m) NF_LIST_4(m) m(5)
#define NF_LIST_6(m) NF_LIST_5(m) m(6)
#define NF_LIST_7(m) NF_LIST_6(m) m(7)
#define NF_LIST_8(m) NF_LIST_7(m) m(8)
#define NF_LIST_9(m) NF_LIST_8(m) m(9)
#define NF_LIST_10(m) NF_LIST_9(m) m(10)
#define NF_LIST_11(m) NF_LIST_10(m) m(11)

// m(1) m(2) ... for the parameters of the current class
#define NF_EACH(m) NF_CONCAT(NF_LIST_, NF_NUM_PARAMS)(m)

#define NF_TEMPLATE_PARAM(n) , class P##n
#define NF_STUB_TEMPLATE_PARAM(n) , class S##n
#define NF_TYPE(n) , P##n
#define NF_STUB_TYPE(n) , S##n
#define NF_PARAM(n) , P##n p##n
#define NF_ARGUMENT(n) , p##n
#define NF_INIT_PARAM_TYPE(n) kDescTable[n - 1].Second = TypeTraits<P##n>::QTypeInfo(*apVM);
#define NF_GET_PARAM(n) P##n p##n = TypeTraits<P##n>::GetFromStackFrame(arStackFrame, n - 1, uiPageHint, arVM);

#define NF_NUM_PARAMS 0
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 1
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 2
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 3
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 4
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 5
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 6
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 7
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 8
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 9
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 10
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 11
#include "bsscript/bsscriptnativefunctionimpl.inl"
#undef NF_NUM_PARAMS

#endif

#else

#define NF_CLASS NF_CONCAT(NativeFunction, NF_NUM_PARAMS)

namespace BSScript {

template <class T, class R NF_EACH(NF_TEMPLATE_PARAM)>
class NF_CLASS : public NF_util::NativeFunctionBase {
    struct DummyStruct;

public:
    typedef NF_CLASS<T, R NF_EACH(NF_TYPE)> thisClass;
    typedef R (*stubType)(IVirtualMachine *, unsigned int, typename NF_util::StubSelf<T>::PointerType NF_EACH(NF_TYPE));

    NF_CLASS(const char *asName, const char *asObjName, stubType apStub, const BSTSmartPointer<IVirtualMachine> &apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, NF_util::StubSelf<T>::IsStatic != 0, NF_NUM_PARAMS), pStub(apStub) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 57);

        kRetType = TypeTraits<R>::QTypeInfo(*apVM);
        NF_EACH(NF_INIT_PARAM_TYPE)
    }

    NF_CLASS(const char *asName, const char *asObjName, const char *asStateName, stubType apStub,
             const BSTSmartPointer<IVirtualMachine> &apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, asStateName, NF_util::StubSelf<T>::IsStatic != 0, NF_NUM_PARAMS), pStub(apStub) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 57);

        kRetType = TypeTraits<R>::QTypeInfo(*apVM);
        NF_EACH(NF_INIT_PARAM_TYPE)
    }

    // Calls the function: with the object if it has one, and with what it returns in arRetValue if it returns something.
    template <class StubR NF_EACH(NF_STUB_TEMPLATE_PARAM), int IsStatic, class Dummy>
    struct StubHandler;

    template <class StubR NF_EACH(NF_STUB_TEMPLATE_PARAM), class Dummy>
    struct StubHandler<StubR NF_EACH(NF_STUB_TYPE), 0, Dummy> {
        static bool CallStub(Variable &arSelf, stubType apStub NF_EACH(NF_PARAM), Internal::VirtualMachine *apVM,
                             const unsigned int auiStackID,
                             Variable &arRetValue) {
            bool bSuccess = true;
            typename SelfTraits<T>::Type self = TypeTraits<typename SelfTraits<T>::Type>::ExtractFromVariable(arSelf, *apVM);
            if (SelfTraits<T>::IsValid(self))
                arRetValue = TypeTraits<R>::CreateVarFromValue((*apStub)(apVM, auiStackID,
                SelfTraits<T>::TypeToPointer(self) NF_EACH(NF_ARGUMENT)),
                                                               *apVM);
            else
                bSuccess = false;
            return bSuccess;
        }
    };

    template <class StubR NF_EACH(NF_STUB_TEMPLATE_PARAM), class Dummy>
    struct StubHandler<StubR NF_EACH(NF_STUB_TYPE), 1, Dummy> {
        static bool CallStub(Variable &, stubType apStub NF_EACH(NF_PARAM), Internal::VirtualMachine *apVM, const unsigned int auiStackID,
                             Variable &arRetValue) {
            arRetValue = TypeTraits<R>::CreateVarFromValue((*apStub)(apVM, auiStackID, 0 NF_EACH(NF_ARGUMENT)), *apVM);
            return true;
        }
    };

    template <class Dummy NF_EACH(NF_STUB_TEMPLATE_PARAM)>
    struct StubHandler<void NF_EACH(NF_STUB_TYPE), 0, Dummy> {
        static bool CallStub(Variable &arSelf, stubType apStub NF_EACH(NF_PARAM), Internal::VirtualMachine *apVM,
                             const unsigned int auiStackID,
                             Variable &arRetValue) {
            bool bSuccess = true;
            typename SelfTraits<T>::Type self = TypeTraits<typename SelfTraits<T>::Type>::ExtractFromVariable(arSelf, *apVM);
            if (SelfTraits<T>::IsValid(self))
                (*apStub)(apVM, auiStackID, SelfTraits<T>::TypeToPointer(self) NF_EACH(NF_ARGUMENT));
            else
                bSuccess = false;
            arRetValue = TypeTraits<void>::CreateVarFromValue(*apVM);
            return bSuccess;
        }
    };

    template <class Dummy NF_EACH(NF_STUB_TEMPLATE_PARAM)>
    struct StubHandler<void NF_EACH(NF_STUB_TYPE), 1, Dummy> {
        static bool CallStub(Variable &, stubType apStub NF_EACH(NF_PARAM), Internal::VirtualMachine *apVM, const unsigned int auiStackID,
                             Variable &arRetValue) {
            (*apStub)(apVM, auiStackID, 0 NF_EACH(NF_ARGUMENT));
            arRetValue = TypeTraits<void>::CreateVarFromValue(*apVM);
            return true;
        }
    };

protected:
    virtual bool MarshallAndDispatch(Variable &arSelf, Internal::VirtualMachine &arVM, unsigned int auiStackID, Variable &arRetVal,
                                     const StackFrame &arStackFrame) const {
        unsigned int uiPageHint = arStackFrame.QParentStack().GetPageForFrame(&arStackFrame);
        NF_EACH(NF_GET_PARAM)
        return StubHandler<R NF_EACH(NF_TYPE), NF_util::StubSelf<T>::IsStatic, DummyStruct>::CallStub(arSelf, pStub NF_EACH(NF_ARGUMENT),
                                                                    &arVM, auiStackID,
                                                                                                     arRetVal);
    }

    virtual bool HasStub() const { return pStub != 0; }

    NF_CLASS(const NF_CLASS &);
    NF_CLASS &operator=(const NF_CLASS &);

    stubType pStub;
};

}  // namespace BSScript

#undef NF_CLASS

#endif
