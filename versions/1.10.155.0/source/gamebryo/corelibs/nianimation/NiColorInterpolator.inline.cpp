// The inline functions and templates of headers that the original's compiler wrote out for NiColorInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColorData;
class __declspec(dllexport) NiColorInterpolator;

#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiColorData> & NiPointer<NiColorData>::operator=(NiColorData *);
template NiPointer<NiColorData>::operator NiColorData *() const;
