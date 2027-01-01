#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <stdint.h>
#include <new>


// 1.10.163: 0x140b84518
namespace f4m_140b84518 {
struct HolotapeMenuPrimaryBase_140b84518 {
    virtual ~HolotapeMenuPrimaryBase_140b84518();
    char pad[0xd8];
};

struct HolotapeMenuSecondaryBase_140b84518 {
    virtual ~HolotapeMenuSecondaryBase_140b84518();
};

class HolotapeMenu : public HolotapeMenuPrimaryBase_140b84518, public HolotapeMenuSecondaryBase_140b84518 {
public:
    // src: RTTI 0x140b84518
    virtual ~HolotapeMenu();
};


template <class T>
void InstantiateVtable_140b84518() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84518<HolotapeMenu>();
}   // namespace f4m_140b84518

// 1.10.163: 0x140b84530
namespace f4m_140b84530 {
struct ThunkPrimaryBase_140b84530 {
    virtual ~ThunkPrimaryBase_140b84530();
    virtual void FUN_140b84680();
    char pad[0xd8];
};

struct ThunkSecondaryBase_140b84530 {
    virtual void FUN_140b84680();
};

class PipboyHolotapeMenu : public ThunkPrimaryBase_140b84530, public ThunkSecondaryBase_140b84530 {
public:
    // src: RTTI 0x140b84530
    virtual void FUN_140b84680();
};

template <class T>
void InstantiateVtable_140b84530() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84530<PipboyHolotapeMenu>();
}   // namespace f4m_140b84530

// 1.10.163: 0x140b84548
namespace f4m_140b84548 {
struct TerminalHolotapeMenuPrimaryBase_140b84548 {
    virtual ~TerminalHolotapeMenuPrimaryBase_140b84548();
    char pad[0xd8];
};

struct TerminalHolotapeMenuSecondaryBase_140b84548 {
    virtual ~TerminalHolotapeMenuSecondaryBase_140b84548();
};

class TerminalHolotapeMenu : public TerminalHolotapeMenuPrimaryBase_140b84548, public TerminalHolotapeMenuSecondaryBase_140b84548 {
public:
    // src: RTTI 0x140b84548
    virtual ~TerminalHolotapeMenu();
};


template <class T>
void InstantiateVtable_140b84548() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84548<TerminalHolotapeMenu>();
}   // namespace f4m_140b84548
