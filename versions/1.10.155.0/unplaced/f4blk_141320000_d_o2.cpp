#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"


// 1.10.163: 0x14132ddc4
namespace f4m_14132ddc4 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132ddc4 {
    virtual ~InventoryEventHandlerPrimaryBase_14132ddc4();
};

struct InventoryEventHandlerSecondaryBase_14132ddc4 {
    virtual ~InventoryEventHandlerSecondaryBase_14132ddc4();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132ddc4, public InventoryEventHandlerSecondaryBase_14132ddc4 {
public:
    // src: RTTI 0x14132ddc4
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132ddc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132ddc4<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132ddc4

// 1.10.163: 0x14132ddd0
namespace f4m_14132ddd0 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132ddd0 {
    virtual ~InventoryEventHandlerPrimaryBase_14132ddd0();
    char pad[0x8];
};

struct InventoryEventHandlerSecondaryBase_14132ddd0 {
    virtual ~InventoryEventHandlerSecondaryBase_14132ddd0();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132ddd0, public InventoryEventHandlerSecondaryBase_14132ddd0 {
public:
    // src: RTTI 0x14132ddd0
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132ddd0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132ddd0<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132ddd0

// 1.10.163: 0x14132dddc
namespace f4m_14132dddc {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase_14132dddc {
    virtual ~InventoryEventHandlerPrimaryBase_14132dddc();
    char pad[0x10];
};

struct InventoryEventHandlerSecondaryBase_14132dddc {
    virtual ~InventoryEventHandlerSecondaryBase_14132dddc();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase_14132dddc, public InventoryEventHandlerSecondaryBase_14132dddc {
public:
    // src: RTTI 0x14132dddc
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable_14132dddc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14132dddc<GameScript::InventoryEventHandler>();
}   // namespace f4m_14132dddc
