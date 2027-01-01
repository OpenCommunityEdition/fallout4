// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorOutputUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkbGeneratorPartitionInfo;

#include <xmmintrin.h>
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
float (*phkMath_min2_float_bool)(float, bool) = &hkMath::min2<float, bool>;
template signed char * hkAllocateStack<signed char>(int, char const *);
template void hkDeallocateStack<signed char>(signed char *, int);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)2>(hkSimdFloat32 const &);
template hkFixedArray<signed char>::hkFixedArray();
template hkLocalBuffer<signed char>::hkLocalBuffer(int, char const *);
template hkPadSpu<signed char *>::hkPadSpu();
template hkLocalBuffer<signed char>::~hkLocalBuffer();
template void hkPadSpu<signed char *>::operator=(signed char *);
template signed char & hkFixedArray<signed char>::operator[](int);
template struct EmitConversion<hkEnum<hkbGeneratorOutput::TrackTypes, signed char>, hkbGeneratorOutput::TrackTypes>;
template struct EmitConversion<hkPadSpu<signed char *>, signed char *>;
template struct Emit<signed char * (hkbGeneratorOutput::Track::*)() const, &hkbGeneratorOutput::Track::accessIndices>;
template signed char * hkFixedArray<signed char>::begin();
template struct Emit<int (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getElementSizeBytes>;
template struct Emit<const hkbGeneratorOutput::TrackHeader * (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getTrackHeader>;
template struct Emit<hkbGeneratorOutput::TrackTypes (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getType>;
template struct Emit<bool (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::isPalette>;
template struct Emit<bool (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::isSparse>;
template void hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::orWith(signed char);
template struct Emit<void (hkbGeneratorOutput::Track::*)(float), &hkbGeneratorOutput::Track::setOnFraction>;
template signed char * hkPadSpu<signed char *>::val() const;
