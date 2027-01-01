#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141ce52a0
// BSPSysMultiTargetEmitterCtlr::RegisterStreamables   bspsysmultitargetemitterctlr.cpp:361
namespace f4m_141ce52b0 {
unsigned char NiPSysEmitterCtlr_RegisterStreamables();

bool BSPSysMultiTargetEmitterCtlr_RegisterStreamables()
{
    unsigned char result = NiPSysEmitterCtlr_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141ce52b0

// @f4 0x141ce54f0
// BSPSysMultiTargetEmitterCtlr::ProcessClone   bspsysmultitargetemitterctlr.cpp:321
namespace f4m_141ce5500 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSMasterParticleSystem;

// src: PC_PDB_2019 (class name)
class NiPSysEmitterCtlr : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x80 - 0x10];
    BSMasterParticleSystem* pMasterParticleSystem;
    unsigned short usMaxFullEmitters;
};

// src: PC_PDB_2019 0x141ce5500
void BSPSysMultiTargetEmitterCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterCtlr::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSPSysMultiTargetEmitterCtlr* pkDest = static_cast<BSPSysMultiTargetEmitterCtlr*>(pkClone);

    // The clone keeps the master system's clone; when the master was not cloned, pkClone still holds the controller.
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pMasterParticleSystem), pkClone);
    pkDest->pMasterParticleSystem = reinterpret_cast<BSMasterParticleSystem*>(pkClone);
}
}   // namespace f4m_141ce5500

// @f4 0x142af5440
// `dynamic initializer for 'BSPSysMultiTargetEmitterCtlr::ms_RTTI''   bspsysmultitargetemitterctlr.cpp:15
namespace f4m_142af5450 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysMultiTargetEmitterCtlr_ms_RTTI;
extern TypeInfo NiPSysEmitterCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysMultiTargetEmitterCtlr type by name.  src: STRING "BSPSysMultiTargetEmitterCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysMultiTargetEmitterCtlr_ms_RTTI, "BSPSysMultiTargetEmitterCtlr", &NiPSysEmitterCtlr_ms_RTTI);
}
}   // namespace f4m_142af5450
