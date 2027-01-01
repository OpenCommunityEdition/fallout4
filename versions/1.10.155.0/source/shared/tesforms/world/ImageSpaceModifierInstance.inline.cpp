// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceModifierInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) ImageSpaceModifierInstanceForm;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) ImageSpaceModifierInstance;

#include "bscore/bssimplelist.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::BSSimpleList(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<ImageSpaceModifierInstance>::NiPointer(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<ImageSpaceModifierInstance> & NiPointer<ImageSpaceModifierInstance>::operator=(ImageSpaceModifierInstance *);
template bool NiPointer<ImageSpaceModifierInstance>::operator==(ImageSpaceModifierInstance *) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(NiPointer<ImageSpaceModifierInstance> const &) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(ImageSpaceModifierInstance *) const;
template NiPointer<ImageSpaceModifierInstance>::operator ImageSpaceModifierInstance *() const;
template void BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::AddTail(NiPointer<ImageSpaceModifierInstance> const &, BSSimpleList<NiPointer<ImageSpaceModifierInstance>> * (*)(NiPointer<ImageSpaceModifierInstance>, void *), void *);
template NiPointer<ImageSpaceModifierInstance> const & BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::GetItem() const;
template BSSimpleList<NiPointer<ImageSpaceModifierInstance>> * BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::GetNext() const;
template bool BSSimpleList<NiPointer<ImageSpaceModifierInstance>>::IsEmpty() const;
