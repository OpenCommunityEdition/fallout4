// The inline functions and templates of headers that the original's compiler wrote out for NiTransformInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiQuatTransform;
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) NiTransformData;
class __declspec(dllexport) NiPosKey;
class __declspec(dllexport) NiTransformInterpolator;
class __declspec(dllexport) NiRotKey;

#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiTransformData>::NiPointer(NiTransformData *);
template NiPointer<NiTransformData>::~NiPointer();
template NiPointer<NiTransformData> & NiPointer<NiTransformData>::operator=(NiPointer<NiTransformData> const &);
template NiPointer<NiTransformData> & NiPointer<NiTransformData>::operator=(NiTransformData *);
template NiTransformData * NiPointer<NiTransformData>::Acquire(NiTransformData *);
template void NiPointer<NiTransformData>::Release(NiTransformData *);
