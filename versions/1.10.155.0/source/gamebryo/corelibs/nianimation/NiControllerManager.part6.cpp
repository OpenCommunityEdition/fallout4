#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <cstdint>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141c0c080
// NiControllerManager::CreateClone   nicontrollermanager.cpp:874
namespace f4m_141c0c090 {
// The per-thread scratch flag at TLS offset 0x9c0.  src: reasoned name (TLS family)
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// Constructs the controller manager in the given storage and returns it.  src: RTTI
// (the constructor stores ??_7NiControllerManager@@6B@)
extern "C" void* NiControllerManager_ctor(void* memory);

// Binds the new manager to the owner.  src: traced callee
extern "C" void NiControllerManager_CopyMembers(void* self, void* manager, void* arg);

// Holds the thread flag while the manager is built.  src: reasoned name
struct ThreadFlagGuard {
    int32_t saved;
};

// Creates a controller manager under the thread's busy flag and hands it to the
// owner.  src: reasoned name
void* NiControllerManager_CreateClone(void* self, void* arg)
{
    ThreadFlagGuard guard;
    guard.saved = etMemContextS;
    etMemContextS = 0x74;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* memory = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0xc8, 0, false);
    void* manager = memory ? NiControllerManager_ctor(memory) : NULL;

    NiControllerManager_CopyMembers(self, manager, arg);

    etMemContextS = guard.saved;
    return manager;
}
}   // namespace f4m_141c0c090

// @f4 0x141c0c140
// NiControllerManager::CopyMembers   nicontrollermanager.cpp:878
namespace f4m_141c0c150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x2];
    unsigned short m5a; // +0x5a
    uint8_t pad5c[0x4c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object4* mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object6* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object5* vf26(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void* NiTimeController_CopyMembers(void*, void*, void*);
void* NiControllerManager_AddSequence(void*, void*, void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void NiControllerManager_CopyMembers(Object* apArg1, Object2* apArg2, void* apArg3)
{
    NiTimeController_CopyMembers(apArg1, apArg2, apArg3);
    apArg2->ma8 = apArg1->ma8;
    int value9 = 0;
    if (0 < apArg1->m5a)
    {
        int cur = 0;
        do
        {
            if ((((void**)apArg1->m50)[(unsigned int)cur]) != 0)
            {
                Object3* sub = (Object3*)(((void**)apArg1->m50)[(unsigned int)cur]);
                void* result2 = sub->vf26(apArg3);
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 = DAT_1458d4178 | 1;
                    BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
                    atexit_f(QEmptyString_2_destroy_empty);
                }
                NiControllerManager_AddSequence(apArg2, result2, DAT_1458d4170, 0);
            }
            cur = cur + 1;
        } while (((unsigned int)(cur)) < (unsigned int)apArg1->m5a);
        value9 = cur;
    }
    if (apArg1->mc0 != 0)
    {
        Object5* result6 = (Object5*)apArg1->mc0->vf26(apArg3);
        if ((void*)apArg2->mc0 != (void*)result6)
        {
            Object6* value12 = apArg2->mc0;
            if (result6 != 0)
            {
                void* value11 = apArg2->mc0;
                _InterlockedIncrement((long*)&result6->m8);
                value12 = (Object6*)value11;
            }
            apArg2->mc0 = (Object6*)result6;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_141c0c150

// @f4 0x141c0c260
// NiControllerManager::LoadBinary   nicontrollermanager.cpp:1007
namespace f4m_141c0c270 {
uint64_t NiTimeController_LoadBinary();
class DispatchInterface141c0c270_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ReadMultipleLinkIDs(uint64_t);
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c0c270_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiControllerManager_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    NiTimeController_LoadBinary();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult501 = reinterpret_cast<DispatchInterface141c0c270_32*>(value261)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult501);
    const uint8_t value601 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = static_cast<uint8_t>(value601 != 0);
    NiStream_ReadMultipleLinkIDs(arg2);
    const uint64_t callResult821 = NiStream_ResolveLinkID(arg2);
    const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
    if (!(value871 == callResult821)) {
        if (!(callResult821 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult821)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0xc0) = callResult821;
        if (!(value871 == 0)) {
            const uint32_t atomicValue1201 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value871)->value));
            if (!(atomicValue1201 != 0)) {
                const uint64_t value1261 = *reinterpret_cast<const uint64_t*>(value871);
                const uint64_t callResult1291 = reinterpret_cast<DispatchInterface141c0c270_81*>(value871)->Invoke();
                return callResult1291;
            } else {
                return callResult821;
            }
        } else {
            return callResult821;
        }
    } else {
        return callResult821;
    }
}
}   // namespace f4m_141c0c270

// @f4 0x141c0c300
// NiControllerManager::LinkObject   nicontrollermanager.cpp:1020
namespace f4m_141c0c310 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void* NiTimeController_LinkObject(void*, void*);
void* NiStream_GetObjectFromLinkID(void*);
int NiStream_GetNumberOfLinkIDs(void*);
void* NiControllerManager_AddSequence(void*, void*, void*, int);
void* NiTArray_SetSize(void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void NiControllerManager_LinkObject(Object* apArg1, void* apArg2)
{
    NiTimeController_LinkObject(apArg1, apArg2);
    int result2 = NiStream_GetNumberOfLinkIDs(apArg2);
    NiTArray_SetSize(&apArg1->m48, result2);
    unsigned __int64 value9 = result2;
    if (result2 != 0)
    {
        unsigned __int64 cur = (unsigned int)result2;
        void* result4;
        do
        {
            result4 = NiStream_GetObjectFromLinkID(apArg2);
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 = DAT_1458d4178 | 1;
                BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
                atexit_f(QEmptyString_2_destroy_empty);
            }
            NiControllerManager_AddSequence(apArg1, result4, DAT_1458d4170, 0);
            cur = cur - 1;
        } while ((cur) != 0);
        value9 = cur;
    }
}
}   // namespace f4m_141c0c310

// @f4 0x141c0c580
// NiControllerManager::SaveBinary   nicontrollermanager.cpp:984
namespace f4m_141c0c590 {
// Binary output stream; the position advances by what each write reports.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t DoWrite(const void* buffer, uint32_t bytes);

    void Write(const void* buffer, uint32_t bytes) { position += DoWrite(buffer, bytes); }

    uint64_t position;  // 0x08
};

class NiObject;

// Serialisation stream.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveLinkID(NiObject* object);

    uint8_t pad008[0x398];
    NiBinaryStream* output;  // 0x3a0
};

// Controller that runs animation sequences.
class NiControllerManager
{
public:
    void NiControllerManager_SaveBinary(NiStream& stream);

    uint8_t pad00[0x50];
    NiObject** sequences;     // 0x50
    uint8_t pad58[2];
    uint16_t sequenceCount;   // 0x5a
    uint8_t pad5c[0x4c];
    bool cumulative;          // 0xa8
    uint8_t pada9[0x17];
    NiObject* objectPalette;  // 0xc0
};

void NiTimeController_SaveBinary(NiControllerManager* manager, NiStream& stream);

// Saves the base controller, the cumulative flag, the sequence links and the object palette link.
void NiControllerManager::NiControllerManager_SaveBinary(NiStream& stream)
{
    NiTimeController_SaveBinary(this, stream);
    bool saveCumulative = cumulative;
    stream.output->Write(&saveCumulative, 1);
    uint32_t count = sequenceCount;
    stream.output->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (sequences[i])
            stream.SaveLinkID(sequences[i]);
    }
    stream.SaveLinkID(objectPalette);
}
}   // namespace f4m_141c0c590

