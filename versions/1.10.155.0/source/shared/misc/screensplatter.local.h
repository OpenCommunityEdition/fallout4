#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"

class NiTexture;
class ScreenSplatterTextureManager;
template <class T> class NiPointer;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class ScreenSplatterTextureManager : public BSTSingletonImplicit<ScreenSplatterTextureManager> {
public:
    ScreenSplatterTextureManager();
    void Begin();
    void Update();
    void ReleaseAll();
private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];  // 0x0
    bool bComplete[3];  // 0x18
};
