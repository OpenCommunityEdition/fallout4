// The inline functions and templates of headers that the original's compiler wrote out for NiOldAnimationConverter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPathController;
class __declspec(dllexport) NiLookAtController;
class __declspec(dllexport) NiFloatController;
class __declspec(dllexport) NiTransformInterpolator;
class __declspec(dllexport) NiLookAtInterpolator;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiFloatInterpolator;
class __declspec(dllexport) NiPoint3Interpolator;

#include "gamebryo/corelibs/nianimation/nifloatcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

template NiPointer<NiTransformController>::NiPointer(NiTransformController *);
template NiPointer<NiTransformController>::~NiPointer();
template NiPointer<NiTransformController> & NiPointer<NiTransformController>::operator=(NiTransformController *);
template bool NiPointer<NiTransformController>::operator==(NiTransformController *) const;
template NiTransformController * NiPointer<NiTransformController>::operator->() const;
template NiTransformController * NiPointer<NiTransformController>::Acquire(NiTransformController *);
template bool NiTFlags<unsigned short, NiLookAtController>::GetBit(unsigned short) const;
template bool NiTFlags<unsigned short, NiPathController>::GetBit(unsigned short) const;
template unsigned short NiTFlags<unsigned short, NiLookAtController>::GetField(unsigned short, unsigned short) const;
template void NiPointer<NiTransformController>::Release(NiTransformController *);
template void NiTFlags<unsigned short, NiLookAtInterpolator>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiLookAtInterpolator>::SetField(unsigned short, unsigned short, unsigned short);