// @f4 0x141c0c850
// NiControllerManager::CreateObject   nicontrollermanager.cpp:1003
namespace f4m_141c0c860 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* NiControllerManager_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141c0c860 {
    uint32_t prev;

    AutoTag_141c0c860(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_141c0c860()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_141c0c860()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xc8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141c0c860()
{
    AutoTag_141c0c860 guard(0x74);
    void* obj = MemoryManager_Allocate(GetMemMgr_141c0c860(), 0xc8, 0, false);
    if (obj) {
        return NiControllerManager_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_141c0c860

// @f4 0x141c0cc30
// NiControllerManager::Update   nicontrollermanager.cpp:71
namespace f4m_141c0cc40 {
// src: PC_PDB_2019 0x141c0cc40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiCamera;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetSize, GetAt, RemoveAt): an unordered set, removal moves the last item into the gap
template <class T>
class NiTPrimitiveSet
{
public:
    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAt(unsigned int uiIndex) { m_pBase[uiIndex] = m_pBase[--m_uiUsed]; }

private:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

// src: PDB 1.10.155 (members, the virtual destructor, Update, GetActive)
class NiTimeController
{
public:
    virtual ~NiTimeController();
    virtual void Update(NiUpdateData& UpdateData);

    // 0x0008: the flag for an active controller
    bool GetActive() const { return m_uFlags.GetBit(0x0008); }

protected:
    uint8_t unknown008[0x8];
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    uint8_t unknown012[0x4E];
};

// src: PDB 1.10.155 (members, the animation states with their literal values, GetState, Update)
class NiControllerSequence
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ANIMATING = 1,
        EASEIN = 2,
        EASEOUT = 3,
        TRANSSOURCE = 4,
        TRANSDEST = 5,
        MORPHSOURCE = 6
    };

    AnimState GetState() const { return m_eState; }
    void Update(float fTime, bool bUpdateInterpolators);

private:
    uint8_t unknown000[0x68];
    AnimState m_eState;
};

// src: PDB 1.10.155 (base, member, Update and its parameter)
class NiControllerManager : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

private:
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
};

// Updates every active sequence at the frame's time and drops the ones that have finished. Nothing while the manager
// itself is inactive.
void NiControllerManager::Update(NiUpdateData& UpdateData)
{
    if (!GetActive())
    {
        return;
    }

    for (unsigned int i = 0; i < m_kActiveSequences.GetSize(); i++)
    {
        NiControllerSequence* sequence = m_kActiveSequences.GetAt(i);
        sequence->Update(UpdateData.fTime, true);

        if (sequence->GetState() == NiControllerSequence::INACTIVE)
        {
            // the last sequence moves into this slot: look at it again
            m_kActiveSequences.RemoveAt(i);
            i--;
        }
    }
}
}   // namespace f4m_141c0cc40

// @f4 0x141c0d560
// NiControllerManager::RemoveSequence   nicontrollermanager.cpp:225
namespace f4m_141c0d570 {
struct Arg1;
struct Object;
struct Arg2;
class Type3_0;

void BSCRC32_GenerateCRC(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x70];
	HashTable0 k70;
};
#pragma pack(pop)

struct Arg2
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

void NiControllerManager_RemoveSequence(Object*, unsigned __int64, Arg2*);

void NiControllerManager_RemoveSequence_2(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 hv0;
	bool r0 = Get(apThis->k70, apArg1->u0, hv0);
	if (r0)
	{
	NiControllerManager_RemoveSequence(apThis, hv0, apArg2);
	return;
	}
	Type3_0* v0 = (Type3_0*)apArg2->p0;
	if (v0)
	{
	apArg2->p0 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
}
}   // namespace f4m_141c0d570

// @f4 0x141c0d630
// NiControllerManager::RemoveSequence   nicontrollermanager.cpp:240
namespace f4m_141c0d640 {
struct NiControllerSequence;

struct NiPointer
{
    NiControllerSequence* m_pObject;
};

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    volatile long m_uiRefCount;
};

__declspec(noalias) void NiControllerManager_RemoveSequence(void*, NiControllerSequence*, NiPointer*);

void NiControllerManager_RemoveSequence_3(void* a1, NiControllerSequence* pkSequence, void* a3)
{
    NiPointer spsequence;
    spsequence.m_pObject = 0;
    NiControllerManager_RemoveSequence(a1, pkSequence, &spsequence);
    if (spsequence.m_pObject)
    {
        if (_InterlockedDecrement(&spsequence.m_pObject->m_uiRefCount) == 0)
        {
            return spsequence.m_pObject->vf1();
        }
    }
}
}   // namespace f4m_141c0d640

// @f4 0x141c0d990
// NiControllerManager::RemoveAllSequences   nicontrollermanager.cpp:289
namespace f4m_141c0d9a0 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void RemoveAll() {
        for (unsigned short i = 0; i < m_usSize; i++) {
            m_pBase[i] = 0;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Called on each entry's key and value as it is cleared.
    static void NoOpFunctor(const key_type& aKey, const mapped_type& aValue);

    void Clear() {
        if (Allocator.pEntries) {
            entry_type* pEntry = Allocator.pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = nullptr;
                    pEntry->key.~key_type();
                }
                ++pEntry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

class NiControllerSequence;
class NiControllerManager;
class BSAnimNoteListener;

typedef BSTScatterTableTraits<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage> >,
                              8>
    SequenceMapTraits;

class NiControllerSequence : public NiObject {
public:
    void ClearTargets();
    void SetOwner(NiControllerManager* pkOwner) { m_pkOwner = pkOwner; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    NiControllerManager* m_pkOwner;    // +0x60
};

class NiTimeController : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiControllerManager : public NiTimeController {
public:
    void RemoveAllSequences();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    BSTScatterTableKernel<SequenceMapTraits> m_kStringMap;                  // +0x70
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0d9a0
void NiControllerManager::RemoveAllSequences()
{
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence) {
            pkSequence->ClearTargets();
            pkSequence->SetOwner(nullptr);
        }
    }
    m_kSequenceArray.RemoveAll();
    m_kStringMap.Clear();
}
}   // namespace f4m_141c0d9a0

// @f4 0x141c0da80
// NiControllerManager::DeactivateSequenceAndRemoveFromActive   nicontrollermanager.cpp:1174
namespace f4m_141c0da90 {
class NiControllerSequence
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);
};

template <class T>
class NiTPrimitiveSet
{
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
    unsigned int m_uiGrowBy;

    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int i) const { return m_pBase[i]; }
    void SetAt(unsigned int i, const T& e) { m_pBase[i] = e; }
    void RemoveAtAndFill(unsigned int i)
    {
        --m_uiUsed;
        m_pBase[i] = m_pBase[m_uiUsed];
    }
};

class NiControllerManager
{
public:
    char pad00[0x60];
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;     // 0x60

    bool DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence);
};

// src: PC_PDB_2019 0x141c0da90
bool NiControllerManager::DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence)
{
    bool bRemoved = false;
    if (apSequence->Deactivate(0.0f, false))
    {
        for (unsigned int i = 0; i < m_kActiveSequences.GetSize() && !bRemoved; i++)
        {
            if (m_kActiveSequences.GetAt(i) == apSequence)
            {
                m_kActiveSequences.RemoveAtAndFill(i);
                bRemoved = true;
            }
        }
    }
    return bRemoved;
}
}   // namespace f4m_141c0da90

// @f4 0x141c0db00
// NiControllerManager::CrossFade   nicontrollermanager.cpp:308
namespace f4m_141c0db10 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

class NiObjectNET;
class NiControllerSequence;

class NiTimeController : public NiObject {
public:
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
    void* m_spNext;
};

