#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"

class BGSDistantObjectBlock;
class BSCullingProcess;
class NiBinaryStream;
class NiCamera;
namespace BGSBtoDB { struct DBTraits; struct OutputModelInfoFunctor; }
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BGSBtoDB {

namespace {

struct UpdateMultiBoundVisibilityFunctor {
private:
    UpdateMultiBoundVisibilityFunctor(const UpdateMultiBoundVisibilityFunctor &);
public:
    UpdateMultiBoundVisibilityFunctor(const NiCamera *, BSCullingProcess &);
    ~UpdateMultiBoundVisibilityFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &);
private:
    const UpdateMultiBoundVisibilityFunctor & operator=(const UpdateMultiBoundVisibilityFunctor &);
    BSCullingProcess & kCullProc;  // 0x0
    NiPoint3 kViewPoint;  // 0x8
};

struct DisableBlockVisibilityFunctor {
private:
    DisableBlockVisibilityFunctor(const DisableBlockVisibilityFunctor &);
public:
    DisableBlockVisibilityFunctor();
    ~DisableBlockVisibilityFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &) const;
private:
    const DisableBlockVisibilityFunctor & operator=(const DisableBlockVisibilityFunctor &);
};

struct EnableBlockVisibilityFunctor {
private:
    EnableBlockVisibilityFunctor(const EnableBlockVisibilityFunctor &);
public:
    EnableBlockVisibilityFunctor();
    ~EnableBlockVisibilityFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &) const;
private:
    const EnableBlockVisibilityFunctor & operator=(const EnableBlockVisibilityFunctor &);
};

struct SetMapModeFunctor {
private:
    SetMapModeFunctor(const SetMapModeFunctor &);
public:
    SetMapModeFunctor(const bool);
    ~SetMapModeFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &) const;
private:
    const SetMapModeFunctor & operator=(const SetMapModeFunctor &);
    bool bSet;  // 0x0
};

}  // namespace

struct OutputModelInfoFunctor {
private:
    OutputModelInfoFunctor(const BGSBtoDB::OutputModelInfoFunctor &);
    OutputModelInfoFunctor();
public:
    OutputModelInfoFunctor(NiBinaryStream * apStream, unsigned int auiMinReferences);
    ~OutputModelInfoFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &);
private:
    const BGSBtoDB::OutputModelInfoFunctor & operator=(const BGSBtoDB::OutputModelInfoFunctor &);
    NiBinaryStream * pStream;  // 0x0
    char cTextLine[388];  // 0x8
    unsigned int uiMinReferences;  // 0x18c
};

}  // namespace BGSBtoDB
