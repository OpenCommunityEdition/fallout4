// The inline functions and templates of headers that the original's compiler wrote out for hknpMassPropertiesViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkDisplayBox;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/shape/hkdisplaybox.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

#ifdef BETAVERSION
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
template hkPadSpu<hkDisplayGeometry **>::operator hkDisplayGeometry **() const;
template hkPadSpu<hkDisplayBox *>::operator hkDisplayBox *() const;
template hkDisplayGeometry ** hkFixedArray<hkDisplayGeometry *>::begin();
template hkDisplayGeometry ** hkPadSpu<hkDisplayGeometry **>::val() const;
template hkDisplayBox * hkPadSpu<hkDisplayBox *>::val() const;
#endif
