#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dce320
// BSPistonController::CreateClone   bspistoncontroller.cpp:159
namespace f4m_141dce330 {
// src: PC_PDB_2019 0x141dce330

class NiObject;
class NiAVObject;
class NiCloningProcess;
class BSPistonController;

extern unsigned int DAT_1438cce00;
extern "C" __declspec(thread) unsigned int etMemContextS;

class NiObject
{
public:
    virtual ~NiObject();
};

class NiCollisionObject : public NiObject
{
public:
    NiCollisionObject(NiAVObject* pkTarget) throw();
    char pad[0x10];
};

class BSPistonController : public NiCollisionObject
{
public:
    NiAVObject* pUpperMountTarget;      // 0x18
    const void* pUpperMountPoint;       // 0x20
    float fShaftLength;                 // 0x28
    float fPistonLength;                // 0x2c
    bool bEnabled;                      // 0x30
    BSPistonController() throw()
        : NiCollisionObject(0), pUpperMountTarget(0), pUpperMountPoint(0),
          fShaftLength(0.0f), fPistonLength(0.0f), bEnabled(true) {}
    void CopyMembers(BSPistonController* pkDest, NiCloningProcess& arCloneData);
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
};

class MemoryManager
{
public:
    void* Allocate(size_t uiSize, unsigned int uiAlign, bool bAlignment);
protected:
    static void UpdateInitState(char* pData, unsigned int* pState);
    friend NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData);
};

extern MemoryManager DAT_1438cc980;

NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData)
{
    bool needInit = DAT_1438cce00 != 2;

    struct Ctx { unsigned int saved; };
    Ctx c;
    c.saved = etMemContextS;
    etMemContextS = 0x74;

    if (needInit)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    BSPistonController* pkClone = (BSPistonController*)DAT_1438cc980.Allocate(0x38, 0, false);
    if (pkClone)
        ::new ((void*)pkClone) BSPistonController;
    else
        pkClone = 0;

    CopyMembers(pkClone, arCloneData);
    etMemContextS = c.saved;
    return pkClone;
}
}   // namespace f4m_141dce330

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

// @f4 0x141dce500
// BSPistonController::BSPistonController   bspistoncontroller.cpp:37
namespace f4m_141dce510 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned char u30;
};

extern void* DAT_142e44978[];
void NiCollisionObject_ctor(Object*, unsigned int);

Object* BSPistonController_ctor(Object* apThis)
{
	NiCollisionObject_ctor(apThis, 0);
	apThis->u30 = 1;
	apThis->pVtable = DAT_142e44978;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141dce510

// @f4 0x141dceca0
// BSPistonController::`scalar deleting destructor'
namespace f4m_141dcecb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCollisionObject_dtor(void*, int);

void* BSPistonController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiCollisionObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141dcecb0

// @f4 0x141dced00
// BSPistonController::GetRTTI   bspistoncontroller.h:69
namespace f4m_141dced10 {
struct NiRTTI;
extern const NiRTTI BSPistonController_ms_RTTI;

class BSPistonController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPistonController::GetRTTI() const
{
    return &BSPistonController_ms_RTTI;
}
}   // namespace f4m_141dced10

// @f4 0x141dced10
// BSPistonController::QEnabled   bspistoncontroller.h:81
namespace f4m_141dced20 {
// movzx eax, byte ptr [rcx + 0x30]. // src: reasoned name

unsigned char BSPistonController_QEnabled(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x30);
}
}   // namespace f4m_141dced20

// @f4 0x141dced20
// BSPistonController::QPistonLength   bspistoncontroller.h:84
namespace f4m_141dced30 {
// movss xmm0, dword ptr [rcx + 0x2c]. // src: reasoned name

float BSPistonController_QPistonLength(void* self, void* a2)
{
    return *(float*)((char*)self + 0x2c);
}
}   // namespace f4m_141dced30

// @f4 0x141dced30
// BSPistonController::QShaftLength   bspistoncontroller.h:83
namespace f4m_141dced40 {
// movss xmm0, dword ptr [rcx + 0x28]. // src: reasoned name

float BSPistonController_QShaftLength(void* self, void* a2)
{
    return *(float*)((char*)self + 0x28);
}
}   // namespace f4m_141dced40

// @f4 0x141dced40
// BSPistonController::SetEnabled   bspistoncontroller.h:82
namespace f4m_141dced50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
};
void BSPistonController_SetEnabled(UnknownRecord* record, unsigned char value)
{
    record->unk30 = value;
}
}   // namespace f4m_141dced50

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