// Q14: layout stand-in for NiTObjectArray<NiPointer<NiControllerSequence> > (not used by this function)
struct NiControllerSequenceArray {
    void* vtbl;
    NiControllerSequence** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy. It reads the key object itself as a 64-bit value (not the string's
// member): only this form gives the original's stack slots for the three hash temporaries
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const entry_type* pEntry = this->GetAt(pEntries, HashKey(arKey), arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    void* unk18;
    entry_type* pEntries;
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
        bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName);
    bool CrossFade(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
        bool bStartOver, float fWeight, NiControllerSequence* pkTimeSyncSeq);

    NiControllerSequenceArray m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0db10
bool NiControllerManager::CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
    bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    if (m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence)) {
        NiControllerSequence* pkDestSequence;
        if (m_kStringMap.GetAt(kDestSequenceName, pkDestSequence)) {
            if (kTimeSyncSeqName.QString()) {
                NiControllerSequence* pkTimeSyncSeq;
                if (!m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
                    return false;
                return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, pkTimeSyncSeq);
            }
            return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, 0);
        }
    }
    return false;
}
}   // namespace f4m_141c0db10

// @f4 0x141c0dd00
// NiControllerManager::CrossFade   nicontrollermanager.cpp:346
namespace f4m_141c0dd10 {
struct NiControllerSequence;
struct Entry;
struct NiControllerManager;

struct NiControllerSequence
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknownVirtual068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140(float, int);

    uint8_t unknown008[0x60];
    int unknown068;
};

struct Entry
{
    uint8_t unknown000[0x68];
    int unknown068;
};

struct NiControllerManager
{
    bool CrossFade(NiControllerSequence*, Entry*, float, int, bool, float, void*);

};

bool NiControllerSequence_Activate(Entry*, char, bool, float, float, void*, bool);  // NiControllerSequence::Activate (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
bool NiControllerManager::CrossFade(NiControllerSequence* sourceSequence, Entry* destSequence, float duration, int priority, bool startOver, float weight, void* timeSyncSeq)
{
    bool flag;

    if (sourceSequence->unknown068 != 0 && destSequence->unknown068 == 0)
    {
        sourceSequence->unknown140(duration, 0);
        flag = NiControllerSequence_Activate(destSequence, (char)priority, startOver, weight, duration, timeSyncSeq, false);
        return flag;
    }
    return false;
}
}   // namespace f4m_141c0dd10

// @f4 0x141c0dd90
// NiControllerManager::BlendFromSequence   nicontrollermanager.cpp:369
namespace f4m_141c0dda0 {
// src: PC_PDB_2019 0x141c0dda0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromSequence overloads and their parameters)
class NiControllerManager
{
public:
    bool BlendFromSequence(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        const BSFixedString& kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        NiControllerSequence* pkTimeSyncSeq);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from one sequence to another, both named; the sequence to keep time with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromSequence(const BSFixedString& kSourceSequenceName,
    const BSFixedString& kDestSequenceName, float fDuration, const BSFixedString& kDestTextKey, int iPriority,
    float fSourceWeight, float fDestWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence) ||
        !m_kStringMap.GetAt(kDestSequenceName, pkDestSequence))
        return false;

    NiControllerSequence* pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;

    return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration, kDestTextKey, iPriority, fSourceWeight,
        fDestWeight, pkTimeSyncSeq);
}
}   // namespace f4m_141c0dda0

// @f4 0x141c0dfb0
// NiControllerManager::BlendFromSequence   nicontrollermanager.cpp:399
namespace f4m_141c0dfc0 {
// src: PC_PDB_2019 0x141c0dfc0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// NiControllerSequence::StartBlend (src: PDB 1.10.155), called on the source sequence; not in the shared map
bool NiControllerSequence_StartBlend(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration,
    float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);

// src: PDB 1.10.155 (member, both BlendFromSequence overloads and their parameters)
class NiControllerManager
{
public:
    bool BlendFromSequence(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
        float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight,
        const BSFixedString& kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight,
        NiControllerSequence* pkTimeSyncSeq)
    {
        return NiControllerSequence_StartBlend(pkSourceSequence, pkDestSequence, fDuration, fDestFrame, iPriority, fSourceWeight,
            fDestWeight, pkTimeSyncSeq);
    }

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from one sequence to another, both named, starting the destination at fDestFrame; the sequence to keep time
// with is optional (an empty name). Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromSequence(const BSFixedString& kSourceSequenceName,
    const BSFixedString& kDestSequenceName, float fDuration, float fDestFrame, int iPriority, float fSourceWeight,
    float fDestWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence) ||
        !m_kStringMap.GetAt(kDestSequenceName, pkDestSequence))
        return false;

    NiControllerSequence* pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;

    return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration, fDestFrame, iPriority, fSourceWeight,
        fDestWeight, pkTimeSyncSeq);
}
}   // namespace f4m_141c0dfc0

// @f4 0x141c0e1d0
// NiControllerManager::StopBlendFromSequence   nicontrollermanager.cpp:425
namespace f4m_141c0e1e0 {
class NiControllerSequence;
struct SequenceVTable_141c0e1e0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0e1e0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace f4m_141c0e1e0

// @f4 0x141c0e330
// NiControllerManager::StopBlendFromSequence   nicontrollermanager.cpp:445
namespace f4m_141c0e340 {
class Arg1;
class Arg2;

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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};

class Arg2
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};



unsigned char NiControllerManager_StopBlendFromSequence(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 1);
	apArg2->V40(afArg3, 1);
	return 1;
}
}   // namespace f4m_141c0e340

// @f4 0x141c0e380
// NiControllerManager::Morph   nicontrollermanager.cpp:458
namespace f4m_141c0e390 {
class NiControllerSequence
{
public:
    bool StartMorph(NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
                    float fSourceWeight, float fDestWeight);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

// BSTHashMap<BSFixedString, NiControllerSequence *, BSTDefaultScatterTable>
struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }

        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e390
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Morph(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
               float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
};

// src: PC_PDB_2019 0x141c0e390
bool NiControllerManager::Morph(const BSFixedString& kSourceSequenceName,
                                const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
                                float fSourceWeight, float fDestWeight)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return pkSourceSequence->StartMorph(pkDestSequence, fDuration, iPriority,
                                        fSourceWeight, fDestWeight);
}
}   // namespace f4m_141c0e390

// @f4 0x141c0e520
// NiControllerManager::StopMorph   nicontrollermanager.cpp:488
namespace f4m_141c0e530 {
class NiControllerSequence;
struct SequenceVTable_141c0e1e0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0e1e0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool NiControllerManager_StopMorph(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::NiControllerManager_StopMorph(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace f4m_141c0e530

// @f4 0x141c0e680
// NiControllerManager::StopMorph   nicontrollermanager.cpp:505
namespace f4m_141c0e690 {
struct Cls_141c0e690 {
    void* vtable;
};

extern "C" bool NiControllerManager_StopMorph_2(Cls_141c0e690* self, Cls_141c0e690* a, Cls_141c0e690* b, float f)
{
    void** vtA = *reinterpret_cast<void***>(a);
    typedef void (*Fn)(Cls_141c0e690*, float, bool);
    Fn fnA = reinterpret_cast<Fn>(vtA[0x140 / 8]);
    fnA(a, f, true);
    void** vtB = *reinterpret_cast<void***>(b);
    Fn fnB = reinterpret_cast<Fn>(vtB[0x140 / 8]);
    fnB(b, f, true);
    return true;
}
}   // namespace f4m_141c0e690

// @f4 0x141c0e6d0
// NiControllerManager::ClearCumulativeAnimations   nicontrollermanager.cpp:516
namespace f4m_141c0e6e0 {
// src: PC_PDB_2019 0x141c0e6e0 (Gamebryo/CoreLibs/NiAnimation/NiControllerManager.cpp)

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// src: PC_PDB_2019 (NiObject, reduced: the RTTI vslot)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkIter = GetRTTI(); pkIter; pkIter = pkIter->GetBaseRTTI())
        {
            if (pkIter == pkRTTI)
                return true;
        }
        return false;
    }
};

class NiInterpolator : public NiObject
{
};

// src: PC_PDB_2019 (NiBlendAccumTransformInterpolator)
class NiBlendAccumTransformInterpolator : public NiInterpolator
{
public:
    void ClearAccumulatedTransform();
};

extern NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;   // NiBlendAccumTransformInterpolator::ms_RTTI
extern NiRTTI NiTransformController_ms_RTTI;   // NiTransformController::ms_RTTI

class NiTimeController;

// src: PC_PDB_2019 (NiObjectNET)
class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTimeController, reduced: the interpolator vslot 54)
class NiTimeController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
};

