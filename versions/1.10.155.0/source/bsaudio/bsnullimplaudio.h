#pragma once
#include "bsaudio/bsaudio.h"

class BSFixedString;
class BSGameSound;
namespace BSResource { struct ID; }

class BSNullImplAudio : public BSAudio {
public:
    virtual bool Init();
    virtual void Shutdown();
    virtual BSGameSound * GetGameSound(const BSResource::ID & arFile);
    virtual void ReleaseGameSound(BSGameSound * apSound);
    virtual const BSFixedString & GetSystemName();
    static const BSFixedString & GetNullImplSystemName();
};
