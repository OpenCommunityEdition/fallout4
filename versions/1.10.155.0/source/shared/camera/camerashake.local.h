#pragma once
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiNode;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

namespace `anonymous-namespace' {

class ShakeData : public BSTSingletonSDM<ShakeData, BSTSingletonSDMOpStaticBuffer> {
public:
    ShakeData();
    ~ShakeData();
    const NiPointer<NiNode> & QShakeNode() const;
private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ShakeHandle;  // 0x8
    NiPointer<NiNode> spShakeNode;  // 0x10
};

}  // namespace `anonymous-namespace'
