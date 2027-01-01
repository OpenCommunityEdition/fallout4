#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"

class BGSTerrainChunk;
class BGSTerrainManager;
class BSCullingProcess;
class NiBinaryStream;
class NiCamera;
namespace BGSBtrDB { struct DBTraits; struct OutputModelInfoFunctor; }
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace `anonymous-namespace' {

struct CountTerrainChunkFunc {
    CountTerrainChunkFunc(BGSTerrainManager *);
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &);
    const BGSTerrainManager * pManager;  // 0x0
    unsigned int uiCount;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace BGSBtrDB {

namespace `anonymous-namespace' {

struct UpdateMultiBoundVisibilityFunctor {
private:
    UpdateMultiBoundVisibilityFunctor(const BGSBtrDB::`anonymous-namespace'::UpdateMultiBoundVisibilityFunctor &);
public:
    UpdateMultiBoundVisibilityFunctor(const NiCamera *, BSCullingProcess &);
    ~UpdateMultiBoundVisibilityFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &);
private:
    const BGSBtrDB::`anonymous-namespace'::UpdateMultiBoundVisibilityFunctor & operator=(const BGSBtrDB::`anonymous-namespace'::UpdateMultiBoundVisibilityFunctor &);
    BSCullingProcess & kCullProc;  // 0x0
    const NiCamera * pCamera;  // 0x8
};

struct AttachWaterFunctor {
private:
    AttachWaterFunctor(const BGSBtrDB::`anonymous-namespace'::AttachWaterFunctor &);
public:
    AttachWaterFunctor(const bool);
    ~AttachWaterFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &);
private:
    const BGSBtrDB::`anonymous-namespace'::AttachWaterFunctor & operator=(const BGSBtrDB::`anonymous-namespace'::AttachWaterFunctor &);
    bool bAttach;  // 0x0
};

struct SetMapModeFunctor {
private:
    SetMapModeFunctor(const BGSBtrDB::`anonymous-namespace'::SetMapModeFunctor &);
public:
    SetMapModeFunctor(bool);
    ~SetMapModeFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &);
private:
    const BGSBtrDB::`anonymous-namespace'::SetMapModeFunctor & operator=(const BGSBtrDB::`anonymous-namespace'::SetMapModeFunctor &);
    bool bSet;  // 0x0
};

}  // namespace `anonymous-namespace'

struct OutputModelInfoFunctor {
private:
    OutputModelInfoFunctor(const BGSBtrDB::OutputModelInfoFunctor &);
    OutputModelInfoFunctor();
public:
    OutputModelInfoFunctor(NiBinaryStream * apStream, unsigned int auiMinReferences);
    ~OutputModelInfoFunctor();
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &);
private:
    const BGSBtrDB::OutputModelInfoFunctor & operator=(const BGSBtrDB::OutputModelInfoFunctor &);
    NiBinaryStream * pStream;  // 0x0
    char cTextLine[388];  // 0x8
    unsigned int uiMinReferences;  // 0x18c
};

}  // namespace BGSBtrDB
