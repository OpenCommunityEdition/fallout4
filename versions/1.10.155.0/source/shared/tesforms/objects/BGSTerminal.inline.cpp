// The inline functions and templates of headers that the original's compiler wrote out for BGSTerminal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsnote.h"

template bool TESForm::InitItemT<BGSNote>(BGSNote *&, unsigned int &);
template bool TESForm::InitItemT<BGSNote>(BGSNote *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSNote, TESForm::DefaultFormIDResolver<BGSNote>>(BGSNote *&, unsigned int &, TESForm *);
template BGSNote * TESForm::DefaultFormIDResolver<BGSNote>::operator()(unsigned int &);
