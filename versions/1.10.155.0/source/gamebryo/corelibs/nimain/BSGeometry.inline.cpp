// The inline functions and templates of headers that the original's compiler wrote out for BSGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiBound;
#ifdef BETAVERSION
class __declspec(dllexport) BSDynPosData;
namespace BSSkin { class __declspec(dllexport) Instance; }
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) NiSkinInstance;
#endif

#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/bsdynposdata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void NiBinaryStreamLoad<unsigned __int64>(NiBinaryStream &, unsigned __int64 *, unsigned int);
template void NiBinaryStreamSave<unsigned __int64>(NiBinaryStream &, unsigned __int64 const *, unsigned int);
template void NiStreamLoadBinary<unsigned __int64>(NiStream &, unsigned __int64 &);
template void NiStreamSaveBinary<unsigned __int64>(NiStream &, unsigned __int64 const &);
template NiPointer<BSSkin::Instance>::NiPointer();
template NiPointer<NiProperty>::NiPointer();
template NiPointer<BSSkin::Instance>::~NiPointer();
template BSSkin::Instance * NiPointer<BSSkin::Instance>::operator->() const;

#ifdef BETAVERSION
template NiPointer<BSSkin::Instance>::NiPointer(BSSkin::Instance *);
template NiPointer<NiSkinInstance>::NiPointer(NiSkinInstance *);
template NiPointer<NiSkinInstance>::~NiPointer();
template struct EmitConversion<NiPointer<NiSkinPartition>, NiSkinPartition *>;
template NiSkinInstance * NiPointer<NiSkinInstance>::operator->() const;
template NiSkinInstance & NiPointer<NiSkinInstance>::operator*() const;
template NiSkinInstance * NiPointer<NiSkinInstance>::Acquire(NiSkinInstance *);
template void NiPointer<NiSkinInstance>::Release(NiSkinInstance *);
template BSSkin::Instance * NiPointer<BSSkin::Instance>::getPtr() const;
#endif
