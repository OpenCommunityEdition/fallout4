// The inline functions and templates of headers that the original's compiler wrote out for BSPSysScaleModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPSysScaleModifier;

#include "bsmain/bspsysscalemodifier.h"
#include "bsmain/bstablecurve.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSTableCurve>::NiPointer(BSTableCurve *);
template NiPointer<BSTableCurve>::~NiPointer<BSTableCurve>();
template NiPointer<BSTableCurve> & NiPointer<BSTableCurve>::operator=(NiPointer<BSTableCurve> const &);
template NiPointer<BSTableCurve> & NiPointer<BSTableCurve>::operator=(BSTableCurve *);
template bool NiPointer<BSTableCurve>::operator==(NiPointer<BSTableCurve> const &) const;
template BSTableCurve * NiPointer<BSTableCurve>::operator->() const;
template BSTableCurve * NiPointer<BSTableCurve>::Acquire(BSTableCurve *);
template void NiPointer<BSTableCurve>::Release(BSTableCurve *);
