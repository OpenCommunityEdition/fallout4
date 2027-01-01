// The inline functions and templates of headers that the original's compiler wrote out for BSScriptObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }

#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptobjecttypeinfo.h"

template void * BSAtomicCompareExchange<void *>(void *volatile *, void *, void *);
template void * BSAtomicCompareExchange<void *>(void *volatile *, void *, void *, BSIntToType<8>);
