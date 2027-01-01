#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>

// @f4 0x141c64990
// NiPSysModifierCtlr::SetTarget   nipsysmodifierctlr.cpp:38
namespace f4m_141c649a0 {
// src: PC_PDB_2019 0x141c649a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member); two fixed strings are equal when they hold the same pooled string
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

// src: PDB 1.10.155 (the smart pointer's member and its conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (list item members; the list's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (the virtual destructor)
class NiObject
{
public:
    virtual ~NiObject();

protected:
    unsigned int m_uiRefCount;
};

class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (member, GetName)
class NiPSysModifier : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (member, GetModifierByName and its parameter); the base classes in between are not touched
class NiParticleSystem : public NiObjectNET
{
public:
    // the first modifier with the name, or none
    NiPSysModifier* GetModifierByName(const BSFixedString& kName)
    {
        void* position = m_kModifierList.GetHeadPos();
        while (position)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(position);
            if (modifier && modifier->GetName() == kName)
                return modifier;
        }
        return 0;
    }

private:
    uint8_t unknown010[0x160];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// src: PDB 1.10.155 (member, SetTarget and its parameter)
class NiTimeController : public NiObject
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

protected:
    uint8_t unknown010[0x28];
    NiObjectNET* m_pkTarget;
    uint8_t unknown040[0x8];
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
private:
    uint8_t unknown048[0x8];
};

// src: PDB 1.10.155 (members, SetTarget, GetModifierPointerFromName)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

    void GetModifierPointerFromName()
    {
        m_pkModifier = static_cast<NiParticleSystem*>(m_pkTarget)->GetModifierByName(m_kModifierName);
    }

private:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
};

// Sets the target and, when there is one, finds the target particle system's modifier this controller drives by its
// name.
void NiPSysModifierCtlr::SetTarget(NiObjectNET* pkTarget)
{
    m_pkModifier = 0;

    NiSingleInterpController::SetTarget(pkTarget);

    if (m_pkTarget)
        GetModifierPointerFromName();
}
}   // namespace f4m_141c649a0

// @f4 0x141c64a20
// NiPSysModifierCtlr::ProcessClone   nipsysmodifierctlr.cpp:96
namespace f4m_141c64a30 {
// One 0x18-byte entry of a pointer-keyed hash table: the key, the value it maps
// to and the next entry of the same bucket chain.  src: reasoned name
struct HashEntry {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
    HashEntry* next;  // 0x10
};

// The hash table the lookup walks: the bucket count, the end of every chain and
// the bucket array.  src: reasoned name
struct HashTable {
    uint32_t unknown00;     // 0x00
    uint32_t unknown04;     // 0x04
    uint32_t unknown08;     // 0x08
    uint32_t bucketCount;   // 0x0c
    uint64_t unknown10;     // 0x10
    HashEntry* chainEnd;    // 0x18
    uint64_t unknown20;     // 0x20
    HashEntry* buckets;     // 0x28
};

// The object looked up in the table; only the two pointer fields the function
// touches are modelled.  src: reasoned name
struct TableObject {
    unsigned char unknown00[0x38];  // 0x00
    TableObject* linked;            // 0x38
    unsigned char unknown40[0x18];  // 0x40
    TableObject* owner;             // 0x58
};

extern "C" void NiSingleInterpController_ProcessClone(TableObject* object, HashTable* table);
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the entry with the key inside the bucket the hash selects.  src: reasoned name
static inline HashEntry* HashTable_Find(HashTable* table, uint64_t key, uint32_t hash)
{
    HashEntry* result = 0;
    if (table->buckets != 0) {
        HashEntry* entry = &table->buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    return result;
}

// Points the object's owner at the object registered for it, or at itself.
// src: RTTI (NiPSysModifierCtlr vtable slot 32), reasoned name
void NiPSysModifierCtlr_ResolveOwner(TableObject* object, HashTable* table)
{
    NiSingleInterpController_ProcessClone(object, table);

    uint32_t hash;
    uint64_t value = 0;
    BSCRC32_GenerateCRC(&hash, (uint64_t)object, 0);

    HashEntry* entry = HashTable_Find(table, (uint64_t)object, hash);
    if (entry != 0)
        value = entry->value;

    TableObject* owner = (TableObject*)value;
    if (object->linked != 0 && owner->linked != 0) {
        uint64_t ownerKey = (uint64_t)object->owner;
        BSCRC32_GenerateCRC(&hash, ownerKey, 0);
        HashEntry* ownerEntry = HashTable_Find(table, ownerKey, hash);
        if (ownerEntry != 0)
            value = ownerEntry->value;
        owner->owner = (TableObject*)value;
    }
}
}   // namespace f4m_141c64a30

// @f4 0x141c64b30
// NiPSysModifierCtlr::PostLinkObject   nipsysmodifierctlr.cpp:139
namespace f4m_141c64b40 {
class BSFixedString
{
    const char* pData;
public:
    bool operator==(const BSFixedString& other) const {return pData==other.pData;}
};
class NiPSysModifier
{
    unsigned char objectLayout[16];
    BSFixedString m_kName;
public:
    const BSFixedString& GetName() const {return m_kName;}
};
template<class T> class ModifierPointerList
{
    struct Node {Node* next;Node* previous;T value;};
    Node* head;
public:
    typedef Node* Position;
    Position GetHeadPos() const {return head;}
    T& GetNext(Position& position) const {T& value=position->value;position=position->next;return value;}
};
class NiParticleSystem
{
    unsigned char particleLayout[368];
    ModifierPointerList<NiPSysModifier*> m_kModifiers;
public:
    NiPSysModifier* GetModifierByName(const BSFixedString& name) const
    {
        ModifierPointerList<NiPSysModifier*>::Position position=m_kModifiers.GetHeadPos();
        while(position) {
            NiPSysModifier* modifier=m_kModifiers.GetNext(position);
            if(modifier && modifier->GetName()==name) return modifier;
        }
        return 0;
    }
};
class NiStream;
class NiSingleInterpController
{
    unsigned char beforeTarget[48];
protected:
    NiParticleSystem* m_pkTarget;
    unsigned char interpolatorLayout[16];
public:
    virtual void PostLinkObject(NiStream&);
};
class NiPSysModifierCtlr : public NiSingleInterpController
{
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
public:
    virtual void PostLinkObject(NiStream& kStream);
};
extern void NiObject_PostLinkObject(NiPSysModifierCtlr*,NiStream&);
// src: PC_PDB_2019 0x141c64b40
void NiPSysModifierCtlr::PostLinkObject(NiStream& kStream)
{
    NiObject_PostLinkObject(this,kStream);
    if(m_pkTarget) m_pkModifier=m_pkTarget->GetModifierByName(m_kModifierName);
}
}   // namespace f4m_141c64b40

// @f4 0x141c64c40
// NiPSysModifierCtlr::InterpTargetIsCorrectType   nipsysmodifierctlr.cpp:65
namespace f4m_141c64c50 {
// NiPSysModifierCtlr::InterpTargetIsCorrectType
// src: PC_PDB_2019 0x141c64c50

struct NiRTTI;

// Q5: the Gamebryo particle classes are not in the shared headers yet.
struct BSFixedString
{
    void* pData;                    // 0x00  BSStringPool::Entry*

