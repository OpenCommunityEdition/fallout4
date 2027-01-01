// The inline functions and templates of headers that the original's compiler wrote out for hknpBodyQualityLibrary.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBodyQualityLibrary;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"

template hkSignal1<hknpBodyQualityId>::hkSignal1(char const *);
template hkSignal1<hknpBodyQualityId>::~hkSignal1();
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::clear(unsigned int);
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::orWith(unsigned int);
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::setWithMask(unsigned int, unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpBodyQualityLibrary::QualityModifiedSignal(); }
#pragma inline_depth()
