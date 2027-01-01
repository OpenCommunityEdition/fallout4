#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTEventSink.h"
#include "MemoryManager.h"


// 1.10.163: 0x140d0e704
namespace f4m_140d0e704 {
namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}

namespace AppResourceCaching {
namespace {
    // src: PC_PDB_2019 0x140d0e704
    // src: RTTI, Manager's first two event sinks
    class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::ArchiveRegisteredEvent>
    {
    public:
        virtual ~Manager();
    };

    // src: reasoned name for the resource caching singleton
    Manager manager;
}
}
}   // namespace f4m_140d0e704

// 1.10.163: 0x140d0e710
namespace f4m_140d0e710 {
struct PrimaryBase_140d0e710 {
    virtual ~PrimaryBase_140d0e710();
    char pad[0x8];
};

struct SecondaryBase_140d0e710 {
    virtual ~SecondaryBase_140d0e710();
};

namespace AppResourceCaching {
namespace {
class Manager : public PrimaryBase_140d0e710, public SecondaryBase_140d0e710 {
public:
    // src: RTTI 0x140d0e710
    virtual ~Manager();
};
}
}

template <int>
void InstantiateVtable_140d0e710() {
    AppResourceCaching::Manager obj;
    (void)&obj;
}

template void InstantiateVtable_140d0e710<0>();
}   // namespace f4m_140d0e710
