// The inline functions and templates of headers that the original's compiler wrote out for NiBoolInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBoolData;
class __declspec(dllexport) NiBoolKey;
class __declspec(dllexport) NiBoolInterpolator;

#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiBoolData> & NiPointer<NiBoolData>::operator=(NiBoolData *);
template NiPointer<NiBoolData>::operator NiBoolData *() const;
