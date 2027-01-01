#pragma once
#include "bsresource/bsresourceutil.h"

class BGSSoundDescriptorForm;
namespace BGSAudio { class FXContext; class MusicContext; }

namespace BGSAudio {

struct SoundResolver {
    BGSSoundDescriptorForm * operator()(unsigned int & auiID);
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
