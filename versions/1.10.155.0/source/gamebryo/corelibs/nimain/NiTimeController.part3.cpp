#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ba6400
// NiTimeController::CopyMembers   nitimecontroller.cpp:425
namespace f4m_141ba6410 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

extern "C" void BSCRC32_GenerateCRC(unsigned int&, unsigned __int64, unsigned int);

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
        BSCRC32_GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if ((pEntry && pEntry->pNext)) {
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
    virtual const void* GetRTTI() const;   // slot 2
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
    virtual void VirtualFunction37();
    virtual void VirtualFunction36();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);

    __forceinline void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1 == 0) {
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
                (pOld)->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiObjectNET : public NiObject {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 0x141ba6410
void NiTimeController::CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fFrequency = m_fFrequency;
    pkDest->m_fPhase = m_fPhase;
    pkDest->m_fLoKeyTime = m_fLoKeyTime;
    pkDest->m_fHiKeyTime = m_fHiKeyTime;
    pkDest->m_fStartTime = m_fStartTime;
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_fWeightedLastTime = m_fWeightedLastTime;

    if (m_pkTarget) {
        NiObject* pkClone = nullptr;
        if (kCloning.m_kCloneMap.GetAt(m_pkTarget, pkClone) && m_pkTarget->GetRTTI() == pkClone->GetRTTI()) {
            pkDest->m_pkTarget = static_cast<NiObjectNET*>(pkClone);
        } else {
            pkDest->m_pkTarget = nullptr;
        }
    }

    if (m_spNext.m_pObject) {
        NiTimeController* pClone = static_cast<NiTimeController*>(m_spNext.m_pObject->CreateClone(kCloning));
        NiTimeController* pOld = pkDest->m_spNext.m_pObject;
        if (pOld != pClone) {
            if (pClone) pClone->IncRefCount();
            pkDest->m_spNext.m_pObject = pClone;
            if (pOld) pOld->DecRefCount();
        }
    }
}
}   // namespace f4m_141ba6410

// @f4 0x141ba6570
// NiTimeController::LoadBinary   nitimecontroller.cpp:470
namespace f4m_141ba6580 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
void NiObject_LoadBinary();
void NiStream_ReadLinkID(uint64_t);

void NiTimeController_LoadBinary(int64_t argument1,int64_t argument2)

{
  int64_t *value1;
  int64_t value2;
  
  NiObject_LoadBinary();
  NiStream_ReadLinkID((uint64_t)(argument2));
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x10), (uint64_t)(2));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x14), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x18), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x1c), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x20), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  NiStream_ReadLinkID((uint64_t)(argument2));
  *(uint16_t *)(argument1 + 0x10) = *(uint16_t *)(argument1 + 0x10) & 0xff7f | 0x40;
  return;
}
}   // namespace f4m_141ba6580

// @f4 0x141ba68c0
// NiTimeController::NiTimeController   nitimecontroller.cpp:39
namespace f4m_141ba68d0 {
struct Controller_141ba68d0;
void NiObject_ctor(void*);

extern const char DAT_142e15458;

struct Controller_141ba68d0 {
    const void* vtable;                 
    uint8_t unk08[0x10 - 0x08];         
    uint16_t flags;                     
    uint8_t unk12[0x14 - 0x12];         
    uint8_t unk14[8];                   
    uint32_t unk1c;                     
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
};

Controller_141ba68d0* NiTimeController_ctor(Controller_141ba68d0* controller)
{
    NiObject_ctor((void*)controller);
    controller->vtable = &DAT_142e15458;
    controller->flags = 0;
    (&controller->unk2c)[0] = 0;
    controller->unk38 = 0;
    *(uint64_t*)&controller->unk14[0] = 0x3f800000;
    controller->unk1c = 0x7f7fffff;
    controller->unk20 = 0xff7fffff;
    controller->unk24 = 0xff7fffff;
    controller->unk28 = 0xff7fffff;
    (&controller->unk30)[0] = 0xff7fffff;
    controller->unk40 = 0;
    (&controller->flags)[0] = (uint16_t)((controller->flags & 0xff6c) | 0x4c);
    return controller;
}
}   // namespace f4m_141ba68d0

// @f4 0x141ba6c30
// NiTimeController::StopAnimations   nitimecontroller.cpp:330
namespace f4m_141ba6c40 {
struct Node_141ba6c40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    uint8_t unk08data[0x38];      
    Node_141ba6c40* next;         
};

struct SubObject_141ba6c40
{
    uint8_t unk00[0x18];          
    uint64_t unk18;               
};

struct Result_141ba6c40
{
    uint8_t unk00[0x130];         
    SubObject_141ba6c40* sub130;  
    SubObject_141ba6c40* sub138;  
};

struct Self_141ba6c40
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual Result_141ba6c40* unk40();
    uint8_t unk08data[0x10];      
    Node_141ba6c40* chain;        
    uint8_t unk20data[0x108];     
    void** children;              
    uint8_t unk130[2];            
    uint16_t childCount;          
};

extern void FUN_141ba6c40_notify130(SubObject_141ba6c40* object);
extern void FUN_141ba6c40_notify138(SubObject_141ba6c40* object);
extern void FUN_141ba6c40_notifyChild(void* object);

void NiTimeController_StopAnimations(Self_141ba6c40* self)
{
    Node_141ba6c40* node = self->chain;
    while (node != 0) {
        node->unk148();
        node = node->next;
    }

    Result_141ba6c40* result = self->unk40();
    if (result != 0) {
        SubObject_141ba6c40* first = result->sub138;
        if (first != 0 && first->unk18 != 0)
            FUN_141ba6c40_notify138(first);
        SubObject_141ba6c40* second = result->sub130;
        if (second != 0 && second->unk18 != 0)
            FUN_141ba6c40_notify130(second);
    }

    if (self->unk20() != 0) {
        for (uint32_t i = 0; i < self->childCount; ++i) {
            void* child = self->children[i];
            if (child != 0)
                FUN_141ba6c40_notifyChild(child);
        }
    }
}
}   // namespace f4m_141ba6c40

// @f4 0x142aeed30
// `dynamic initializer for 'NiTimeController::ms_RTTI''   nitimecontroller.cpp:25
namespace f4m_142aeed40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTimeController_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTimeController type by name.  src: STRING "NiTimeController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTimeController_ms_RTTI, "NiTimeController", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aeed40
