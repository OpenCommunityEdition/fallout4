// The inline functions and templates of headers that the original's compiler wrote out for BGSStandardSoundDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSISoundOutputModel;
class __declspec(dllexport) BGSSoundOutput;
class __declspec(dllexport) BGSStandardSoundDef;
class __declspec(dllexport) BGSSoundDescriptor;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudio.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/bgsstandardsounddef.h"

template bool TESFile::GetChunkDataStruct<BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD>(BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &);
template BSResource::ID && std::move<BSResource::ID &>(BSResource::ID &);
template BSAudioMonitor::Request && std::move<BSAudioMonitor::Request &>(BSAudioMonitor::Request &);
template AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::BSTDerivedCreator();
template AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::~BSTDerivedCreator();
template BSResource::ID const & BSTArray<BSResource::ID, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add(BSResource::ID &&);
template unsigned int BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::Add(BSAudioMonitor::Request &&);
template BGSSoundDescriptor * BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create() const;
template void BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Destroy(BGSSoundDescriptor const *) const;
