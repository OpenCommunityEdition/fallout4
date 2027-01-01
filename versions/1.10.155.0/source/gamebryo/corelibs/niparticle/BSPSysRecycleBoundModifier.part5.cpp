#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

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
