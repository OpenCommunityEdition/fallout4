// The native functions that return later, by IVirtualMachine::ReturnFromLatent, as class templates: NativeLatentFunction0 for no parameters
// up to
// NativeLatentFunction10. What the function itself returns says if it has started. This file includes itself once for each number of
// parameters.

#ifndef NF_NUM_PARAMS

#ifndef BSSCRIPTNATIVELATENTFUNCTIONIMPL_INL
#define BSSCRIPTNATIVELATENTFUNCTIONIMPL_INL

#include "bsscript/bsscriptnativefunctionimpl.inl"

#define NF_NUM_PARAMS 0
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 1
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 2
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 3
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 4
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 5
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 6
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 7
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 8
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 9
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 10
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS
#define NF_NUM_PARAMS 11
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#undef NF_NUM_PARAMS

#endif

#else

#define NF_CLASS NF_CONCAT(NativeFunction, NF_NUM_PARAMS)
#define NF_LATENT_CLASS NF_CONCAT(NativeLatentFunction, NF_NUM_PARAMS)

namespace BSScript {

template <class T, class R NF_EACH(NF_TEMPLATE_PARAM)>
class NF_LATENT_CLASS : public NF_CLASS<T, bool NF_EACH(NF_TYPE)> {
public:
    typedef R returnType;
    typedef NF_LATENT_CLASS<T, R NF_EACH(NF_TYPE)> thisClass;
    typedef NF_CLASS<T, bool NF_EACH(NF_TYPE)> parentClass;
    typedef bool (*stubType)(IVirtualMachine *, unsigned int, typename NF_util::StubSelf<T>::PointerType NF_EACH(NF_TYPE));

    NF_LATENT_CLASS(const char *asName, const char *asObjName, stubType apStub, const BSTSmartPointer<IVirtualMachine> &apVM)
        : parentClass(asName, asObjName, apStub, apVM) {
        this->kRetType = TypeTraits<R>::QTypeInfo(*apVM);
        this->bLatent = true;
    }

    NF_LATENT_CLASS(const char *asName, const char *asObjName, const char *asStateName, stubType apStub,
                    const BSTSmartPointer<IVirtualMachine> &apVM)
        : parentClass(asName, asObjName, asStateName, apStub, apVM) {
        this->kRetType = TypeTraits<R>::QTypeInfo(*apVM);
        this->bLatent = true;
    }

private:
    NF_LATENT_CLASS(const NF_LATENT_CLASS &);
    NF_LATENT_CLASS &operator=(const NF_LATENT_CLASS &);
};

}  // namespace BSScript

#undef NF_LATENT_CLASS
#undef NF_CLASS

#endif
