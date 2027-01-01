// The inline functions and templates of headers that the original's compiler wrote out for BGSCharacterTint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bsbasicstreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/gameplay/bgscolorform.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BGSCharacterTint::BlendOp>(BGSCharacterTint::BlendOp &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<unsigned short>(unsigned short);
template bool TESForm::InitItemT<BGSColorForm>(BGSColorForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSColorForm, TESForm::DefaultFormIDResolver<BGSColorForm>>(BGSColorForm *&, unsigned int &, TESForm *);
template BGSColorForm * TESForm::DefaultFormIDResolver<BGSColorForm>::operator()(unsigned int &);
