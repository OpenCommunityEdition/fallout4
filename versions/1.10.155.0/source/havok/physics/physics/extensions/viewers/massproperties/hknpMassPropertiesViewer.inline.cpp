// The inline functions and templates of headers that the original's compiler wrote out for hknpMassPropertiesViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayBox;
class __declspec(dllexport) hknpMassPropertiesViewer;
class __declspec(dllexport) hknpViewer;

#include <xmmintrin.h>
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/shape/hkdisplaybox.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
template hkDisplayGeometry ** hkAllocateStack<hkDisplayGeometry *>(int, char const *);
template hkDisplayBox * hkAllocateStack<hkDisplayBox>(int, char const *);
template void hkDeallocateStack<hkDisplayGeometry *>(hkDisplayGeometry **, int);
template void hkDeallocateStack<hkDisplayBox>(hkDisplayBox *, int);
template hkFixedArray<hkDisplayGeometry *>::hkFixedArray();
template hkFixedArray<hkDisplayBox>::hkFixedArray();
template hkLocalBuffer<hkDisplayGeometry *>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkDisplayBox>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkDisplayGeometry **>::hkPadSpu();
template hkPadSpu<hkDisplayBox *>::hkPadSpu();
template hkLocalBuffer<hkDisplayGeometry *>::~hkLocalBuffer();
template hkLocalBuffer<hkDisplayBox>::~hkLocalBuffer();
template void hkPadSpu<hkDisplayGeometry **>::operator=(hkDisplayGeometry **);
template void hkPadSpu<hkDisplayBox *>::operator=(hkDisplayBox *);
template hkDisplayGeometry *& hkFixedArray<hkDisplayGeometry *>::operator[](int);
template hkDisplayBox & hkFixedArray<hkDisplayBox>::operator[](int);
template struct EmitConversion<hkPadSpu<hkDisplayGeometry **>, hkDisplayGeometry **>;
template struct EmitConversion<hkPadSpu<hkDisplayBox *>, hkDisplayBox *>;
template hkDisplayGeometry ** hkFixedArray<hkDisplayGeometry *>::begin();
template hkDisplayGeometry ** hkPadSpu<hkDisplayGeometry **>::val() const;
template hkDisplayBox * hkPadSpu<hkDisplayBox *>::val() const;
