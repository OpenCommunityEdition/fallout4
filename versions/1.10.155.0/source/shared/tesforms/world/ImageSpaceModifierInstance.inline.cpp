// The inline functions and templates of headers that the original's compiler wrote out for ImageSpaceModifierInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) ImageSpaceModifierInstanceForm;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) ImageSpaceModifierInstance;

#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template NiPointer<ImageSpaceModifierInstance>::NiPointer(NiPointer<ImageSpaceModifierInstance> const &);
template NiPointer<ImageSpaceModifierInstance> & NiPointer<ImageSpaceModifierInstance>::operator=(ImageSpaceModifierInstance *);
template bool NiPointer<ImageSpaceModifierInstance>::operator==(ImageSpaceModifierInstance *) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(NiPointer<ImageSpaceModifierInstance> const &) const;
template bool NiPointer<ImageSpaceModifierInstance>::operator!=(ImageSpaceModifierInstance *) const;
