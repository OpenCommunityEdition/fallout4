// The inline functions and templates of headers that the original's compiler wrote out for NiControllerSequence.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMultiTargetTransformController;
class __declspec(dllexport) NiTextKeyMatch;
class __declspec(dllexport) NiBlendInterpolator;
class __declspec(dllexport) NiStringPalette;
class __declspec(dllexport) NiSequence;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiControllerManager;
class __declspec(dllexport) BSTreadTransfInterpolator;
class __declspec(dllexport) BSAnimNote;
class __declspec(dllexport) NiInterpController;

#include <new>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsmultitargettreadtransfcontroller.h"
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nianimation/nitextkeymatch.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

template void NiBinaryStreamLoadEnum<NiTimeController::CycleType>(NiBinaryStream &, NiTimeController::CycleType *);
template void NiBinaryStreamSaveEnum<NiTimeController::CycleType>(NiBinaryStream &, NiTimeController::CycleType const &);
template void NiStreamLoadEnum<NiTimeController::CycleType>(NiStream &, NiTimeController::CycleType &);
template void NiStreamSaveEnum<NiTimeController::CycleType>(NiStream &, NiTimeController::CycleType const &);
template NiPointer<BSAnimNote>::NiPointer();
template NiPointer<BSMultiTargetTreadTransfController>::NiPointer(BSMultiTargetTreadTransfController *);
template NiPointer<NiInterpController>::NiPointer(NiPointer<NiInterpController> const &);
template NiPointer<NiInterpController>::NiPointer(NiInterpController *);
template NiPointer<NiInterpolator>::NiPointer(NiPointer<NiInterpolator> const &);
template NiPointer<NiInterpolator>::NiPointer(NiInterpolator *);
template NiPointer<NiInterpolator>::NiPointer();
template NiPointer<NiMultiTargetTransformController>::NiPointer(NiMultiTargetTransformController *);
template NiPointer<NiStringPalette>::NiPointer(NiStringPalette *);
template NiPointer<NiStringPalette>::NiPointer();
template NiPointer<NiTextKeyExtraData>::NiPointer();
template NiTPrimitiveSet<unsigned int>::NiTPrimitiveSet(unsigned int);
template NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::NiTSet(unsigned int);
template NiPointer<BSAnimNote>::~NiPointer();
template NiPointer<BSMultiTargetTreadTransfController>::~NiPointer();
template NiPointer<NiInterpController>::~NiPointer();
template NiPointer<NiInterpolator>::~NiPointer();
template NiPointer<NiMultiTargetTransformController>::~NiPointer();
template NiPointer<NiStringPalette>::~NiPointer();
template NiPointer<NiTextKeyExtraData>::~NiPointer();
template NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::~NiTSet();
template NiPointer<BSAnimNote> & NiPointer<BSAnimNote>::operator=(NiPointer<BSAnimNote> const &);
template NiPointer<BSAnimNote> & NiPointer<BSAnimNote>::operator=(BSAnimNote *);
template NiPointer<BSMultiTargetTreadTransfController> & NiPointer<BSMultiTargetTreadTransfController>::operator=(BSMultiTargetTreadTransfController *);
template NiPointer<NiInterpController> & NiPointer<NiInterpController>::operator=(NiPointer<NiInterpController> const &);
template NiPointer<NiInterpController> & NiPointer<NiInterpController>::operator=(NiInterpController *);
template NiPointer<NiInterpolator> & NiPointer<NiInterpolator>::operator=(NiPointer<NiInterpolator> const &);
template NiPointer<NiInterpolator> & NiPointer<NiInterpolator>::operator=(NiInterpolator *);
template NiPointer<NiMultiTargetTransformController> & NiPointer<NiMultiTargetTransformController>::operator=(NiMultiTargetTransformController *);
template NiPointer<NiStringPalette> & NiPointer<NiStringPalette>::operator=(NiStringPalette *);
template NiPointer<NiTextKeyExtraData> & NiPointer<NiTextKeyExtraData>::operator=(NiPointer<NiTextKeyExtraData> const &);
template NiPointer<NiTextKeyExtraData> & NiPointer<NiTextKeyExtraData>::operator=(NiTextKeyExtraData *);
template struct Emit<NiControllerSequence::IDTag & (NiControllerSequence::IDTag::*)(const NiControllerSequence::IDTag &), &NiControllerSequence::IDTag::operator=>;
template bool NiPointer<BSMultiTargetTreadTransfController>::operator==(BSMultiTargetTreadTransfController *) const;
template bool NiPointer<NiInterpController>::operator==(NiInterpController *) const;
template bool NiPointer<NiInterpolator>::operator==(NiInterpolator *) const;
template bool NiPointer<NiMultiTargetTransformController>::operator==(NiMultiTargetTransformController *) const;
template bool NiPointer<NiInterpController>::operator!=(NiInterpController *) const;
template bool NiPointer<NiInterpolator>::operator!=(NiInterpolator *) const;
template struct EmitConversion<NiPointer<BSAnimNote>, BSAnimNote *>;
template struct EmitConversion<NiPointer<BSMultiTargetTreadTransfController>, BSMultiTargetTreadTransfController *>;
template struct EmitConversion<NiPointer<NiInterpController>, NiInterpController *>;
template struct EmitConversion<NiPointer<NiMultiTargetTransformController>, NiMultiTargetTransformController *>;
template struct EmitConversion<NiPointer<NiStringPalette>, NiStringPalette *>;
template struct EmitConversion<NiPointer<NiTransformController>, NiTransformController *>;
template BSAnimNote * NiPointer<BSAnimNote>::operator->() const;
template BSMultiTargetTreadTransfController * NiPointer<BSMultiTargetTreadTransfController>::operator->() const;
template NiInterpController * NiPointer<NiInterpController>::operator->() const;
template NiInterpolator * NiPointer<NiInterpolator>::operator->() const;
template NiMultiTargetTransformController * NiPointer<NiMultiTargetTransformController>::operator->() const;
template NiTextKeyExtraData * NiPointer<NiTextKeyExtraData>::operator->() const;
template BSAnimNote * NiPointer<BSAnimNote>::Acquire(BSAnimNote *);
template BSMultiTargetTreadTransfController * NiPointer<BSMultiTargetTreadTransfController>::Acquire(BSMultiTargetTreadTransfController *);
template NiInterpController * NiPointer<NiInterpController>::Acquire(NiInterpController *);
template NiInterpolator * NiPointer<NiInterpolator>::Acquire(NiInterpolator *);
template NiMultiTargetTransformController * NiPointer<NiMultiTargetTransformController>::Acquire(NiMultiTargetTransformController *);
template NiStringPalette * NiPointer<NiStringPalette>::Acquire(NiStringPalette *);
template NiTextKeyExtraData * NiPointer<NiTextKeyExtraData>::Acquire(NiTextKeyExtraData *);
template unsigned int NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>::Add(NiPointer<NiControllerSequence> const &);
template void NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::Add(unsigned int const &);
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::Add(NiControllerSequence *const &);
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::AddUnique(NiControllerSequence *const &);
template struct Emit<bool (NiControllerSequence::IDTag::*)(), &NiControllerSequence::IDTag::AreValuesClear>;
template struct Emit<bool (NiControllerSequence::InterpArrayItem::*)(), &NiControllerSequence::InterpArrayItem::AreValuesClear>;
template struct Emit<void (NiControllerSequence::IDTag::*)(), &NiControllerSequence::IDTag::ClearValues>;
template struct Emit<void (NiControllerSequence::InterpArrayItem::*)(), &NiControllerSequence::InterpArrayItem::ClearValues>;
template int NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::Find(unsigned int const &) const;
template int NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::Find(NiControllerSequence *const &) const;
template struct Emit<const BSFixedString & (NiControllerSequence::IDTag::*)() const, &NiControllerSequence::IDTag::GetAVObjectName>;
template char *const & NiTArray<char *, NiTMallocInterface<char *>>::GetAt(unsigned int) const;
template NiPointer<NiTransformController> const & NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>::GetAt(unsigned int) const;
template struct Emit<const BSFixedString & (NiControllerSequence::IDTag::*)() const, &NiControllerSequence::IDTag::GetCtlrID>;
template struct Emit<const BSFixedString & (NiControllerSequence::IDTag::*)() const, &NiControllerSequence::IDTag::GetCtlrType>;
template struct Emit<const BSFixedString & (NiControllerSequence::IDTag::*)() const, &NiControllerSequence::IDTag::GetInterpolatorID>;
template struct Emit<const BSFixedString & (NiControllerSequence::IDTag::*)() const, &NiControllerSequence::IDTag::GetPropertyType>;
template unsigned int NiTArray<char *, NiTMallocInterface<char *>>::GetSize() const;
template unsigned int NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::GetSize() const;
template struct Emit<bool (NiControllerSequence::IDTag::*)(), &NiControllerSequence::IDTag::IsTransformController>;
template struct Emit<bool (NiControllerSequence::IDTag::*)(), &NiControllerSequence::IDTag::IsTreadController>;
template void NiTSet<unsigned int, NiTMallocInterface<unsigned int>>::Realloc(unsigned int);
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *>>::Realloc(unsigned int);
template void NiPointer<BSAnimNote>::Release(BSAnimNote *);
template void NiPointer<BSMultiTargetTreadTransfController>::Release(BSMultiTargetTreadTransfController *);
template void NiPointer<NiInterpController>::Release(NiInterpController *);
template void NiPointer<NiInterpolator>::Release(NiInterpolator *);
template void NiPointer<NiMultiTargetTransformController>::Release(NiMultiTargetTransformController *);
template void NiPointer<NiStringPalette>::Release(NiStringPalette *);
template void NiPointer<NiTextKeyExtraData>::Release(NiTextKeyExtraData *);
template struct Emit<void (NiControllerSequence::IDTag::*)(const BSFixedString &), &NiControllerSequence::IDTag::SetAVObjectName>;
template void NiTFlags<unsigned char, NiBlendInterpolator>::SetBit(bool, unsigned char);
template struct Emit<void (NiControllerSequence::IDTag::*)(const BSFixedString &), &NiControllerSequence::IDTag::SetCtlrID>;
template struct Emit<void (NiControllerSequence::IDTag::*)(const BSFixedString &), &NiControllerSequence::IDTag::SetCtlrType>;
template struct Emit<void (NiControllerSequence::IDTag::*)(const BSFixedString &), &NiControllerSequence::IDTag::SetInterpolatorID>;
template struct Emit<void (NiControllerSequence::IDTag::*)(const BSFixedString &), &NiControllerSequence::IDTag::SetPropertyType>;
template NiInterpolator * NiPointer<NiInterpolator>::getPtr() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const NiControllerSequence::IDTag & a0) { ::new (p) NiControllerSequence::IDTag(a0); }
void EmitCall2(void *p, const BSFixedString & a0, const BSFixedString & a1, const BSFixedString & a2, const BSFixedString & a3, const BSFixedString & a4) { ::new (p) NiControllerSequence::IDTag(a0, a1, a2, a3, a4); }
void EmitCall3(void *p) { ::new (p) NiControllerSequence::InterpArrayItem(); }
#pragma inline_depth()
