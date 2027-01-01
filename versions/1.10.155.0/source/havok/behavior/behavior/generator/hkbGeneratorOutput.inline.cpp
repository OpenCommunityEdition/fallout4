// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorOutput.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkVector4f * hkAllocate<hkVector4f>(int, int);
template hkEnum<hkbGeneratorOutput::TrackTypes, signed char>::hkEnum(hkbGeneratorOutput::TrackTypes);
template hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::hkFlags(signed char);

template hkbGeneratorOutputUtils::TrackInfo * hkAllocateStack<hkbGeneratorOutputUtils::TrackInfo>(int, char const *);
template void hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>(hkbGeneratorOutputUtils::TrackInfo *, int);
template hkFixedArray<hkbGeneratorOutputUtils::TrackInfo>::hkFixedArray();
template hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkbGeneratorOutputUtils::TrackInfo *>::hkPadSpu();
template hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::~hkLocalBuffer();
template void hkPadSpu<hkbGeneratorOutputUtils::TrackInfo *>::operator=(hkbGeneratorOutputUtils::TrackInfo *);
template struct EmitConversion<hkPadSpu<hkbGeneratorOutputUtils::TrackInfo *>, hkbGeneratorOutputUtils::TrackInfo *>;
template hkbGeneratorOutputUtils::TrackInfo * hkFixedArray<hkbGeneratorOutputUtils::TrackInfo>::begin();
template hkbGeneratorOutputUtils::TrackInfo * hkPadSpu<hkbGeneratorOutputUtils::TrackInfo *>::val() const;
