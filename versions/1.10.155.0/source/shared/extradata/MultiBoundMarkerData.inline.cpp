// The inline functions and templates of headers that the original's compiler wrote out for MultiBoundMarkerData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BSMultiBoundAABB;
#ifdef BETAVERSION
class __declspec(dllexport) MultiBoundMarkerData;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiProperty;
#endif

#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "shared/extradata/multiboundmarkerdata.h"
#endif

template NiPointer<BSMultiBoundShape> & NiPointer<BSMultiBoundShape>::operator=(BSMultiBoundShape *);
template BSMultiBoundShape * NiPointer<BSMultiBoundShape>::Acquire(BSMultiBoundShape *);
template void NiPointer<BSMultiBoundShape>::Release(BSMultiBoundShape *);

#ifdef BETAVERSION
template NiPointer<NiAlphaProperty>::NiPointer(NiAlphaProperty *);
template NiTFlags<unsigned short, NiProperty>::NiTFlags<unsigned short, NiProperty>();
template NiPointer<NiAlphaProperty>::~NiPointer<NiAlphaProperty>();
template NiTFlags<unsigned short, NiProperty> & NiTFlags<unsigned short, NiProperty>::operator=(unsigned short const &);
template NiPointer<NiAlphaProperty>::operator NiAlphaProperty *() const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::operator->() const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::Acquire(NiAlphaProperty *);
template void NiPointer<NiAlphaProperty>::Release(NiAlphaProperty *);
template void NiTFlags<unsigned short, NiProperty>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiProperty>::SetField(unsigned short, unsigned short, unsigned short);
#endif
