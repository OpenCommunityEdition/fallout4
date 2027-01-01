// The inline functions and templates of headers that the original's compiler wrote out for MultiBoundMarkerData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BSMultiBoundAABB;

#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSMultiBoundShape> & NiPointer<BSMultiBoundShape>::operator=(BSMultiBoundShape *);
template BSMultiBoundShape * NiPointer<BSMultiBoundShape>::Acquire(BSMultiBoundShape *);
template void NiPointer<BSMultiBoundShape>::Release(BSMultiBoundShape *);
