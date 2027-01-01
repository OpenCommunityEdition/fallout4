#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141c7eb90
// BSPSysRecycleBoundModifier::CopyMembers   bspsysrecycleboundmodifier.cpp:92
namespace f4m_141c7eba0 {
extern "C" void NiPSysModifier_CopyMembers(void* self, void* other);

struct Obj_141c7eba0 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

extern "C" void BSPSysRecycleBoundModifier_CopyMembers(Obj_141c7eba0* self, Obj_141c7eba0* other)
{
    NiPSysModifier_CopyMembers(self, other);
    other->unk30 = self->unk30;
    other->unk34 = self->unk34;
    other->unk38 = self->unk38;
    other->unk3c = self->unk3c;
    other->unk40 = self->unk40;
    other->unk44 = self->unk44;
}
}   // namespace f4m_141c7eba0

// @f4 0x141c7ebe0
// BSPSysRecycleBoundModifier::LoadBinary   bspsysrecycleboundmodifier.cpp:132
namespace f4m_141c7ebf0 {
struct Object;

struct Member30_Object
{
	char data[0xc];
};

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member3c_Object k3c;
};

void NiPSysModifier_LoadBinary();
void NiPoint3_LoadBinary(void*, unsigned __int64);
void NiStream_ReadLinkID(unsigned __int64);

void BSPSysRecycleBoundModifier_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiPSysModifier_LoadBinary();
	NiPoint3_LoadBinary(&apThis->k30, auiArg1);
	NiPoint3_LoadBinary(&apThis->k3c, auiArg1);
	NiStream_ReadLinkID(auiArg1);
}
}   // namespace f4m_141c7ebf0

// @f4 0x141c7ec30
// BSPSysRecycleBoundModifier::LinkObject   bspsysrecycleboundmodifier.cpp:143
namespace f4m_141c7ec40 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement) {
                replacement->IncRefCount();
            }
            object = replacement;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// The stream objects are loaded from.
class NiStream {
public:
    NiRefObject* NiStream_GetObjectFromLinkID();
};

// The modifier base.  src: Gamebryo naming
class NiPSysModifier {
public:
    void NiPSysModifier_LinkObject(NiStream& stream);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// A particle modifier that recycles particles leaving a bound around a target object.  src: RTTI
class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    void BSPSysRecycleBoundModifier_LinkObject(NiStream& stream);

    NiPointer<NiRefObject> target;
};

// Links the modifier after loading: the base's links, then the target object from the stream.
void BSPSysRecycleBoundModifier::BSPSysRecycleBoundModifier_LinkObject(NiStream& stream)
{
    NiPSysModifier_LinkObject(stream);
    target = stream.NiStream_GetObjectFromLinkID();
}
}   // namespace f4m_141c7ec40

// @f4 0x141c7ec90
// BSPSysRecycleBoundModifier::RegisterStreamables   bspsysrecycleboundmodifier.cpp:153
namespace f4m_141c7eca0 {
extern "C" bool NiPSysModifier_RegisterStreamables(void* self, void* arg);

struct Cls_141c7eca0 {
    uint8_t unk00[0x48];
    void* ptr48;
};

extern "C" bool BSPSysRecycleBoundModifier_RegisterStreamables(Cls_141c7eca0* self, void* arg)
{
    bool result = NiPSysModifier_RegisterStreamables(self, arg);
    if (result) {
        void* obj = self->ptr48;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x1d]);
            fn(obj, arg);
        }
    }
    return result;
}
}   // namespace f4m_141c7eca0

// @f4 0x141c7ece0
// BSPSysRecycleBoundModifier::SaveBinary   bspsysrecycleboundmodifier.cpp:121
namespace f4m_141c7ecf0 {
struct Object;
class Arg1;

struct Member30_Object
{
	char data[0xc];
};

struct Member3c_Object
{
	char data[0xc];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member3c_Object k3c;
	unsigned __int64 u48;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

void NiPSysModifier_SaveBinary();
void NiPoint3_SaveBinary(void*, Arg1*);

void BSPSysRecycleBoundModifier_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_SaveBinary();
	NiPoint3_SaveBinary(&apThis->k30, apArg1);
	NiPoint3_SaveBinary(&apThis->k3c, apArg1);
	apArg1->V11(apThis->u48);
}
}   // namespace f4m_141c7ecf0

