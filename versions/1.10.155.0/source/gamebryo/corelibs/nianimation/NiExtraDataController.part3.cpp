#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141c55010
// NiExtraDataController::IsEqual   niextradatacontroller.cpp:162
namespace f4m_141c55020 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiExtraData {
public:
    virtual ~NiExtraData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiExtraData* other);
};

// src: RTTI (.?AVNiExtraDataController@@); fields from this function, names from the modding community (Gamebryo)
class NiExtraDataController {
public:
    virtual ~NiExtraDataController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* extraDataName;  // 50 (BSFixedString)
    NiExtraData* extraData;     // 58
};

bool NiSingleInterpController_IsEqual(NiExtraDataController* controller, NiExtraDataController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiExtraDataController) and RTTI. Equal when the
// base is equal, both or neither hold extra data (and held data is equal), and both name the same extra data.
bool IsEqual(NiExtraDataController* controller, NiExtraDataController* other)
{
    if (!NiSingleInterpController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->extraData && !other->extraData) || (!controller->extraData && other->extraData)) {
        return false;
    }
    if (controller->extraData && other->extraData && !controller->extraData->IsEqual(other->extraData)) {
        return false;
    }
    if (other->extraDataName != controller->extraDataName) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c55020

// @f4 0x141c55190
// NiExtraDataController::ProcessClone   niextradatacontroller.cpp:98
namespace f4m_141c551a0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_refCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_refCount;
};

class NiExtraData : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_object; }

    NiPointer& operator=(T* object)
    {
        T* previous = m_object;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_object = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_object;
};

class NiCloneMap
{
public:
    bool GetAt(NiObject* const& key, NiObject*& object) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = FindEntry(hash, key);
        if (!entry)
            return false;
        object = entry->value;
        return true;
    }

private:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    const Entry* FindEntry(unsigned int hash, NiObject* const& key) const
    {
        const Entry* found = nullptr;
        if (m_entries) {
            const Entry* entry = &m_entries[(m_capacity - 1) & static_cast<size_t>(hash)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return found;
    }

    unsigned char m_policyState[12];
    unsigned int m_capacity;
    unsigned int m_freeCount;
    unsigned int m_lastFree;
    const Entry* m_sentinel;
    void* m_allocatorState;
    Entry* m_entries;
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiObjectNET;
class NiTimeController : public NiObject
{
protected:
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiTimeController* m_next;
};

class NiInterpController : public NiTimeController
{
};

class NiInterpolator;
class NiSingleInterpController : public NiInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

protected:
    NiInterpolator* m_interpolator;
};

struct BSStringPoolEntry;
class NiExtraDataController : public NiSingleInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

private:
    BSStringPoolEntry* m_extraDataName;
    NiPointer<NiExtraData> m_extraData;
};

// src: PC_PDB_2019 0x141c551a0
void NiExtraDataController::ProcessClone(NiCloningProcess& cloning)
{
    NiSingleInterpController::ProcessClone(cloning);

    NiObject* clonedObject;
    cloning.m_kCloneMap.GetAt(this, clonedObject);
    NiExtraDataController* clone = static_cast<NiExtraDataController*>(clonedObject);

    if (m_target && clone->m_target) {
        NiObject* clonedExtraData;
        cloning.m_kCloneMap.GetAt(m_extraData, clonedExtraData);
        clone->m_extraData = static_cast<NiExtraData*>(clonedExtraData);
    }
}
}   // namespace f4m_141c551a0

// @f4 0x141c553e0
// NiExtraDataController::InterpTargetIsCorrectType   niextradatacontroller.cpp:56
namespace f4m_141c553f0 {
namespace BSStringPool { struct Entry; }

// src: PC_PDB_2019 (layout)
class BSFixedString {
public:
    // src: BSFixedString::operator!
    bool BSFixedString_op_not() const;
    bool operator!() const { return BSFixedString_op_not(); }
    bool operator==(const BSFixedString& right) const { return pData == right.pData; }

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForRead
    void BSReadWriteLock_LockForRead();
    // src: BSReadWriteLock::UnlockRead
    void BSReadWriteLock_UnlockRead();

    uint32_t uiWriterThread;
    int32_t uiLock;
};

// Holds a read-write lock for reading while in scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock* pLock;
};

// Run-time type info: a class name and its base class's info.
class NiRTTI {
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiObjectNET::ms_RTTI
extern const NiRTTI NiObjectNET_ms_RTTI;

class NiExtraData {
public:
    // src: NiExtraData::GetName
    const BSFixedString& NiExtraData_GetName() const;
};

// The extra data of an object: an array and its size, guarded by a read-write lock.
class NiExtraDataContainer {
public:
    NiExtraData** ppData;
    uint8_t unk08[8];
    unsigned int uiSize;           // 10
    uint8_t pad14[4];
    BSReadWriteLock kLock;         // 18
};

// src: PC_PDB_2019 (layout, 0x28 bytes)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void Unk01();
    virtual const NiRTTI* GetRTTI() const;

    unsigned int GetExtraDataSize() const
    {
        NiExtraDataContainer* container = pExtra;
        if (!container)
            return 0;
        BSAutoReadLock lock(&container->kLock);
        return container->uiSize;
    }
    NiExtraData* GetExtraDataAt(unsigned short index) const
    {
        NiExtraDataContainer* container = pExtra;
        if (container) {
            BSAutoReadLock lock(&container->kLock);
            return container->ppData[index];
        }
        return 0;
    }

    uint8_t unk08[8];
    BSFixedString m_kName;           // 10
    void* m_spControllers;           // 18
    NiExtraDataContainer* pExtra;    // 20
};

inline bool IsKindOfNiObjectNET(const NiObjectNET* object)
{
    if (!object)
        return false;
    for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->m_pkBaseRTTI) {
        if (rtti == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 (layout, 0x60 bytes)
class NiExtraDataController {
public:
    bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

    uint8_t unk00[0x50];
    BSFixedString m_kExtraDataName;   // 50
    void* m_spExtraData;              // 58
};

// The target fits when it is an NiObjectNET that carries extra data with this controller's name.
// src: PC_PDB_2019 0x141c553f0
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!IsKindOfNiObjectNET(pkTarget) || !m_kExtraDataName)
        return false;
    for (unsigned short i = 0; i < (unsigned short)pkTarget->GetExtraDataSize(); ++i) {
        if (pkTarget->GetExtraDataAt(i)->NiExtraData_GetName() == m_kExtraDataName)
            return true;
    }
    return false;
}
}   // namespace f4m_141c553f0

// @f4 0x141c55540
// NiExtraDataController::`scalar deleting destructor'
namespace f4m_141c55550 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object3* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e24fb8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* NiTimeController_dtor(void*);

void* NiExtraDataController_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e24fb8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->m50);
    if (apArg1->m48 != 0)
    {
        Object3* value4 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value4->vf1();
        }
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace f4m_141c55550

// @f4 0x142af22c0
// `dynamic initializer for 'NiExtraDataController::ms_RTTI''   niextradatacontroller.cpp:21
namespace f4m_142af22d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiExtraDataController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraDataController type by name.  src: STRING "NiExtraDataController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiExtraDataController_ms_RTTI, "NiExtraDataController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af22d0
