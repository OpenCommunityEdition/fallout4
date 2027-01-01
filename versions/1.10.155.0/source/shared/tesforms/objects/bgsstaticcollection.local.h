#pragma once
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/fileio/tesmodeldb.h"

class NiNode;
class QueuedFile;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

namespace `anonymous-namespace' {

class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles {
public:
    QueuedBGSStaticCollection(IO_TASK_PRIORITY, QueuedFile *);
    virtual ~QueuedBGSStaticCollection();
    void SetCollectionHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&);
private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hCollectionHandle;  // 0xd0
};

}  // namespace `anonymous-namespace'
