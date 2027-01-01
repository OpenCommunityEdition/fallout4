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

// @f4 0x141c647d0
// NiPSysModifierCtlr::CopyMembers   nipsysmodifierctlr.cpp:89
namespace f4m_141c647e0 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

struct Member50_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	Member50_Arg1 k50;
};

void NiSingleInterpController_CopyMembers();
void BSFixedString_op_assign(void*, void*);

void NiPSysModifierCtlr_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiSingleInterpController_CopyMembers();
	BSFixedString_op_assign(&apArg1->k50, &apThis->k50);
}
}   // namespace f4m_141c647e0

// @f4 0x141c64810
// NiPSysModifierCtlr::LoadBinary   nipsysmodifierctlr.cpp:120
namespace f4m_141c64820 {
// NiPSysModifierCtlr::LoadBinary (vtable slot 27): loads the base
// controller data, then the modifier name (old or new string format).

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiFixedString
{
	const char* data;
};

struct NiPSysModifierCtlr
{
	char pad00[0x50];
	NiFixedString modifierName;  // +0x50
};

void NiSingleInterpController_LoadBinary(NiPSysModifierCtlr* self, NiStream* stream);
void NiStream_LoadFixedString(NiStream* stream, NiFixedString* str);
void NiStream_LoadCStringAsFixedString(NiStream* stream, NiFixedString* str);

void NiPSysModifierCtlr_LoadBinary(NiPSysModifierCtlr* self, NiStream* stream)
{
	NiSingleInterpController_LoadBinary(self, stream);
	if (stream->fileVersion < 0x14010001)
		NiStream_LoadCStringAsFixedString(stream, &self->modifierName);
	else
		NiStream_LoadFixedString(stream, &self->modifierName);
}
}   // namespace f4m_141c64820

// @f4 0x141c64860
// NiPSysModifierCtlr::LinkObject   nipsysmodifierctlr.cpp:134
namespace f4m_141c64870 {
void NiSingleInterpController_LinkObject();

void NiPSysModifierCtlr_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c64870

// @f4 0x141c64870
// NiPSysModifierCtlr::RegisterStreamables   nipsysmodifierctlr.cpp:149
namespace f4m_141c64880 {
void NiSingleInterpController_RegisterStreamables();

void NiPSysModifierCtlr_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c64880

// @f4 0x141c64880
// NiPSysModifierCtlr::SaveBinary   nipsysmodifierctlr.cpp:154
namespace f4m_141c64890 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void NiSingleInterpController_SaveBinary();
void NiStream_SaveFixedString(unsigned __int64, void*);

void NiPSysModifierCtlr_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiSingleInterpController_SaveBinary();
	NiStream_SaveFixedString(auiArg1, &apThis->k50);
}
}   // namespace f4m_141c64890

// @f4 0x141c648c0
// NiPSysModifierCtlr::IsEqual   nipsysmodifierctlr.cpp:162
namespace f4m_141c648d0 {
// NiPSysModifierCtlr::IsEqual (vtable slot 31): equal when the base
// controller data matches, both interpolators are equal (or both missing) and
// both name the same modifier.
struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysModifierCtlr
{
	char pad00[0x50];
	const char* modifierName;  // +0x50
	NiObject* interpolator;    // +0x58
};

bool NiSingleInterpController_IsEqual(NiPSysModifierCtlr* self, NiPSysModifierCtlr* other);

bool NiPSysModifierCtlr_IsEqual(NiPSysModifierCtlr* self, NiPSysModifierCtlr* other)
{
	if (!NiSingleInterpController_IsEqual(self, other))
		return false;
	if (self->interpolator && !other->interpolator || !self->interpolator && other->interpolator)
		return false;
	if (self->interpolator && other->interpolator && !self->interpolator->IsEqual(other->interpolator))
		return false;
	if (self->modifierName != other->modifierName)
		return false;
	return true;
}
}   // namespace f4m_141c648d0