// @f4 0x141c7edb0
// BSPSysRecycleBoundModifier::CreateObject   bspsysrecycleboundmodifier.cpp:116
namespace f4m_141c7edc0 {
// Allocates and constructs a 0x50-byte object with the TLS allocation context set to 62 for the duration
// (restored by an RAII guard).

extern __declspec(thread) int32_t etMemContextS;

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Object141c7ee50
{
	Object141c7ee50* BSPSysRecycleBoundModifier_ctor() throw();

};

struct AllocContextGuard
{
	AllocContextGuard(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	~AllocContextGuard() { etMemContextS = saved; }

	int32_t saved;
};

Object141c7ee50* BSPSysRecycleBoundModifier_CreateObject()
{
	AllocContextGuard guard(62);
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	void* mem = DAT_1438cc980.MemoryManager_Allocate(0x50, 0, false);
	return mem ? static_cast<Object141c7ee50*>(mem)->BSPSysRecycleBoundModifier_ctor() : 0;
}
}   // namespace f4m_141c7edc0

// @f4 0x141c7ee40
// BSPSysRecycleBoundModifier::BSPSysRecycleBoundModifier   bspsysrecycleboundmodifier.cpp:24
namespace f4m_141c7ee50 {
// The particle-system modifier constructor this type chains to.  src: reasoned name
extern "C" void NiPSysModifier_ctor(void* self, const void* pName, uint32_t uiSize);

// The vtable of BSPSysRecycleBoundModifier.  src: RTTI
extern "C" char DAT_142e2cf18[];

// The bounds of the two radius triples.  src: reasoned name
extern "C" const float NiPoint3_ZERO;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;

// The parameter block passed to the base constructor.  src: reasoned name
extern "C" char BSPSysRecycleBoundModifier_ModifierTagS[];

// A recycle-bound modifier: two radius triples and a trailing pointer.
// src: RTTI (BSPSysRecycleBoundModifier)
struct BSPSysRecycleBoundModifier
{
    void*  m_pVtable;      // +0x00
    char   m_auGap08[0x28];
    float  m_fBound0;      // +0x30
    float  m_fBound1;      // +0x34
    float  m_fBound2;      // +0x38
    float  m_fBound3;      // +0x3c
    float  m_fBound4;      // +0x40
    float  m_fBound5;      // +0x44
    void*  m_pOwner;       // +0x48
};

// Builds a recycle-bound modifier with both radius triples at their defaults.
// src: reasoned name
BSPSysRecycleBoundModifier* BSPSysRecycleBoundModifier_ctor(BSPSysRecycleBoundModifier* self)
{
    NiPSysModifier_ctor(self, BSPSysRecycleBoundModifier_ModifierTagS, 0x1964);
    self->m_pVtable = DAT_142e2cf18;

    self->m_fBound0 = NiPoint3_ZERO;
    self->m_fBound1 = DAT_145c08da4;
    self->m_fBound2 = DAT_145c08da8;
    self->m_fBound3 = NiPoint3_ZERO;
    self->m_fBound4 = DAT_145c08da4;
    self->m_fBound5 = DAT_145c08da8;

    self->m_pOwner = NULL;
    return self;
}
}   // namespace f4m_141c7ee50

// @f4 0x141c7eed0
// BSPSysRecycleBoundModifier::~BSPSysRecycleBoundModifier   bspsysrecycleboundmodifier.cpp:29
namespace f4m_141c7eee0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e2cf18[];
void NiPSysModifier_dtor(Object* apThis);

void BSPSysRecycleBoundModifier_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e2cf18;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
}
}   // namespace f4m_141c7eee0

