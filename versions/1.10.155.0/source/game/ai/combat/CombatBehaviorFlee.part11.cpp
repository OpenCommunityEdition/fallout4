#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include <new>
#include <stddef.h>

// @f4 0x14113f950
// CombatBehaviorStack::Allocate<CombatBehaviorEnableBlackboardFlag,CombatBlackboardFlag *>   combatbehaviorstack.inl:86
namespace f4m_14113f960 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
class CombatBlackboardFlag;

// A behavior that sets a blackboard flag while it runs.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorEnableBlackboardFlag {
public:
    CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag* flag) { CombatBehaviorEnableBlackboardFlag_ctor(flag); }

    // CombatBehaviorEnableBlackboardFlag::CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag*)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEnableBlackboardFlag* CombatBehaviorEnableBlackboardFlag_ctor(CombatBlackboardFlag* flag);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorEnableBlackboardFlag on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>(CombatBlackboardFlag*& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEnableBlackboardFlag) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEnableBlackboardFlag(a1);
    return object;
}
}   // namespace f4m_14113f960

// @f4 0x14113fa10
// CombatBehaviorStack::Allocate<CombatBehaviorFaceAngle,float,bool>   combatbehaviorstack.inl:99
namespace f4m_14113fa20 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1, class A2>
    ObjectPtr Allocate(A1& a1, A2& a2);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that turns to an angle.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorFaceAngle {
public:
    CombatBehaviorFaceAngle(float angle, bool relative) { CombatBehaviorFaceAngle_ctor(angle, relative); }

    // CombatBehaviorFaceAngle::CombatBehaviorFaceAngle(float,bool)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFaceAngle* CombatBehaviorFaceAngle_ctor(float angle, bool relative);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorFaceAngle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFaceAngle, float, bool>(float& a1, bool& a2)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFaceAngle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFaceAngle(a1, a2);
    return object;
}
}   // namespace f4m_14113fa20
