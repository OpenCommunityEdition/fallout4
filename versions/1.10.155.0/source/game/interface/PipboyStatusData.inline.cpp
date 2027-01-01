// The inline functions and templates of headers that the original's compiler wrote out for PipboyStatusData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace LoadingStatusChanged { struct __declspec(dllexport) Event; }

#include "bscore/bstsingleton.h"
#include "game/ai/camera/playercamera.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "shared/fileio/tes.h"

template PipboyPrimitiveValue<float> & PipboyArray::CreateElement<float>(float);
template PipboyPrimitiveValue<float> * PipboyArray::GetElement<PipboyPrimitiveValue<float>>(unsigned int);
template bool BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInitialized();