// @f4 0x141c7f440
// BSPSysRecycleBoundModifier::ProcessClone   bspsysrecycleboundmodifier.cpp:102
namespace f4m_141c7f450 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiParticleSystem;

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* FindEntry(Entry* entries, unsigned int hash, const Key& key) const {
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = &entries[(size - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;

protected:
    bool GetAt(const Key& key, Value& value) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : BSTHashMapTraits<Key, Value>, private Table<Key, Value> {
public:
    using Table<Key, Value>::GetAt;
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    BSTHashMap<NiObject*, bool> m_kProcessMap;
};

class NiPSysModifier : public NiObject {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    NiPoint3 m_kBoundMin;
    NiPoint3 m_kBoundMax;
    NiPointer<NiAVObject> m_spBoundObject;
};

// src: PC_PDB_2019 0x141c7f450
void BSPSysRecycleBoundModifier::ProcessClone(NiCloningProcess& process) {
    static_assert(sizeof(NiPSysModifier) == 0x30, "NiPSysModifier layout");
    static_assert(sizeof(BSTHashMap<NiObject*, NiObject*>) == 0x30, "clone map layout");
    NiPSysModifier::ProcessClone(process);

    NiObject* clone = nullptr;
    process.m_kCloneMap.GetAt(this, clone);
    NiObject* boundClone = nullptr;
    process.m_kCloneMap.GetAt(m_spBoundObject, boundClone);
    static_cast<BSPSysRecycleBoundModifier*>(clone)->m_spBoundObject = static_cast<NiAVObject*>(boundClone);
}
}   // namespace f4m_141c7f450

// @f4 0x141c7f550
// CreateNS_BSPSysRecycleBoundModifier::Create   bspsysrecycleboundmodifier.cpp:116
namespace f4m_141c7f560 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysRecycleBoundModifier_CreateObject();

void CreateNS_BSPSysRecycleBoundModifier_Create(void)
{
    BSPSysRecycleBoundModifier_CreateObject();
    return;
}
}   // namespace f4m_141c7f560

// @f4 0x141c7f560
// BSPSysRecycleBoundModifier::`scalar deleting destructor'
namespace f4m_141c7f570 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e2cf18[];
void NiPSysModifier_dtor(Object* apThis);

Object* BSPSysRecycleBoundModifier_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e2cf18;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c7f570

// @f4 0x141c7f5e0
// BSPSysRecycleBoundModifier::GetRTTI   bspsysrecycleboundmodifier.h:28
namespace f4m_141c7f5f0 {
struct NiRTTI;
extern const NiRTTI BSPSysRecycleBoundModifier_ms_RTTI;

class BSPSysRecycleBoundModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysRecycleBoundModifier::GetRTTI() const
{
    return &BSPSysRecycleBoundModifier_ms_RTTI;
}
}   // namespace f4m_141c7f5f0

// @f4 0x142af3f50
// `dynamic initializer for 'BSPSysRecycleBoundModifier::ModifierTagS''   bspsysrecycleboundmodifier.cpp:16
namespace f4m_142af3f60 {
class BSFixedString;

extern BSFixedString BSPSysRecycleBoundModifier_ModifierTagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ModifierTagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPSysRecycleBoundModifierFixedString()
{
    BSFixedString_ctor(&BSPSysRecycleBoundModifier_ModifierTagS, "BSPSysRecycleBoundModifier");
    atexit_f(destroy_ModifierTagS);
}
}   // namespace f4m_142af3f60

// @f4 0x142af3f80
// `dynamic initializer for 'BSPSysRecycleBoundModifier::ms_RTTI''   bspsysrecycleboundmodifier.cpp:18
namespace f4m_142af3f90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysRecycleBoundModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysRecycleBoundModifier type by name.  src: STRING "BSPSysRecycleBoundModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysRecycleBoundModifier_ms_RTTI, "BSPSysRecycleBoundModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3f90

// @f4 0x142bfe2b0
// `dynamic atexit destructor for 'BSPSysRecycleBoundModifier::ModifierTagS''
namespace f4m_142bfe2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPSysRecycleBoundModifier_ModifierTagS;
void BSFixedString_dtor(void *object);

void destroy_ModifierTagS() { BSFixedString_dtor(&BSPSysRecycleBoundModifier_ModifierTagS); }
}   // namespace f4m_142bfe2c0
