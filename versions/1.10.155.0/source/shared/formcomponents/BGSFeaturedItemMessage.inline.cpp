// The inline functions and templates of headers that the original's compiler wrote out for BGSFeaturedItemMessage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSFeaturedItemMessage;

#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

template void TESForm::CopyMember<BGSMessage>(BGSMessage *, BGSMessage *&, TESForm *);
template bool TESForm::InitItemT<BGSMessage>(BGSMessage *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMessage, TESForm::DefaultFormIDResolver<BGSMessage>>(BGSMessage *&, unsigned int &, TESForm *);
template BGSMessage * TESForm::DefaultFormIDResolver<BGSMessage>::operator()(unsigned int &);
