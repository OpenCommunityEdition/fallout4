#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"

class NiBinaryStream;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSFaceGenDB { class BaseData; }
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits; }}
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits; }}
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BSFaceGenDB {

namespace `anonymous-namespace' {

class NameContext : public BSResource::NameContext {
    NameContext(const BSFaceGenDB::`anonymous-namespace'::NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    BSFaceGenDB::`anonymous-namespace'::NameContext & operator=(const BSFaceGenDB::`anonymous-namespace'::NameContext &);
};

struct OutputDataInfoFunctor {
private:
    OutputDataInfoFunctor(const BSFaceGenDB::`anonymous-namespace'::OutputDataInfoFunctor &);
    OutputDataInfoFunctor();
public:
    OutputDataInfoFunctor(NiBinaryStream *);
    ~OutputDataInfoFunctor();
    void OutputName(const BSFaceGenDB::BaseData &);
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > &);
    BSContainer::ForEachResult operator()(const BSResource::ID &, const BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > &);
private:
    const BSFaceGenDB::`anonymous-namespace'::OutputDataInfoFunctor & operator=(const BSFaceGenDB::`anonymous-namespace'::OutputDataInfoFunctor &);
    char cOutputBuffer[520];  // 0x0
    NiBinaryStream * pStream;  // 0x208
};

}  // namespace `anonymous-namespace'

}  // namespace BSFaceGenDB