// src: PC_PDB_2019 (NiControllerSequence, reduced)
class NiControllerSequence
{
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    char m_base[0x90];             // 00
    NiAVObject* m_pkAccumRoot;     // 90
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiControllerSequence> >, reduced)
class NiSequenceArray
{
public:
    unsigned int GetSize() const { return m_usSize; }
    NiControllerSequence* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* pVtable;                      // 00
    NiControllerSequence** m_pBase;     // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
};

// src: PC_PDB_2019 (NiControllerManager)
class NiControllerManager
{
public:
    void ClearCumulativeAnimations();

    char m_base[0x48];                     // 00 NiTimeController
    NiSequenceArray m_kSequenceArray;      // 48
    char m_pad60[0xA8 - 0x60];
    bool m_bCumulative;                    // A8
};

void NiControllerManager::ClearCumulativeAnimations()
{
    if (m_bCumulative)
    {
        for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
        {
            if (m_kSequenceArray.GetAt(ui))
            {
                NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
                NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
                if (pkAccumRoot)
                {
                    NiTimeController* pkCtlr = pkAccumRoot->GetController(&NiTransformController_ms_RTTI);
                    if (pkCtlr)
                    {
                        NiInterpolator* pkInterp = pkCtlr->GetInterpolator(0);
                        if (pkInterp)
                        {
                            NiBlendAccumTransformInterpolator* pkBlendInterp = (NiBlendAccumTransformInterpolator*)(pkInterp->IsKindOf(&NiBlendAccumTransformInterpolator_ms_RTTI) ? pkInterp : 0);
                            if (pkBlendInterp)
                                pkBlendInterp->ClearAccumulatedTransform();
                        }
                    }
                }
                break;
            }
        }
    }
}
}   // namespace f4m_141c0e6e0

// @f4 0x141c0e7b0
// NiControllerManager::GetAccumulatedTransform   nicontrollermanager.cpp:568
namespace f4m_141c0e7c0 {
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();

    bool IsKindOf(const NiRTTI* pkRTTI) const {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    return pkObject->IsKindOf(pkRTTI);
}

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiTimeController;
class NiQuatTransform;

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class NiAVObject : public NiObjectNET {
};

class NiInterpolator : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual bool GetValue(NiQuatTransform& kValue) const;
};

class NiBlendInterpolator : public NiInterpolator {
};

class NiBlendTransformInterpolator : public NiBlendInterpolator {
};

// NiBlendAccumTransformInterpolator::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;

class NiBlendAccumTransformInterpolator : public NiBlendTransformInterpolator {
};

class NiTimeController : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiInterpController : public NiTimeController {
public:
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
};

class NiSingleInterpController : public NiInterpController {
};

// NiTransformController::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI NiTransformController_ms_RTTI;

class NiTransformController : public NiSingleInterpController {
};

class NiControllerSequence : public NiObject {
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    NiAVObject* m_pkAccumRoot;    // +0x90
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

class BSAnimNoteListener;
class NiAVObjectPalette;

class NiControllerManager : public NiTimeController {
public:
    bool GetAccumulatedTransform(NiQuatTransform& kTransform) const;

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    void* pUnknown70;                                                        // m_kStringMap (BSTHashMap) at +0x70
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0e7c0
bool NiControllerManager::GetAccumulatedTransform(NiQuatTransform& kTransform) const
{
    if (!m_bCumulative) {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        if (m_kSequenceArray.GetAt(ui)) {
            NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
            NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
            if (pkAccumRoot) {
                NiTransformController* pkCtlr = static_cast<NiTransformController*>(pkAccumRoot->GetController(&NiTransformController_ms_RTTI));
                if (pkCtlr) {
                    NiInterpolator* pkInterp = pkCtlr->GetInterpolator();
                    if (pkInterp) {
                        NiBlendAccumTransformInterpolator* pkAccumInterp = static_cast<NiBlendAccumTransformInterpolator*>(
                            NiIsKindOf(&NiBlendAccumTransformInterpolator_ms_RTTI, pkInterp) ? pkInterp : nullptr);
                        if (pkAccumInterp) {
                            return pkAccumInterp->GetValue(kTransform);
                        }
                    }
                }
            }
            break;
        }
    }
    return false;
}
}   // namespace f4m_141c0e7c0

// @f4 0x141c0e8a0
// NiControllerManager::SetAccumulatedTransform   nicontrollermanager.cpp:542
namespace f4m_141c0e8b0 {
// When enabled, takes the first child of the node, looks up its named extra object, asks that for its controller and,
// when the controller is of the expected NiRTTI type, passes it the argument.

struct NiRTTI
{
	const char* name;        // 00
	const NiRTTI* baseRTTI;  // 08
};

extern const NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;  // RTTI of the controller type
extern const char NiTransformController_ms_RTTI;    // name of the extra object

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual NiObject* GetController(uint32_t a_index);  // slot 54

	bool IsKindOf(const NiRTTI& a_rtti)
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == &a_rtti)
				return true;
		}
		return false;
	}

	void NiBlendAccumTransformInterpolator_SetAccumulatedTransform(void* a_argument);
};

NiObject* NiObjectNET_GetController(NiObject* a_object, const char* a_name);

struct ChildNode
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	NiObject* extraOwner;  // 90
};

struct ParentNode
{
	void NiControllerManager_SetAccumulatedTransform(void* a_argument);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	ChildNode** children;   // 50
	uint16_t unk58;         // 58
	uint16_t childCount;    // 5A
	uint32_t unk5C;         // 5C
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	bool enabled;           // A8
};

void ParentNode::NiControllerManager_SetAccumulatedTransform(void* a_argument)
{
	if (!enabled)
		return;
	for (uint32_t i = 0; i < childCount; ++i) {
		if (children[i]) {
			NiObject* owner = children[i]->extraOwner;
			if (!owner)
				return;
			NiObject* extra = NiObjectNET_GetController(owner, &NiTransformController_ms_RTTI);
			if (!extra)
				return;
			NiObject* controller = extra->GetController(0);
			if (!controller)
				return;
			NiObject* cast = controller->IsKindOf(NiBlendAccumTransformInterpolator_ms_RTTI) ? controller : 0;
			if (cast)
				cast->NiBlendAccumTransformInterpolator_SetAccumulatedTransform(a_argument);
			return;
		}
	}
}
}   // namespace f4m_141c0e8b0

// @f4 0x141c0e990
// NiControllerManager::BlendFromPose   nicontrollermanager.cpp:597
namespace f4m_141c0e9a0 {
// src: PC_PDB_2019 0x141c0e9a0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromPose overloads named here and their parameters)
class NiControllerManager
{
public:
    bool BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, const BSFixedString& kSequenceToSynchronize);
    bool BlendFromPose(NiControllerSequence* pkSequence, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, NiControllerSequence* pkSequenceToSynchronize);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from the current pose into a named sequence; the sequence to synchronize with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey,
    float fDuration, int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString() && !m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
        return false;

