// The inline functions and templates of headers that the original's compiler wrote out for BGSPreviewTransform.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPreviewTransform;

#include "shared/formcomponents/bgspreviewtransform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgstransform.h"

template void TESForm::CopyMember<BGSTransform>(BGSTransform *, BGSTransform *&, TESForm *);
template bool TESForm::InitItemT<BGSTransform>(BGSTransform *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSTransform, TESForm::DefaultFormIDResolver<BGSTransform>>(BGSTransform *&, unsigned int &, TESForm *);
template BGSTransform * TESForm::DefaultFormIDResolver<BGSTransform>::operator()(unsigned int &);
