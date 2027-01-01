// The inline functions and templates of headers that the original's compiler wrote out for SF_RefCount.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) WeakPtrProxy; }

#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

template void * Scaleform::NewOverrideBase<2>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
