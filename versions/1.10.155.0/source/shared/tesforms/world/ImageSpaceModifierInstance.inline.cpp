// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceModifierInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ImageSpaceModifierInstance;
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) ImageSpaceModifierInstanceForm;
class __declspec(dllexport) NiObject;

#include "bscore/bssimplelist.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/imagespacemodifierinstance.local.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::BSSimpleList(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<ImageSpaceModifierInstance>::NiPointer(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<ImageSpaceModifierInstance> & NiPointer<ImageSpaceModifierInstance>::operator=(ImageSpaceModifierInstance *);
template bool NiPointer<ImageSpaceModifierInstance>::operator==(ImageSpaceModifierInstance *) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(NiPointer<ImageSpaceModifierInstance> const &) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(ImageSpaceModifierInstance *) const;
template struct EmitConversion<NiPointer<ImageSpaceModifierInstance>, ImageSpaceModifierInstance *>;
template void BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::AddTail(NiPointer<ImageSpaceModifierInstance> const &, BSSimpleList<NiPointer<ImageSpaceModifierInstance>> * (*)(NiPointer<ImageSpaceModifierInstance>, void *), void *);
template NiPointer<ImageSpaceModifierInstance> const & BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::GetItem() const;
template BSSimpleList<NiPointer<ImageSpaceModifierInstance>> * BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::GetNext() const;
template bool BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::IsEmpty() const;
template void BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::Remove(NiPointer<ImageSpaceModifierInstance> const &, void (*)(BSSimpleList<NiPointer<ImageSpaceModifierInstance>> *, void *), void *);
