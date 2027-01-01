// The inline functions and templates of headers that the original's compiler wrote out for BSMultiBound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiBound;

#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSMultiBoundShape>::NiPointer<BSMultiBoundShape>();
template NiPointer<BSMultiBoundShape>::~NiPointer<BSMultiBoundShape>();
template bool NiPointer<BSMultiBoundShape>::operator==(NiPointer<BSMultiBoundShape> const &) const;
