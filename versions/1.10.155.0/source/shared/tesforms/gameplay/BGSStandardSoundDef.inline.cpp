// The inline functions and templates of headers that the original's compiler wrote out for BGSStandardSoundDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSStandardSoundDef;

#include "bsaudio/bsaudio.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgsstandardsounddef.h"

template bool TESFile::GetChunkDataStruct<BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD>(BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &);
template BSResource::ID && std::move<BSResource::ID &>(BSResource::ID &);
template BSAudioMonitor::Request && std::move<BSAudioMonitor::Request &>(BSAudioMonitor::Request &);
template AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>(unsigned int const &);
template BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::BSTDerivedCreator();
template AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::~AutoRegisterCreator<BGSStandardSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>();
template AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>::~AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>();
template BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::~BSTDerivedCreator();
template BSResource::ID const & BSTArray<BSResource::ID, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add(BSResource::ID &&);
template unsigned int BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::Add(BSAudioMonitor::Request &&);
template BGSSoundDescriptor * BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create() const;
template void BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Destroy(BGSSoundDescriptor const *) const;
