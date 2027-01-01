#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitexturedefs.h"

class NiTexture;
template <class T> class NiPointer;
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

namespace BSTextureDB {

namespace `anonymous-namespace' {

class NiTextureDBForwarded : public ITextureDB {
public:
    virtual void SetTexture(NiTexture *);
    virtual bool GetTexture(const char *, NiPointer<NiTexture> &);
    virtual void Demand(const char *, NiPointer<NiTexture> &, bool, bool, NITEXTURE_READ_LEVEL, bool, bool, bool);
};

class OnShutdownFunctor {
public:
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &) const;
};

}  // namespace `anonymous-namespace'

}  // namespace BSTextureDB