    return BlendFromPose(pkSequence, kDestTextKey, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace f4m_141c0e9a0

// @f4 0x141c0eaf0
// NiControllerManager::BlendFromPose   nicontrollermanager.cpp:621
namespace f4m_141c0eb00 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

template <class T>
unsigned int CRC(const T& value, unsigned int seed)
{
    unsigned int crc;
    GenerateCRC(crc, reinterpret_cast<const unsigned __int64&>(value), seed);
    return crc;
}
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 0x141c0eb00
class BSFixedString
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

// src: reasoned from the scatter-table entry layout
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: reasoned from the scatter-table allocator layout
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* heap;
    Entry* entries;

    const Entry* GetEntries() const { return entries; }
};

// src: reasoned from the scatter-table lookup
template <class Key, class Value>
class BSTScatterTableKernel
{
    typedef BSTScatterTableEntry<Key, Value> Entry;

    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;

    const Entry* HashToEntry(const Entry* entries, unsigned int hash) const
    {
        return &entries[(capacity - 1) & hash];
    }

    __forceinline const Entry* FindEntry(const Entry* entries, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (entries)
        {
            const Entry* entry = HashToEntry(entries, hash);
            if (entry && entry->next)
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

        return found;
    }

public:
    template <class Output>
    __forceinline bool GetAt(const Entry* entries, unsigned int hash, const Key& key, Output& value) const
    {
        const Entry* entry = FindEntry(entries, hash, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

// src: reasoned from the map and scatter-table layouts
template <class Key, class Value>
class BSTScatterTableBase
{
    void* storage;
    BSTScatterTableKernel<Key, Value> kernel;
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> > allocator;

protected:
    bool GetAtImpl(const Key& key, Value& value) const
    {
        return kernel.GetAt(allocator.GetEntries(), BSCRC32::CRC(key, 0), key, value);
    }
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<Key, Value>
{
public:
    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

class NiControllerSequence;
class NiAVObject;
class NiAVObjectPalette;
class BSAnimNoteListener;

// src: reasoned from the controller base and sequence container layouts
class NiObject
{
    virtual void DeleteThis();
    unsigned int refCount;
};

class NiTimeController : public NiObject
{
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* nextController;
};

template <class T>
class NiPointer
{
    T* pointer;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
private:
    T* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

template <class T>
class NiTPrimitiveSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

template <class T>
class NiTObjectSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

// src: PC_PDB_2019 0x141c0eb00
class NiControllerManager : public NiTimeController
{
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;

public:
    bool BlendFromPose(NiControllerSequence* pkSequence, float fDestFrame, float fDuration, int iPriority,
        NiControllerSequence* pkSequenceToSynchronize);
    bool BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration, int iPriority,
        const BSFixedString& kSequenceToSynchronize);
};

// src: PC_PDB_2019 0x141c0eb00
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration,
    int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString())
    {
        if (!m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
            return false;
    }

    return BlendFromPose(pkSequence, fDestFrame, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace f4m_141c0eb00

// @f4 0x141c0ec60
// NiControllerManager::BlendFromPose   nicontrollermanager.cpp:646
namespace f4m_141c0ec70 {
void* BSFixedString_QString(void*);  // BSFixedString::QString (src: PDB 1.10.155)
void* NiControllerManager_CreateTempBlendSequence(void*, void*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool NiControllerSequence_StartBlend_2(void*, void*, float, void*, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool NiControllerManager_BlendFromPose(void* object, void* entry, void* node, float amount, int value, void* item)
{
    bool flag;
    void* record;
    void* element;

    record = NiControllerManager_CreateTempBlendSequence(object, entry, item);
    element = BSFixedString_QString(node);
    flag = NiControllerSequence_StartBlend_2(record, entry, amount, element, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace f4m_141c0ec70

// @f4 0x141c0ecf0
// NiControllerManager::BlendFromPose   nicontrollermanager.cpp:662
namespace f4m_141c0ed00 {
struct Object;

struct Object
{
    uint8_t unknown000[0x68];
    int unknown068;
};

void* NiControllerManager_CreateTempBlendSequence(void*, Object*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool NiControllerSequence_StartBlend(void*, Object*, float, float, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool NiControllerManager_BlendFromPose_2(void* object, Object* object2, float amount, float scale, int value, void* entry)
{
    bool flag;
    void* node;

    if (object2->unknown068 != 0)
    {
        return false;
    }
    node = NiControllerManager_CreateTempBlendSequence(object, object2, entry);
    flag = NiControllerSequence_StartBlend(node, object2, scale, amount, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace f4m_141c0ed00

// @f4 0x141c0ed80
// NiControllerManager::StopBlendFromPose   nicontrollermanager.cpp:680
namespace f4m_141c0ed90 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint64_t);

uint8_t NiControllerManager_StopBlendFromPose(int64_t argument1,int64_t *argument2)



{

  int64_t *destination1;

  uint32_t auStackX_8 [2];

  

  destination1 = (int64_t *)BSCRC32_GenerateCRC((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  if (((*(int64_t *)(argument1 + 0x98) != 0) &&

      (destination1 = (int64_t *)

                (*(int64_t *)(argument1 + 0x98) +

                (uint64_t)(*(int *)(argument1 + 0x7c) - 1U & auStackX_8[0]) * 0x18),

      destination1 != (int64_t *)0x0)) && (destination1[2] != 0)) {

    do {

      if ((*destination1 == *argument2) || (destination1 = (int64_t *)destination1[2], destination1 == (int64_t *)0x0))

      break;

    } while (destination1 != *(int64_t **)(argument1 + 0x88));

  }

  return static_cast<uint8_t>((uint64_t)destination1 & 0xffffffffffffff00);

}
}   // namespace f4m_141c0ed90

// @f4 0x141c0ee10
// NiControllerManager::Sum   nicontrollermanager.cpp:704
namespace f4m_141c0ee20 {
class NiControllerSequence;
struct SequenceVTable_141c0ee20 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0ee20* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0ee20
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
             float fWeight, int iPriority, float fEaseInTime);
    bool Sum(NiControllerSequence*, NiControllerSequence*, float, int, float);
};

// src: PC_PDB_2019 0x141c0ee20
bool NiControllerManager::Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fWeight, int iPriority, float fEaseInTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return Sum(pkSourceSequence, pkDestSequence, fWeight, iPriority, fEaseInTime);
}
}   // namespace f4m_141c0ee20

// @f4 0x141c0ef70
// NiControllerManager::Sum   nicontrollermanager.cpp:723
namespace f4m_141c0ef80 {
extern float DAT_142c48d60;

bool NiControllerSequence_Activate(void* object, uint8_t flag, bool second, float weight, float scale, void* other, bool extra);

bool NiControllerManager_Sum(void* unused, void* first, void* second, float weight, uint8_t flag, float scale)
{
    if (NiControllerSequence_Activate(first, flag, false, weight, scale, second, false)
        && NiControllerSequence_Activate(second, flag, true, DAT_142c48d60 - weight, scale, 0, false))
        return true;
    return false;
}
}   // namespace f4m_141c0ef80

// @f4 0x141c0f1b0
// NiControllerManager::StopSum   nicontrollermanager.cpp:780
namespace f4m_141c0f1c0 {
class NiControllerSequence;
struct SequenceVTable_141c0f1c0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0f1c0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0f1c0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopSum(const BSFixedString& kSourceSequenceName,
                const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0f1c0
bool NiControllerManager::StopSum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, false);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, false);
    return true;
}
}   // namespace f4m_141c0f1c0

// @f4 0x141c0f310
// NiControllerManager::StopSum   nicontrollermanager.cpp:798
namespace f4m_141c0f320 {
class Arg1;
class Arg2;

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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};

class Arg2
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};



unsigned char NiControllerManager_StopSum(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 0);
	apArg2->V40(afArg3, 0);
	return 1;
}
}   // namespace f4m_141c0f320

// @f4 0x141c0f5f0
// NiControllerManager::PostLinkObject   nicontrollermanager.cpp:1043
namespace f4m_141c0f600 {
extern "C" void NiObject_PostLinkObject(void* self);
extern "C" void NiControllerSequence_StoreTargets(void* item, void* arg);

struct Cls_141c0f600 {
    uint8_t unk00[0x38];
    void* f38;
    uint8_t unk40[0x10];
    void** f50;
    uint8_t unk58[0x2];
    uint16_t f5a;
};

extern "C" void NiControllerManager_PostLinkObject(Cls_141c0f600* self)
{
    NiObject_PostLinkObject(self);
    void* rsi = self->f38;
    uint32_t i = 0;
    if (i < self->f5a) {
        do {
            void* item = self->f50[i];
            if (item != nullptr) {
                NiControllerSequence_StoreTargets(item, rsi);
            }
            i = i + 1;
        } while (i < self->f5a);
    }
}
}   // namespace f4m_141c0f600

// @f4 0x141c0f650
// NiControllerManager::FindControllerSequence   nicontrollermanager.cpp:1112
namespace f4m_141c0f660 {
struct Cls_141c0f660 {
    uint8_t unk00[0x50];
    void** unk50;
    uint8_t unk58[2];
    uint16_t unk5a;
};

struct RefCounted_141c0f660 {
    volatile long refCount;
};

struct Inner_141c0f660 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    uint8_t* unk20;
    uint8_t unk28[0x40];
    uint32_t unk68;
};

extern "C" void* NiControllerManager_FindControllerSequence(Cls_141c0f660* self, void* target, uint8_t flag)
{
    uint32_t i = 0;
    if (i < self->unk5a) {
        do {
            void** arr = self->unk50;
            void* rbx = arr[i];
            if (rbx != nullptr) {
                RefCounted_141c0f660* rc = reinterpret_cast<RefCounted_141c0f660*>(reinterpret_cast<uint8_t*>(rbx) + 8);
                _InterlockedIncrement(&rc->refCount);
                bool skip = false;
                if (flag != 0) {
                    Inner_141c0f660* inner = reinterpret_cast<Inner_141c0f660*>(rbx);
                    if (inner->unk68 == 0) {
                        skip = true;
                    }
                }
                if (!skip) {
                    Inner_141c0f660* inner = reinterpret_cast<Inner_141c0f660*>(rbx);
                    uint32_t count = inner->unk18;
                    uint32_t ecx = 0;
                    if (count != 0) {
                        uint8_t* rax = inner->unk20;
                        do {
                            void* rdx = *reinterpret_cast<void**>(rax);
                            if (rdx != nullptr) {
                                if (rdx == target) {
                                    long old = _InterlockedDecrement(&rc->refCount);
                                    if (old == 0) {
                                        void** vtbl = *reinterpret_cast<void***>(rbx);
                                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                                    }
                                    return rbx;
                                }
                            }
                            ++ecx;
                            rax += 0x20;
                        } while (ecx < count);
                    }
                }
                long old = _InterlockedDecrement(&rc->refCount);
                if (old == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rbx);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                }
            }
            ++i;
        } while (i < self->unk5a);
    }
    return nullptr;
}
}   // namespace f4m_141c0f660

// @f4 0x141c0f720
// NiControllerManager::StopTransSourceSequence   nicontrollermanager.cpp:1139
namespace f4m_141c0f730 {
struct Cls_141c0f730 {
    uint8_t unk00[0x60];
    void** items;
    uint8_t unk68[0x4];
    uint32_t count;
};

struct Elem_141c0f730 {
    void* vtable;
    uint8_t unk08[0x60];
    uint32_t field68;
};

extern "C" bool NiControllerManager_StopTransSourceSequence(Cls_141c0f730* self, float arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            Elem_141c0f730* elem = static_cast<Elem_141c0f730*>(self->items[i]);
            if (elem->field68 == 4) {
                void** vt = static_cast<void**>(elem->vtable);
                typedef void (*Fn)(Elem_141c0f730*, float, int);
                Fn fn = reinterpret_cast<Fn>(vt[0x140 / 8]);
                fn(elem, arg, 0);
            }
            ++i;
        } while (i < self->count);
    }
    return false;
}
}   // namespace f4m_141c0f730

// @f4 0x141c0f780
// NiControllerManager::RemoveTempBlendSequences   nicontrollermanager.cpp:1155
namespace f4m_141c0f790 {
struct NiControllerSequence;
struct NiPointer;

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(float, int);
    volatile long m_uiRefCount;
    uint8_t padc[0x5c];
    int m68;
};

struct NiPointer
{
    NiControllerSequence* m_pObject;
    NiPointer()
    {
        m_pObject = 0;
    }
    operator bool() const
    {
        return m_pObject != 0;
    }
    NiControllerSequence* operator->() const
    {
        return m_pObject;
    }
};

struct NiControllerManager
{
    uint8_t pad0[0xb0];
    NiControllerSequence** m_pBase;
    uint8_t padb8[0x4];
    uint32_t m_uiUsed;
};

void NiControllerManager_RemoveSequence(void*, NiControllerSequence*, NiPointer*);

void NiControllerManager_RemoveTempBlendSequences(NiControllerManager* manager)
{
    uint32_t i = 0;
    if (i < manager->m_uiUsed)
    {
        do
        {
            NiControllerSequence* sequence = manager->m_pBase[i];
            if (sequence->m68 != 0)
            {
                sequence->vf40(0.0f, 0);
            }
            NiPointer removed;
            NiControllerManager_RemoveSequence(manager, sequence, &removed);
            if (removed)
            {
                long count0 = _InterlockedDecrement(&removed.m_pObject->m_uiRefCount);
                if (count0 == 0)
                {
                    NiControllerSequence* obj = removed.m_pObject;
                    void** vt = *(void***)obj;
                    ((void (__stdcall *)(NiControllerSequence*))vt[1])(obj);
                }
            }
            ++i;
        } while (i < manager->m_uiUsed);
    }
    manager->m_uiUsed = 0;
}
}   // namespace f4m_141c0f790

// @f4 0x141c0f830
// NiControllerManager::GetNiControllerManager   nicontrollermanager.cpp:1195
namespace f4m_141c0f840 {
class NiControllerManager;

struct NiTimeController {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual NiControllerManager* IsNiControllerManager();

    uint8_t baseData[0x38];
    NiTimeController* next;
};

struct NiObjectNET {
    uint8_t baseData[0x18];
    NiTimeController* controllers;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 0x141c0f840
NiControllerManager* NiControllerManager::GetNiControllerManager(const NiObjectNET* apObject)
{
    NiControllerManager* result = 0;
    if (apObject) {
        NiTimeController* controller = apObject->controllers;
        while (controller) {
            result = controller->IsNiControllerManager();
            if (result) {
                break;
            }
            controller = controller->next;
        }
    }
    return result;
}
}   // namespace f4m_141c0f840

// @f4 0x141c0f890
// NiControllerManager::NiControllerManager   nicontrollermanager.cpp:38
namespace f4m_141c0f8a0 {
// NiControllerManager's own vtable and the vtable of its sequence array.
extern const unsigned char DAT_142e1c3e8[];
extern const unsigned char DAT_142e1c3d0[];

// Shared empty-scatter-table sentinel entry. // src: PDB 1.10.155
extern unsigned char DAT_14384a2f8[];

extern unsigned char DAT_1438cc980[]; // MemoryManager allocation buffer
extern unsigned DAT_1438cce00;        // MemoryManager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                                 // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed);   // MemoryManager::Allocate // src: PDB 1.10.155
void NiTimeController_ctor(void* self);                                                    // NiTimeController::NiTimeController // src: PDB 1.10.155

struct BSAnimNoteListener; // src: PDB 1.10.155
BSAnimNoteListener* BSAnimNoteListener_ctor(BSAnimNoteListener* self); // BSAnimNoteListener::BSAnimNoteListener // src: PDB 1.10.155

// Object array of sequence pointers; it carries its own vtable. // src: PDB 1.10.155 NiTObjectArray<NiPointer<NiControllerSequence>>
struct NiSequenceArray
{
    const unsigned char* vftable; // 0x00
    void* m_pBase;                // 0x08
    uint16_t m_usMaxSize;         // 0x10
    uint16_t m_usSize;            // 0x12
    uint16_t m_usESize;           // 0x14
    uint16_t m_usGrowBy;          // 0x16

    // Default state of the array. // src: PDB 1.10.155 NiTArray
    void Construct()
    {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 0xAu;
        m_pBase = nullptr;
        vftable = DAT_142e1c3d0;
    }
};

// Plain set of sequence pointers. // src: PDB 1.10.155 NiTPrimitiveSet<NiControllerSequence *>
struct NiSequenceSet
{
    void* m_pBase;        // 0x00
    uint32_t m_uiAlloced; // 0x08
    uint32_t m_uiUsed;    // 0x0c

    void Construct()
    {
        m_pBase = nullptr;
        m_uiAlloced = 0;
        m_uiUsed = 0;
    }
};

// Scatter table keyed by sequence name; the empty policy bases leave the two
// gaps the compiler gives them. // src: PDB 1.10.155 BSTScatterTable<BSFixedString, NiControllerSequence *>
struct NiSequenceNameMap
{
    unsigned char gapTraits[8];    // empty BSTHashMapTraits base
    unsigned char gapPolicy[4];    // empty traits and hash-policy bases
    uint32_t uiSize;               // 0x0c
    uint32_t uiFree;               // 0x10
    uint32_t uiLastFree;           // 0x14
    void* pTerminator;             // 0x18
    unsigned char gapAllocator[8]; // empty heap-allocator base
    void* pTable;                  // 0x28

    void Construct()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTable = nullptr;
        pTerminator = DAT_14384a2f8;
    }
};

// The animation controller manager. // src: PDB 1.10.155 NiControllerManager : NiTimeController
struct NiControllerManager
{
    const unsigned char* vftable;      // 0x00
    unsigned char gapBase[0x40];       // NiTimeController part, laid out by its constructor
    NiSequenceArray m_kSequenceArray;  // 0x48
    NiSequenceSet m_kActiveSequences;  // 0x60
    NiSequenceNameMap m_kStringMap;    // 0x70
    BSAnimNoteListener* pListener;     // 0xa0
    bool m_bCumulative;                // 0xa8
    unsigned char gapCumulative[7];    // 0xa9
    NiSequenceSet m_kTempBlendSeqs;    // 0xb0
    void* m_spObjectPalette;           // 0xc0
};

// NiControllerManager::NiControllerManager // src: PDB 1.10.155
NiControllerManager* __fastcall NiControllerManager_ctor(NiControllerManager* thisObj)
{
    NiTimeController_ctor(thisObj);
    thisObj->vftable = DAT_142e1c3e8;

    thisObj->m_kSequenceArray.Construct();
    thisObj->m_kActiveSequences.Construct();
    thisObj->m_kStringMap.Construct();

    thisObj->m_bCumulative = false;
    thisObj->m_kTempBlendSeqs.Construct();
    thisObj->m_spObjectPalette = nullptr;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSAnimNoteListener* listener = (BSAnimNoteListener*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
    if (listener != nullptr)
        thisObj->pListener = BSAnimNoteListener_ctor(listener);
    else
        thisObj->pListener = nullptr;

    return thisObj;
}
}   // namespace f4m_141c0f8a0

// @f4 0x141c0f980
// NiControllerManager::TargetIsRequiredType   nicontrollermanager.cpp:814
namespace f4m_141c0f990 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiControllerManager_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c0f990

// @f4 0x141c0f9d0
// NiControllerManager::CreateTempBlendSequence   nicontrollermanager.cpp:821
namespace f4m_141c0f9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1(__int64);
};
struct IntHolder {
    volatile int value;
};

extern unsigned char QEmptyString_2_destroy_empty_2[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern "C" int atexit(void (*)(void));
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedString_ctor(__int64, const char*);
void BSFixedString_dtor(__int64);
void BSFixedString_op_assign(__int64, __int64);
void NiControllerManager_AddSequence(__int64, __int64, __int64, int);
void NiTSet_Realloc(__int64, int);
__int64 NiControllerSequence_ctor(__int64, __int64, int, int);
void NiControllerSequence_ClearTargets(__int64);
void NiControllerSequence_PopulatePoseSequence(__int64, __int64, int, __int64, unsigned char);

__int64 NiControllerManager_CreateTempBlendSequence(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    IntHolder v_lh0;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned char v1019;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1043;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1060;
    unsigned int v1069;
    unsigned int v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1077;
    __int64 v1086;
    __int64 v1100;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1120;
    unsigned int v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1138;
    unsigned int v1152;
    unsigned int v1153;
    __int64 v1154;
    __int64 v1155;
    __int64 v1169;
    __int64 v1183;
    unsigned int v1184;
    __int64 v1185;
    __int64 v1186;
    __int64 v1200;
    __int64 v1214;
    __int64 v1215;
    __int64 v1216;
    __int64 v1230;
    unsigned int v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1247;
    __int64 v_lh1;
    unsigned char t21;
    __int64 t25;
    int t27;
    __int64 t32;
    __int64 t35;
    int t37;
    __int64 t39;
    int t41;
    __int64 t46;
    int t48;
    unsigned char t51;
    v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 188));
    v1010 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (__int64)((__int64)(a2));
    v1013 = (__int64)((__int64)(a1));
    v1014 = (__int64)((__int64)(a0));
    v_lh0.value = (int)((unsigned int)(v1011));
    v1015 = (unsigned int)((unsigned int)(v1011));
    v1016 = (unsigned int)((unsigned int)(v1011));
    if (v1009 != (unsigned int)0) {
        v1017 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 176));
        L141c0fa20:;
        v1018 = (__int64)(*(__int64*)((char*)(v1017)));
        if ((int)*(int*)((char*)(v1018) + 104) != (int)((unsigned int)(v1015))) {
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
            if (v1016 < v1009) goto L141c0fa20;
            goto L141c0fa39;
        }
        v1015 = (__int64)(v1018);
    }
    L141c0fa39:;
    v1019 = (unsigned char)((unsigned char)0);
    if (v1015 == (__int64)0) {
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1020 = (__int64)((__int64)DAT_1438cce00);
            v1021 = (__int64)((__int64)DAT_1438cc980);
            MemoryManager_UpdateInitState((__int64)(v1021), (__int64)(v1020));
        }
        v1035 = (__int64)((__int64)DAT_1438cc980);
        v1036 = (unsigned int)((unsigned int)0);
        v1037 = (unsigned int)((unsigned int)0);
        v1038 = (unsigned int)((int)184);
        v1043 = (__int64)MemoryManager_Allocate((__int64)(v1035), (int)((int)(v1038)), (int)((int)(v1037)), (int)((int)(v1036)));
        v1052 = (unsigned int)((int)1);
        v1053 = (__int64)(v1043);
        if (v1043 != (__int64)0) {
            v1054 = (__int64)(const char*)"__TempBlendSequence__";
            v1055 = (__int64)((__int64)&v_lh1);
            v1011 = (unsigned int)(v1052);
            v1060 = (__int64)BSFixedString_ctor((__int64)(v1055), (const char*)v1054);
            v1069 = (unsigned int)(v1052 + (unsigned int)11);
            v1070 = (unsigned int)(v1010);
            v1071 = (__int64)(v1060);
            v1072 = (__int64)(v1053);
            v1077 = (__int64)NiControllerSequence_ctor((__int64)(v1072), (__int64)(v1071), (int)((int)(v1070)), (int)((int)(v1069)));
            v1015 = (__int64)(v1077);
        } else {
            v1015 = (__int64)(v1011);
        }
        t21 = (unsigned char)((unsigned char)(v1052) & (unsigned char)(v1011));
        if (t21 != (unsigned char)0) {
            v1086 = (__int64)((__int64)&v_lh1);
            BSFixedString_dtor((__int64)(v1086));
        }
        if (v1015 != (__int64)0) {
            t25 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t27 = (int)_InterlockedIncrement((long*)(t25));
        }
        v1100 = (__int64)(v1014 + (__int64)176);
        v1101 = (unsigned int)(*(int*)((char*)(v1100) + 8));
        if ((int)*(int*)((char*)(v1100) + 12) == (int)(v1101)) {
            if (v1101 != (unsigned int)0) {
                v1052 = (unsigned int)(v1101 + v1101);
            }
            v1102 = (unsigned int)(v1052);
            v1103 = (__int64)(v1100);
            NiTSet_Realloc((__int64)(v1103), (int)((int)(v1102)));
        }
        v1117 = (unsigned int)(*(int*)((char*)(v1100) + 12));
        v1118 = (__int64)(*(__int64*)((char*)(v1100)));
        t32 = (__int64)(v1117 << (int)3);
        v1120 = (__int64)(v1118 + t32);
        v1121 = (unsigned int)((unsigned int)(v1117) + (unsigned int)1);
        *(int*)((char*)(v1100) + 12) = (int)(v1121);
        v1122 = (__int64)(*(__int64*)((char*)(v1120)));
        if (v1122 != v1015) {
            if (v1015 != (__int64)0) {
                t35 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
                t37 = (int)_InterlockedIncrement((long*)(t35));
            }
            *(__int64*)((char*)(v1120)) = (__int64)(v1015);
            if (v1122 != (__int64)0) {
                t39 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                t41 = (int)_InterlockedDecrement((long*)(t39));
                if (t41 == (int)0) {
                    v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                    ((vc0*)(v1122))->s1((__int64)(v1120));
                }
            }
        }
        if (v1015 != (__int64)0) {
            t46 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t48 = (int)_InterlockedDecrement((long*)(t46));
            if (t48 == (int)0) {
                v1137 = (__int64)(*(__int64*)((char*)(v1015)));
                v1138 = (__int64)(v1015);
                ((void (*)(__int64))(*(__int64*)((char*)(v1137) + 8)))((__int64)(v1138));
            }
        }
        v1152 = (unsigned int)((int)(*(int*)DAT_1458d4178));
        t51 = (unsigned char)((unsigned char)(v1152) & (unsigned char)1);
        if (t51 == (unsigned char)0) {
            v1153 = (unsigned int)(v1152 | (unsigned int)1);
            v1154 = (__int64)(const char*)DAT_142c4bb83;
            v1155 = (__int64)((__int64)DAT_1458d4170);
            *(int*)DAT_1458d4178 = (int)(v1153);
            BSFixedString_ctor((__int64)(v1155), (const char*)v1154);
            v1169 = (__int64)((__int64)QEmptyString_2_destroy_empty_2);
            atexit((void (*)(void))v1169);
        }
        v1183 = (__int64)((__int64)DAT_1458d4170);
        v1184 = (unsigned int)((unsigned int)0);
        v1185 = (__int64)(v1015);
        v1186 = (__int64)(v1014);
        NiControllerManager_AddSequence((__int64)(v1186), (__int64)(v1185), (__int64)(v1183), (int)((int)(v1184)));
    } else {
        v1200 = (__int64)(v1015);
        NiControllerSequence_ClearTargets((__int64)(v1200));
        if ((__int64)*(__int64*)((char*)(v1015) + 96) == v1011) {
            *(__int64*)((char*)(v1015) + 96) = (__int64)(v1014);
        }
        v1214 = (__int64)(*(__int64*)((char*)(v1014) + 56));
        v1215 = (__int64)(v1015 + (__int64)136);
        v1216 = (__int64)(v1214 + (__int64)16);
        BSFixedString_op_assign((__int64)(v1215), (__int64)(v1216));
        v1019 = (unsigned char)((unsigned char)1);
    }
    v1230 = (__int64)(v1012);
    v1231 = (unsigned int)(v1010);
    v1232 = (__int64)(v1015);
    v1233 = (__int64)(v1013);
    NiControllerSequence_PopulatePoseSequence((__int64)(v1233), (__int64)(v1232), (int)((int)(v1231)), (__int64)(v1230), (unsigned char)(v1019));
    v1247 = (__int64)(v1015);
    return (__int64)(v1247);
}
}   // namespace f4m_141c0f9e0