// @f4 0x141c64940
// NiPSysModifierCtlr::~NiPSysModifierCtlr   nipsysmodifierctlr.cpp:34
namespace f4m_141c64950 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t NiTimeController_dtor(uint64_t);
class DispatchInterface141c64950_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142e276c8[];

uint64_t NiPSysModifierCtlr_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142e276c8);
    BSFixedString_dtor((arg1 + 0x50));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value3 == 0) {
        return NiTimeController_dtor(arg1);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return NiTimeController_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface141c64950_2f*>(value3)->Invoke();
    return NiTimeController_dtor(arg1);
}
}   // namespace f4m_141c64950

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

// @f4 0x141c64a00
// NiPSysModifierCtlr::HandleReset   nipsysmodifierctlr.cpp:54
namespace f4m_141c64a10 {
class NiPSysEmitterCtlr;

void NiPSysModifierCtlr_HandleReset(NiPSysEmitterCtlr*)
{
}
}   // namespace f4m_141c64a10

// @f4 0x141c64a10
// NiPSysModifierCtlr::GetCtlrID   nipsysmodifierctlr.cpp:59
namespace f4m_141c64a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* BSFixedString_QString(void*);

void NiPSysModifierCtlr_GetCtlrID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m50);
}
}   // namespace f4m_141c64a20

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

// @f4 0x141c64ba0
// NiPSysModifierCtlr::NiPSysModifierCtlr   nipsysmodifierctlr.cpp:25
namespace f4m_141c64bb0 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50_Object k50;
	unsigned __int64 u58;
};

extern void* DAT_142e276c8[];
void NiSingleInterpController_ctor();
void BSFixedString_ctor(void*);
void BSFixedString_op_assign(void*, unsigned __int64);

Object* NiPSysModifierCtlr_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	NiSingleInterpController_ctor();
	apThis->pVtable = DAT_142e276c8;
	BSFixedString_ctor(&apThis->k50);
	apThis->u58 = 0;
	BSFixedString_op_assign(&apThis->k50, auiArg1);
	return apThis;
}
}   // namespace f4m_141c64bb0

// @f4 0x141c64c00
// NiPSysModifierCtlr::NiPSysModifierCtlr   nipsysmodifierctlr.cpp:30
namespace f4m_141c64c10 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u58;
};
void NiSingleInterpController_ctor(Object* apThis);
extern void* DAT_142e276c8[];
void BSFixedString_ctor(void* apThis);

Object* NiPSysModifierCtlr_ctor_2(Object* apThis)
{
	NiSingleInterpController_ctor(apThis);
	apThis->pVtable = DAT_142e276c8;
	BSFixedString_ctor(&apThis->k50);
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141c64c10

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

// @f4 0x141c64d00
// NiPSysModifierCtlr::`scalar deleting destructor'
namespace f4m_141c64d10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object2* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e276c8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);
void* NiTimeController_dtor(void*);

void* NiPSysModifierCtlr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e276c8;
    BSFixedString_dtor(&apArg1->m50, apArg2);
    if (apArg1->m48 != 0)
    {
        Object2* value2 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value2->vf1();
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
}   // namespace f4m_141c64d10

// @f4 0x141c64dd0
// NiPSysModifierCtlr::GetRTTI   nipsysmodifierctlr.h:31
namespace f4m_141c64de0 {
struct NiRTTI;
extern const NiRTTI NiPSysModifierCtlr_ms_RTTI;

class NiPSysModifierCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierCtlr::GetRTTI() const
{
    return &NiPSysModifierCtlr_ms_RTTI;
}
}   // namespace f4m_141c64de0

// @f4 0x141c64de0
// NiPSysModifierCtlr::SetModifierName   nipsysmodifierctlr.inl:34
namespace f4m_141c64df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void BSFixedString_op_assign(void*);

void NiPSysModifierCtlr_SetModifierName(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->m50);
}
}   // namespace f4m_141c64df0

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
