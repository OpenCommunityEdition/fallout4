#include "f4_common.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>

// @f4 0x140fbccd0
// Find<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,Hazard *>,BSTArrayHeapAllocator,Hazard *>   bstarrayalg.h:197
namespace f4m_140fbcce0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Hazard : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
extern HazardHandle BSUntypedPointerHandle_hNull;
extern HazardHandle BSPointerHandleManagerInterface_CreateHandle(Hazard* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline HazardHandle GetHandle(Hazard* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<HazardHandle, Hazard*> HazardEqual;
template<>
// src: PC_PDB_2019 0x140fbcce0
unsigned Find<HazardHandle, HazardEqual, BSTArrayHeapAllocator, Hazard*>(
    const BSTArray<HazardHandle,BSTArrayHeapAllocator>& arArray, Hazard* const& arValue,
    unsigned aiStartIndex, const HazardEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const HazardHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace f4m_140fbcce0

// @f4 0x140fbd3f0
// ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,Hazard *>::operator()   bstarrayalg.h:184
namespace f4m_140fbd400 {
// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_hNull;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
bool ArrayEqualFunctor_op_call(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_hNull) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace f4m_140fbd400
