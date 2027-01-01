// The inline functions and templates of headers that the original's compiler wrote out for NiColorData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColorKey;

#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiColorData>::NiPointer(NiColorData *);
template NiPointer<NiColorData>::~NiPointer();
template NiPointer<NiColorData> & NiPointer<NiColorData>::operator=(NiPointer<NiColorData> const &);
template NiColorData * NiPointer<NiColorData>::operator->() const;
template NiColorData * NiPointer<NiColorData>::Acquire(NiColorData *);
template void NiPointer<NiColorData>::Release(NiColorData *);