    bool operator==(const BSFixedString& kOther) const
    {
        return pData == kOther.pData;
    }
};

struct NiObject : NiRefObject
{
    virtual const NiRTTI* GetRTTI() const;  // vtable slot 2
};

struct NiRTTI
{
    const char* m_pcName;           // 0x00
    const NiRTTI* m_pkBaseRTTI;     // 0x08

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTest = this;
        while (pkTest != NULL)
        {
            if (pkTest == pkRTTI)
                return true;
            pkTest = pkTest->m_pkBaseRTTI;
        }
        return false;
    }
};

struct NiObjectNET : NiObject
{
    BSFixedString m_kName;          // 0x10
    void* m_spControllers;          // 0x18
    void* pExtra;                   // 0x20
};

struct NiTimeController : NiObject
{
    char m_kFlagsAndTimes[0x38 - sizeof(NiObject)];
    NiObjectNET* m_pkTarget;        // 0x38
    void* m_spNext;                 // 0x40
};

struct NiInterpController : NiTimeController
{
};

struct NiSingleInterpController : NiInterpController
{
    void* m_spInterpolator;         // 0x48
};

struct NiPSysModifier : NiObject
{
    BSFixedString m_kName;          // 0x10
    unsigned int m_uiOrder;         // 0x18
    void* m_pkTarget;               // 0x20
    bool m_bActive;                 // 0x28
};

struct NiPointerModifier          // NiPointer<NiPSysModifier>
{
    NiPSysModifier* m_pObject;      // 0x00
};

struct NiTListItem
{
    NiTListItem* m_pkNext;          // 0x00
    NiTListItem* m_pkPrev;          // 0x08
    NiPointerModifier m_kModifier;  // 0x10
};

struct NiTPointerList
{
    NiTListItem* m_pkHead;          // 0x00
    NiTListItem* m_pkTail;          // 0x08
};

struct NiParticleSystem : NiObjectNET
{
    char m_kParticles[0x170 - sizeof(NiObjectNET)];
    NiTPointerList m_kModifierList; // 0x170
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

protected:
    BSFixedString m_kModifierName;  // 0x50
    NiPSysModifier* m_pkModifier;   // 0x58
};

extern "C" NiRTTI NiParticleSystem_ms_RTTI;                      // NiParticleSystem::ms_RTTI
extern "C" bool BSFixedString_op_not(const BSFixedString*);  // BSFixedString::operator!

bool NiPSysModifierCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    NiParticleSystem* pkParticleSystem = (NiParticleSystem*)pkTarget;
    const BSFixedString& kModifierName = m_kModifierName;

    if (pkTarget == NULL)
        return false;

    const NiRTTI* pkRTTI = pkTarget->GetRTTI();
    if (pkRTTI == NULL || !pkRTTI->IsKindOf(&NiParticleSystem_ms_RTTI))
        return false;

    if (BSFixedString_op_not(&kModifierName))
        return false;

    if (m_pkTarget == NULL)
        return false;

    NiTListItem* pkItem = pkParticleSystem->m_kModifierList.m_pkHead;
    while (pkItem != NULL)
    {
        NiPointerModifier& rspModifier = pkItem->m_kModifier;
        pkItem = pkItem->m_pkNext;
        if (rspModifier.m_pObject != NULL && rspModifier.m_pObject->m_kName == kModifierName)
            return true;
    }

    return false;
}
}   // namespace f4m_141c64c50

// @f4 0x142af2b10
// `dynamic initializer for 'NiPSysModifierCtlr::ms_RTTI''   nipsysmodifierctlr.cpp:20
namespace f4m_142af2b20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierCtlr_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierCtlr type by name.  src: STRING "NiPSysModifierCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierCtlr_ms_RTTI, "NiPSysModifierCtlr", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af2b20
