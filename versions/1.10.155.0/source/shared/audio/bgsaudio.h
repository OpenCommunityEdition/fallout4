#pragma once
#include "bsresource/bsresourceutil.h"

class BGSKeyword;
class BGSSoundDescriptorForm;
namespace BGSAudio { class FXContext; class MusicContext; }

namespace BGSAudio {

BGSSoundDescriptorForm *GetSoundDescriptor(const char *apEditorID);
BGSSoundDescriptorForm *GetSoundDescriptor(unsigned int auiID);
unsigned int GetSoundKeywordPriority(const BGSKeyword &arKeyword);

struct SoundResolver {
    BGSSoundDescriptorForm * operator()(unsigned int & auiID) { return GetSoundDescriptor(auiID); }
};

class FXContext : public BSResource::NameContext {
    FXContext(const BGSAudio::FXContext & apNameText);
public:
    FXContext(const char * apNameText);
private:
    BGSAudio::FXContext & operator=(const BGSAudio::FXContext &);
};

class MusicContext : public BSResource::NameContext {
    MusicContext(const BGSAudio::MusicContext & apNameText);
public:
    MusicContext(const char * apNameText);
private:
    BGSAudio::MusicContext & operator=(const BGSAudio::MusicContext &);
};

}  // namespace BGSAudio
