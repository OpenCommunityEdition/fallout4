#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>


// 1.10.163: 0x141c88268
namespace f4m_141c88268 {
// src: RTTI, primary base of BSQueuedResourceCollection
// Only the extent of QueuedFile is known here.
class QueuedFile {
public:
    virtual ~QueuedFile();

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI, secondary base of BSQueuedResourceCollection
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits> class EntryDB;
}

namespace BSStaticTriShapeDB {
    struct DBTraits;
}

// src: RTTI, PostFlushNotify destructor override
// src: PC_PDB_2019 0x141c88280
template <class Database, unsigned int Count>
class BSQueuedResourceCollection : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollection() {}
    virtual ~BSQueuedResourceCollection();
};

static_assert(sizeof(QueuedFile) == 0x60, "PostFlushNotify must follow QueuedFile");
template BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::BSQueuedResourceCollection();
}   // namespace f4m_141c88268

// 1.10.163: 0x141c88274
namespace f4m_141c88274 {
namespace BSStaticTriShapeDB {

struct QueuedHandlesPrimaryBase_141c88274 {
    virtual ~QueuedHandlesPrimaryBase_141c88274();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase_141c88274 {
    virtual ~QueuedHandlesSecondaryBase_141c88274();
};

class QueuedHandles : public QueuedHandlesPrimaryBase_141c88274, public QueuedHandlesSecondaryBase_141c88274 {
public:
    // src: RTTI 0x141c88274
    virtual ~QueuedHandles();
};

} // namespace BSStaticTriShapeDB

template <class T>
void InstantiateVtable_141c88274() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141c88274<BSStaticTriShapeDB::QueuedHandles>();
}   // namespace f4m_141c88274
