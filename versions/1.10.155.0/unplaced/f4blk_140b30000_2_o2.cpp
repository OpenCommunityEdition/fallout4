#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"


// 1.10.163: 0x140b32ec8
namespace f4m_140b32ec8 {
struct GameMenuBasePrimary_140b32ec8 {
    virtual ~GameMenuBasePrimary_140b32ec8();
    char pad[0x8];
};

struct GameMenuBaseSecondary_140b32ec8 {
    virtual ~GameMenuBaseSecondary_140b32ec8();
};

class GameMenuBase : public GameMenuBasePrimary_140b32ec8, public GameMenuBaseSecondary_140b32ec8 {
protected:
    // src: RTTI 0x140b32ec8
    virtual ~GameMenuBase();
public:
    static void Instantiate() { GameMenuBase* p = new GameMenuBase(); (void)p; }
};

template <class T> void InstantiateVtable_140b32ec8() { T* p = new T(); (void)p; }
template void InstantiateVtable_140b32ec8<GameMenuBase>();
}   // namespace f4m_140b32ec8
