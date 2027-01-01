// The inline functions and templates of headers that the original's compiler wrote out for NiBoolData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBoolData;
class __declspec(dllexport) NiBoolKey;

#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiBoolData>::NiPointer(NiBoolData *);
template NiPointer<NiBoolData>::~NiPointer();
template NiPointer<NiBoolData> & NiPointer<NiBoolData>::operator=(NiPointer<NiBoolData> const &);
template NiBoolData * NiPointer<NiBoolData>::operator->() const;
template NiBoolData * NiPointer<NiBoolData>::Acquire(NiBoolData *);
template void NiPointer<NiBoolData>::Release(NiBoolData *);
