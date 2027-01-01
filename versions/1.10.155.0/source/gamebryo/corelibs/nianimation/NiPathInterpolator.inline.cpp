// The inline functions and templates of headers that the original's compiler wrote out for NiPathInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPosData;
class __declspec(dllexport) NiPathInterpolator;
class __declspec(dllexport) NiPosKey;
class __declspec(dllexport) NiAnimationKey;
class __declspec(dllexport) NiQuatTransform;

#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nipathinterpolator.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void NiBinaryStreamLoad<short>(NiBinaryStream &, short *, unsigned int);
template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiPathInterpolator>>(NiBinaryStream &, NiTFlags<unsigned short, NiPathInterpolator> *, unsigned int);
template void NiBinaryStreamLoadEnum<NiPathInterpolator::BankDir>(NiBinaryStream &, NiPathInterpolator::BankDir *);
template void NiBinaryStreamSave<short>(NiBinaryStream &, short const *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiPathInterpolator>>(NiBinaryStream &, NiTFlags<unsigned short, NiPathInterpolator> const *, unsigned int);
template void NiBinaryStreamSaveEnum<NiPathInterpolator::BankDir>(NiBinaryStream &, NiPathInterpolator::BankDir const &);
template void NiStreamLoadBinary<short>(NiStream &, short &);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiPathInterpolator>>(NiStream &, NiTFlags<unsigned short, NiPathInterpolator> &);
template void NiStreamLoadEnum<NiPathInterpolator::BankDir>(NiStream &, NiPathInterpolator::BankDir &);
template void NiStreamSaveBinary<short>(NiStream &, short const &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiPathInterpolator>>(NiStream &, NiTFlags<unsigned short, NiPathInterpolator> const &);
template void NiStreamSaveEnum<NiPathInterpolator::BankDir>(NiStream &, NiPathInterpolator::BankDir const &);
template NiPointer<NiPosData>::NiPointer(NiPosData *);
template NiTFlags<unsigned short, NiPathInterpolator>::NiTFlags();
template NiPointer<NiPosData>::~NiPointer();
template NiPointer<NiPosData> & NiPointer<NiPosData>::operator=(NiPosData *);
template NiTFlags<unsigned short, NiPathInterpolator> & NiTFlags<unsigned short, NiPathInterpolator>::operator=(unsigned short const &);
template struct EmitConversion<NiPointer<NiPosData>, NiPosData *>;
template NiPosData * NiPointer<NiPosData>::operator->() const;
template NiPosData * NiPointer<NiPosData>::Acquire(NiPosData *);
template bool NiTFlags<unsigned short, NiPathInterpolator>::GetBit(unsigned short) const;
template void NiPointer<NiPosData>::Release(NiPosData *);
template void NiTFlags<unsigned short, NiPathInterpolator>::SetBit(bool, unsigned short);
