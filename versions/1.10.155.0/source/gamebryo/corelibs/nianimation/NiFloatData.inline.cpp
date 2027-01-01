// The inline functions and templates of headers that the original's compiler wrote out for NiFloatData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAnimationKey;
class __declspec(dllexport) NiFloatKey;

#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoadEnum<NiAnimationKey::KeyType>(NiBinaryStream &, NiAnimationKey::KeyType *);
template void NiBinaryStreamSaveEnum<NiAnimationKey::KeyType>(NiBinaryStream &, NiAnimationKey::KeyType const &);
template void NiStreamLoadEnum<NiAnimationKey::KeyType>(NiStream &, NiAnimationKey::KeyType &);
template void NiStreamSaveEnum<NiAnimationKey::KeyType>(NiStream &, NiAnimationKey::KeyType const &);
template NiPointer<NiFloatData>::NiPointer(NiFloatData *);
template NiPointer<NiFloatData>::~NiPointer();
template NiPointer<NiFloatData> & NiPointer<NiFloatData>::operator=(NiPointer<NiFloatData> const &);
template NiFloatData * NiPointer<NiFloatData>::operator->() const;
template NiFloatData * NiPointer<NiFloatData>::Acquire(NiFloatData *);
template void NiPointer<NiFloatData>::Release(NiFloatData *);
template NiObject * NiPointer<NiObject>::getPtr() const;
