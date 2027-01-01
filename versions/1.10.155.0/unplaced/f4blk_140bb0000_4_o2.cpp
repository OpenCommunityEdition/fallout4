#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"


// 1.10.163: 0x140bb4fac
namespace f4m_140bb4fac {
struct RobotModMenuPrimaryBase_140bb4fac {
    virtual ~RobotModMenuPrimaryBase_140bb4fac();
    char pad[0x8];
};

struct RobotModMenuSecondaryBase_140bb4fac {
    virtual ~RobotModMenuSecondaryBase_140bb4fac();
};

class RobotModMenu : public RobotModMenuPrimaryBase_140bb4fac, public RobotModMenuSecondaryBase_140bb4fac {
public:
    // src: RTTI 0x140bb4fac
    virtual ~RobotModMenu();
};


template <class T>
void InstantiateVtable_140bb4fac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140bb4fac<RobotModMenu>();
}   // namespace f4m_140bb4fac
