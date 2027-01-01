#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"

class NiBinaryStream;
class NiNode;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BSModelDB {

namespace `anonymous-namespace' {

struct OutputModelInfoFunctor {
private:
    OutputModelInfoFunctor(const BSModelDB::`anonymous-namespace'::OutputModelInfoFunctor &);
    OutputModelInfoFunctor();
public:
    OutputModelInfoFunctor(NiBinaryStream *, unsigned int);
    ~OutputModelInfoFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &);
private:
    const BSModelDB::`anonymous-namespace'::OutputModelInfoFunctor & operator=(const BSModelDB::`anonymous-namespace'::OutputModelInfoFunctor &);
    NiBinaryStream * pStream;  // 0x0
    char cTextLine[388];  // 0x8
    unsigned int uiMinReferences;  // 0x18c
};

}  // namespace `anonymous-namespace'

class OnShutdownFunctor {
public:
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &) const;
};

}  // namespace BSModelDB
