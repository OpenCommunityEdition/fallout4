// The inline functions and templates of headers that the original's compiler wrote out for NiObjectNET.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiExtraDataContainer;
class __declspec(dllexport) NiObjectNET;

#include "bscore/bscoreutils.h"
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

template void BSSwap<NiExtraDataContainer *>(NiExtraDataContainer *&, NiExtraDataContainer *&);
template NiExtraDataContainer *&& std::move<NiExtraDataContainer *&>(NiExtraDataContainer *&);
template NiPointer<NiTimeController>::NiPointer(NiTimeController *);
template NiPointer<NiTimeController>::NiPointer();
template NiPointer<NiTimeController>::~NiPointer();
template bool NiPointer<NiTimeController>::operator==(NiTimeController *) const;
template NiTimeController * NiPointer<NiTimeController>::operator->() const;
template BSStaticStringT<256> & BSStaticStringT<256>::operator+=(char const *);
template BSStringT<char, 256, ::FixedLengthMemoryManagementPol> & BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template unsigned __int64 BSStringT<char, 256, ::FixedLengthMemoryManagementPol>::QLength() const;

#ifdef BETAVERSION
template NiPointer<NiExtraData>::NiPointer(NiPointer<NiExtraData> const &);
#endif
