// The inline functions and templates of headers that the original's compiler wrote out for BSBipNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiMultiTargetTransformController;
class __declspec(dllexport) NiQuatTransform;
class __declspec(dllexport) NiAVObject;

#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

template bool NiTFlags<unsigned short, NiTimeController>::GetBit(unsigned short) const;
