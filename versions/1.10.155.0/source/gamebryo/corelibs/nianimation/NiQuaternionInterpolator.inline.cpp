// The inline functions and templates of headers that the original's compiler wrote out for NiQuaternionInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiRotData;
class __declspec(dllexport) NiQuaternionInterpolator;

#include "gamebryo/corelibs/nianimation/niquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiRotData>::NiPointer(NiRotData *);
template NiPointer<NiRotData>::~NiPointer();
template NiPointer<NiRotData> & NiPointer<NiRotData>::operator=(NiPointer<NiRotData> const &);
template NiPointer<NiRotData> & NiPointer<NiRotData>::operator=(NiRotData *);
template NiPointer<NiRotData>::operator NiRotData *() const;
template NiRotData * NiPointer<NiRotData>::operator->() const;
template NiRotData * NiPointer<NiRotData>::Acquire(NiRotData *);
template void NiPointer<NiRotData>::Release(NiRotData *);
