// The inline functions and templates of headers that the original's compiler wrote out for hknpBodyQualityLibrary.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBodyQualityLibrary;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"

template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::clear(unsigned int);
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::orWith(unsigned int);
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::setWithMask(unsigned int, unsigned int);
