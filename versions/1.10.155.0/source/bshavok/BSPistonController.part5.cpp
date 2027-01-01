#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dce400
// BSPistonController::CopyMembers   bspistoncontroller.cpp:173
namespace f4m_141dce410 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class NiObject;
class NiAVObject;

namespace BSConnectPoint
{
    struct Parent;
}

struct CloneMapEntry
{
    NiObject* key;
    NiObject* value;
    CloneMapEntry* next;
};

struct CloneMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;       // 0x0c
    uint64_t unk10;
    CloneMapEntry* sentinel; // 0x18
    uint64_t unk20;
    CloneMapEntry* entries;  // 0x28

    bool Find(NiObject* key, NiObject*& outValue) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        CloneMapEntry* found = 0;
        if (entries)
        {
            CloneMapEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next != 0)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok)
        {
            outValue = found->value;
        }
        return ok;
    }
};

class NiCloningProcess
{
public:
    CloneMap m_kCloneMap;
};

class NiCollisionObject
{
public:
    void CopyMembers(NiCollisionObject* pDest, NiCloningProcess& arCloneData);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class BSPistonController : public NiCollisionObject
{
public:
    void CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData);

    NiAVObject* pUpperMountTarget;            // 0x18
    const BSConnectPoint::Parent* pUpperMountPoint; // 0x20
    float fShaftLength;                       // 0x28
    float fPistonLength;                      // 0x2c
    bool bEnabled;                            // 0x30
};

// src: PC_PDB_2019 0x141dce410
void BSPistonController::CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData)
{
    AllocationContextScope scope;
    scope.Enter(0x74);

    NiCollisionObject::CopyMembers(pDest, arCloneData);
    pDest->bEnabled = bEnabled;
    pDest->fShaftLength = fShaftLength;
    pDest->fPistonLength = fPistonLength;
    pDest->pUpperMountPoint = pUpperMountPoint;
    if (pUpperMountTarget)
    {
        NiObject* cloned;
        if (arCloneData.m_kCloneMap.Find(reinterpret_cast<NiObject*>(pUpperMountTarget), cloned))
        {
            pDest->pUpperMountTarget = reinterpret_cast<NiAVObject*>(cloned);
        }
    }

    scope.Leave();
}
}   // namespace f4m_141dce410

// @f4 0x142af9260
// `dynamic initializer for 'BSPistonController::ms_RTTI''   bspistoncontroller.cpp:27
namespace f4m_142af9270 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPistonController_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPistonController type by name.  src: STRING "BSPistonController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPistonController_ms_RTTI, "BSPistonController", &NiCollisionObject_ms_RTTI);
}
}   // namespace f4m_142af9270
