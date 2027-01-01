#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include "BSTEventSink.h"


// 1.10.163: 0x140f4efe8
namespace f4m_140f4efe8 {
// src: RTTI StaticAvoidNodeManager and its two base vtables
struct CellAttachDetachEvent;

class IStaticAvoidNodeManager
{
public:
    virtual ~IStaticAvoidNodeManager();
};

// src: PC_PDB_2019 0x140f4efe8
// The event sink's destructor dispatches to the complete manager.
class StaticAvoidNodeManager : public IStaticAvoidNodeManager,
                               public BSTEventSink<CellAttachDetachEvent>
{
public:
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};

StaticAvoidNodeManager::StaticAvoidNodeManager()
{
}
}   // namespace f4m_140f4efe8