// @f4 0x141c0fbe0
// CreateNS_NiControllerManager::Create   nicontrollermanager.cpp:1003
namespace f4m_141c0fbf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiControllerManager_CreateObject();

void CreateNS_NiControllerManager_Create(void)
{
    NiControllerManager_CreateObject();
    return;
}
}   // namespace f4m_141c0fbf0

// @f4 0x141c10860
// BSAnimNoteListener::`scalar deleting destructor'
namespace f4m_141c10870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNoteListener_dtor(void*, int);

void* BSAnimNoteListener_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAnimNoteListener_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c10870

// @f4 0x141c108c0
// NiControllerManager::`scalar deleting destructor'
namespace f4m_141c108d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiControllerManager_dtor(void*, int);

void* NiControllerManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiControllerManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c108d0

// @f4 0x141c10c40
// NiControllerManager::BlendFromSequence   nicontrollermanager.inl:127
namespace f4m_141c10c50 {
// Resolve the name argument.
void* BSFixedString_QString(void* name);
// The worker.
void NiControllerSequence_StartBlend_2(void* first, void* second, float scale, void* resolved, int32_t mode, float a, float b, void* extra);

// Forward to NiControllerSequence_StartBlend_2, resolving the name first (the first argument is unused).
void NiControllerManager_BlendFromSequence(void* unused, void* first, void* second, float scale, void* name, int32_t mode, float a, float b, void* extra)
{
    void* resolved = BSFixedString_QString(name);
    NiControllerSequence_StartBlend_2(first, second, scale, resolved, mode, a, b, extra);
}
}   // namespace f4m_141c10c50

// @f4 0x141c11c90
// NiQuatTransform::SetTranslateValid   niquattransform.inl:145
namespace f4m_141c11ca0 {
// src: reasoned - initializes the float to its lowest finite value unless preservation is requested.
void InitializeLowestFloat(float* value, bool preserve)
{
    if (!preserve)
        *value = -FLT_MAX;
}
}   // namespace f4m_141c11ca0

// @f4 0x142af0760
// `dynamic initializer for 'NiControllerManager::ms_RTTI''   nicontrollermanager.cpp:30
namespace f4m_142af0770 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiControllerManager_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerManager type by name.  src: STRING "NiControllerManager"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiControllerManager_ms_RTTI, "NiControllerManager", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af0770
