// The inline functions and templates of headers that the original's compiler wrote out for BGSCraftingUseSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSAudio { struct __declspec(dllexport) SoundResolver; }
class __declspec(dllexport) BGSCraftingUseSound;

#include "shared/audio/bgsaudio.h"
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

template void TESForm::CopyMember<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *, BGSSoundDescriptorForm *&, TESForm *);
template BGSCraftingUseSound * TESForm::GetFormComponentT<BGSCraftingUseSound>();
template bool TESForm::InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(BGSSoundDescriptorForm *&, unsigned int &, TESForm *);
