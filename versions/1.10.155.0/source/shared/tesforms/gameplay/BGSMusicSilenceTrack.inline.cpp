// The inline functions and templates of headers that the original's compiler wrote out for BGSMusicSilenceTrack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMusicSilenceTrack;

#include "bsmusic/bsimusictrack.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/tesforms/gameplay/bgsmusicsilencetrack.h"

template AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>(unsigned int const &);
template BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::BSTDerivedCreator();
template AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::~AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>();
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::~AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>();
template BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::~BSTDerivedCreator();
template void BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::Destroy(BSIMusicTrack const *) const;
