// The inline functions and templates of headers that the original's compiler wrote out for BGSForcedLocRefType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSForcedLocRefType;

#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/bgslocationreftype.h"

template void TESForm::CopyMember<BGSLocationRefType>(BGSLocationRefType *, BGSLocationRefType *&, TESForm *);
template bool TESForm::InitItemT<BGSLocationRefType>(BGSLocationRefType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSLocationRefType, TESForm::DefaultFormIDResolver<BGSLocationRefType>>(BGSLocationRefType *&, unsigned int &, TESForm *);
template BGSLocationRefType * TESForm::DefaultFormIDResolver<BGSLocationRefType>::operator()(unsigned int &);
