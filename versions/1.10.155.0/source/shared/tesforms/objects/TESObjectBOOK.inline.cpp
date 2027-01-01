// The inline functions and templates of headers that the original's compiler wrote out for TESObjectBOOK.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectstat.h"

template bool TESForm::InitItemT<TESObjectSTAT>(TESObjectSTAT *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectSTAT>(TESObjectSTAT *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectSTAT, TESForm::DefaultFormIDResolver<TESObjectSTAT>>(TESObjectSTAT *&, unsigned int &, TESForm *);
template TESObjectSTAT * TESForm::DefaultFormIDResolver<TESObjectSTAT>::operator()(unsigned int &);
