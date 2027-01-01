#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"


// 1.10.163: 0x140c34974
namespace f4m_140c34974 {
// src: PC_PDB_2019 0x140c05010
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;

// src: RTTI, primary base of PipboyPerksData
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyValue&);
    virtual ~PipboyDataGroup();

private:
    // src: reasoned from the constructor dependencies and event sink offset
    PipboyThrottleManager& throttleManager;
    PipboyValue& root;
    CRITICAL_SECTION lock;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
};

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
}

// src: RTTI, PipboyPerksData and its perk event sink
// src: PC_PDB_2019 0x140c34974
class PipboyPerksData : public PipboyDataGroup,
                        public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
{
public:
    virtual ~PipboyPerksData();
};

PipboyPerksData::~PipboyPerksData()
{
}
}   // namespace f4m_140c34974
