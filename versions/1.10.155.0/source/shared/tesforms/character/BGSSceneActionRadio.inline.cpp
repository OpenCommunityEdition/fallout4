// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionRadio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESTopic;
class __declspec(dllexport) BGSSceneActionRadio;
class __declspec(dllexport) BGSScene;

#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneactionradio.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

template bool TESForm::InitItemT<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSSoundDescriptorForm, TESForm::DefaultFormIDResolver<BGSSoundDescriptorForm>>(BGSSoundDescriptorForm *&, unsigned int &, TESForm *);
template bool BGSLoadGameBuffer::LoadFormID<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *&);
template BGSSoundDescriptorForm * TESForm::DefaultFormIDResolver<BGSSoundDescriptorForm>::operator()(unsigned int &);
