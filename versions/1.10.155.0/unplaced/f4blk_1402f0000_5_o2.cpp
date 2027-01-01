#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"


// 1.10.163: 0x1402f5ca4
namespace f4m_1402f5ca4 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5ca4 {
    virtual ~ModPrimaryBase_1402f5ca4();
    char pad[0x18];
};

struct ModSecondaryBase_1402f5ca4 {
    virtual ~ModSecondaryBase_1402f5ca4();
};

class Mod : public ModPrimaryBase_1402f5ca4, public ModSecondaryBase_1402f5ca4 {
public:
    // src: RTTI 0x1402f5ca4
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5ca4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5ca4<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5ca4

// 1.10.163: 0x1402f5cb0
namespace f4m_1402f5cb0 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5cb0 {
    virtual ~ModPrimaryBase_1402f5cb0();
    char pad[0x28];
};

struct ModSecondaryBase_1402f5cb0 {
    virtual ~ModSecondaryBase_1402f5cb0();
};

class Mod : public ModPrimaryBase_1402f5cb0, public ModSecondaryBase_1402f5cb0 {
public:
    // src: RTTI 0x1402f5cb0
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5cb0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5cb0<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5cb0

// 1.10.163: 0x1402f5cbc
namespace f4m_1402f5cbc {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5cbc {
    virtual ~ModPrimaryBase_1402f5cbc();
    char pad[0x40];
};

struct ModSecondaryBase_1402f5cbc {
    virtual ~ModSecondaryBase_1402f5cbc();
};

class Mod : public ModPrimaryBase_1402f5cbc, public ModSecondaryBase_1402f5cbc {
public:
    // src: RTTI 0x1402f5cbc
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5cbc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5cbc<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5cbc
