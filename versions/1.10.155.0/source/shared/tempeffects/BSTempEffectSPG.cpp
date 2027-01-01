#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140737160
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140737170 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737170

// @f4 0x1407371b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407371c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407371c0

// @f4 0x140737200
// BSTempEffectSPG::BSTempEffectSPG   bstempeffectspg.cpp:59
namespace f4m_140737210 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned char u48;
};

extern void* DAT_142cfdc18[];
void BSTempEffect_ctor(Object*, unsigned int, float);

Object* BSTempEffectSPG_ctor(Object* apThis)
{
	BSTempEffect_ctor(apThis, 0, 0.0f);
	apThis->pVtable = DAT_142cfdc18;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_140737210

// @f4 0x140737240
// BSTempEffectSPG::~BSTempEffectSPG   bstempeffectspg.cpp:64
namespace f4m_140737250 {
// A reference-counted object: refcount at +0x08, deletion through vtable slot 1.  src: reasoned name
struct TempEffectObject
{
    virtual void Unknown00();
    virtual void DeleteThis();  // slot 1

    uint32_t m_uiRefCount;  // 0x08
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* puiHash, uint64_t uiKey, uint32_t uiSeed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(void* pMap, void* pBuckets, uint32_t uiHash, const uint64_t* puiKey, uint8_t* pRemoved);

// The registration map and its bucket block.  src: reasoned name
extern "C" uint8_t DAT_143743bb0[];
extern "C" uint8_t* DAT_143743bd0;

// The engine's base object; a destroyed effect chains to its destructor.  src: reasoned name
class _FUN_14072e5f0
{
public:
    virtual ~_FUN_14072e5f0();
};

// A timed shader-particle effect.  src: RTTI (class key)
class BSTempEffectSPG : public _FUN_14072e5f0
{
public:
    virtual ~BSTempEffectSPG() throw();

    uint8_t m_uiUnk008[0x28];
    uint64_t m_uiKey;             // 0x30
    TempEffectObject* m_pTarget;  // 0x38
};

// Removes the effect's key from the map and releases its target.  src: reasoned name
BSTempEffectSPG::~BSTempEffectSPG() throw()
{
    uint64_t& ruiKey = m_uiKey;

    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, ruiKey, 0);

    uint8_t bRemoved;
    BSTScatterTableKernel_ConditionalRemoveAt(DAT_143743bb0, DAT_143743bd0, uiHash, &ruiKey, &bRemoved);

    TempEffectObject* pTarget = m_pTarget;
    if (pTarget != NULL)
    {
        if (_InterlockedDecrement((long*)&pTarget->m_uiRefCount) == 0)
            pTarget->DeleteThis();
    }
}
}   // namespace f4m_140737250

// @f4 0x1407372c0
// BSTempEffectSPG::Detach   bstempeffectspg.cpp:70
namespace f4m_1407372d0 {
class FUN_1407372d0_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();    virtual void Handle(void* data); // 0x1e8
};

struct FUN_1407372d0_Data
{
    uint8_t                unk00[0x28];
    FUN_1407372d0_Handler* handler; // 0x28
};

// Reasoned: passes the data at 0x38 to its handler when both exist.
struct FUN_1407372d0_Object
{
    void BSTempEffectSPG_Detach();

    uint8_t             unk00[0x38];
    FUN_1407372d0_Data* data; // 0x38
};

void FUN_1407372d0_Object::BSTempEffectSPG_Detach()
{
    FUN_1407372d0_Data* d = data;
    if (d)
    {
        FUN_1407372d0_Handler* handler = d->handler;
        if (handler)
            handler->Handle(d);
    }
}
}   // namespace f4m_1407372d0

// @f4 0x140737610
// BSTempEffectSPG::FadeOutSPG   bstempeffectspg.cpp:183
namespace f4m_140737620 {
struct Value0;

void BSCRC32_GenerateCRC(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	Value0* value;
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

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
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

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, Value0*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Value0
{
	char pad00[0x40];
	float f40;
	unsigned int u44;
	unsigned char u48;
};

extern HashTable0 BSTempEffectSPG_AllEffectsMap;

void BSTempEffectSPG_FadeOutSPG(unsigned __int64 auiArg0, float afArg1)
{
	Value0* hv0;
	bool r0 = Get(BSTempEffectSPG_AllEffectsMap, auiArg0, hv0);
	if (r0)
	{
	if (hv0)
	{
	hv0->f40 = afArg1;
	hv0->u44 = 0;
	hv0->u48 = 0;
	}
	}
}
}   // namespace f4m_140737620

// @f4 0x1407376c0
// BSTempEffectSPG::SaveGame   bstempeffectspg.cpp:195
namespace f4m_1407376d0 {
extern "C" void BSTempEffect_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* data, uint32_t count);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_1407376d0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    float f40;
    float f44;
    uint8_t b48;
};

struct Dst_1407376d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BSTempEffectSPG_SaveGame(Src_1407376d0* self, Dst_1407376d0* dst)
{
    BSTempEffect_SaveGame(self);
    BGSSaveGameBuffer_SaveFormID(dst, self->unk30, 0);

    uint32_t idx = dst->size + 4;
    float f0 = self->f40;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f0;
    dst->size = idx;

    idx += 4;
    float f1 = self->f44;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f1;
    dst->size = idx;

    uint8_t b = self->b48;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *(dst->data + dst->size) = b;
    dst->size = idx;
}
}   // namespace f4m_1407376d0

// @f4 0x140737780
// BSTempEffectSPG::LoadGame   bstempeffectspg.cpp:207
namespace f4m_140737790 {
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual ~BGSShaderParticleGeometryData();
};

struct Reader;

void BSTempEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct ParticleLoadData_140737790
{
    uint8_t unk00[0x30];
    BGSShaderParticleGeometryData* data; 
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48;
};

void BSTempEffectSPG_LoadGame(ParticleLoadData_140737790* output, Reader* reader)
{
    BSTempEffect_LoadGame();
    output->data = dynamic_cast<BGSShaderParticleGeometryData*>(ReadForm(reader));
    BGSLoadGameBuffer_LoadDataEndian(reader, &output->unk40, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &output->unk44, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &output->unk48, 1, 1);
}
}   // namespace f4m_140737790

// @f4 0x140737830
// BSTempEffectSPG::FinishLoadGame   bstempeffectspg.cpp:219
namespace f4m_140737840 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSLoadGameBuffer;
class BSGeometry;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject;
};

// src: PC_PDB_2019
class BGSShaderParticleGeometryData
{
public:
    void CreateShaderGeometry(float afWindSpeed, float afWindAngle, NiPointer<BSGeometry>& arspGeometry) const;
};

// src: PC_PDB_2019
class Sky
{
public:
    static Sky* GetInstance();

    uint8_t pad000[0x31c];
    float fWindSpeed;           // 31c
    float fWindAngle;           // 320
};

extern float DAT_143718b98;     // wind speed scale for the particle geometry (500.0)

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BSTempEffectSPG;

typedef BSTScatterTableTraits<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData*,
                                                                                BSTempEffectSPG*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SPGEffectTraits;

extern BSTScatterTable<SPGEffectTraits> DAT_143743bb0;     // geometry data -> its temp effect map (static)

// src: PC_PDB_2019
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void FinishLoadGame(BGSLoadGameBuffer* apBuffer);

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual void FinishLoadGame(BGSLoadGameBuffer* apBuffer);

    BGSShaderParticleGeometryData* pSPGData;    // 30
    NiPointer<BSGeometry> spGeometry;           // 38
    float fTotalFadeTime;                       // 40
    float fFadeTime;                            // 44
    bool bFadeIn;                               // 48
};

// src: PC_PDB_2019 0x140737840
void BSTempEffectSPG::FinishLoadGame(BGSLoadGameBuffer*)
{
    DAT_143743bb0.SetAt(pSPGData, this);
    if (pSPGData && !spGeometry) {
        const float fWindAngle = Sky::GetInstance()->fWindAngle;
        pSPGData->CreateShaderGeometry(Sky::GetInstance()->fWindSpeed * DAT_143718b98, fWindAngle, spGeometry);
    }
}
}   // namespace f4m_140737840

// @f4 0x140737930
// BSTempEffectSPG::CreateGeometry   bstempeffectspg.cpp:144
namespace f4m_140737940 {
uint64_t Sky_GetInstance();
uint64_t BGSShaderParticleGeometryData_CreateShaderGeometry(uint64_t, float, float, uint64_t);

extern float DAT_143718b98;

void BSTempEffectSPG_CreateGeometry(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value2 != 0) {
        return;
    }
    const uint64_t callResult1 = Sky_GetInstance();
    const float value4 = *reinterpret_cast<const float*>(callResult1 + 0x320);
    const uint64_t callResult2 = Sky_GetInstance();
    const float value6 = DAT_143718b98;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const float value8 = *reinterpret_cast<const float*>(callResult2 + 0x31c);
    BGSShaderParticleGeometryData_CreateShaderGeometry(value7, (value6 * value8), value4, arg1 + 0x38);
    return;
}
}   // namespace f4m_140737940

// @f4 0x1407379a0
// BSTempEffectSPG::KeepVisible   bstempeffectspg.cpp:132
namespace f4m_1407379b0 {
class NiNode;

struct NiUpdateData
{
    NiUpdateData()
        : fTime(0.0f)
        , uiFlags08(0)
        , uiFlags0C(0)
        , uiFlags10(0)
        , uiFlags14(0)
        , uiFlags18(0)
    {
    }

    float fTime;
    uint32_t uiUnk04;
    uint32_t uiFlags08;
    uint32_t uiFlags0C;
    uint32_t uiFlags10;
    uint32_t uiFlags14;
    uint32_t uiFlags18;
};

void ProcessForwardableRequest(void* apObject, void* apData);

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void Update(NiUpdateData& arData)
    {
        ProcessForwardableRequest(this, &arData);
    }

    uint64_t unk08, unk10, unk18, unk20;
    NiNode* pkParent;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    NiPoint3 kLocalTranslate;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(uint32_t auiIndex) const
    {
        if (static_cast<uint16_t>(auiIndex) < usSize)
            return ppBase[auiIndex];
        return nullptr;
    }

    uint64_t unk6C_0, unk6C_1, unk6C_2, unk6C_3, unk6C_4, unk6C_5, unk6C_6, unk6C_7;
    uint64_t unk6C_8, unk6C_9, unk6C_10, unk6C_11, unk6C_12, unk6C_13, unk6C_14, unk6C_15;
    uint64_t unk6C_16, unk6C_17, unk6C_18, unk6C_19, unk6C_20, unk6C_21;
    uint32_t unk124;
    NiAVObject** ppBase;
    uint16_t usAllocSize;
    uint16_t usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    NiAVObject* GetChildNode(uint32_t auiIndex) const
    {
        NiNode* pNode = Get3D();
        return pNode ? pNode->GetAt(auiIndex) : nullptr;
    }
};

struct TES
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* pInteriorCell;
};

struct Main
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    NiAVObject* pWorldCamera;
};

extern TES* pPlayer;
extern Main* Main_spWorldRoot;

class BSGeometry : public NiAVObject
{
};

class BGSShaderParticleGeometryData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BSTempEffect
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
};

class BSTempEffectSPG : public BSTempEffect
{
protected:
    void KeepVisible();

    BGSShaderParticleGeometryData* pSPGData;
    NiPointer<BSGeometry> spGeometry;
    float fTotalFadeTime;
    float fFadeTime;
    bool bFadeIn;
};

// Reattaches the particle geometry to the active cell node if needed, moves it to the camera position, and updates it.
// src: PC_PDB_2019 0x1407379b0
void BSTempEffectSPG::KeepVisible()
{
    NiAVObject* pChild = pPlayer->pInteriorCell->GetChildNode(4);
    if (pChild != spGeometry->pkParent)
    {
        pChild->AttachChild(spGeometry, true);
    }

    BSGeometry* pGeom = spGeometry;
    pGeom->kLocalTranslate = Main_spWorldRoot->pWorldCamera->kLocalTranslate;
    NiUpdateData updatedata;
    pGeom->Update(updatedata);
}
}   // namespace f4m_1407379b0

// @f4 0x140737a70
// <lambda_100d128da71d1d0719d542ef49695fb9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140737a80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_100d128d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737a80

// @f4 0x140737af0
// <lambda_6084ec76f04be4a7128b13fc1d61dad0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140737b00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6084ec76_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140737b00

// @f4 0x140737bc0
// <lambda_3481f373220821e3d79bdd245c2d7dc1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140737bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3481f373_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140737bd0

// @f4 0x140737c10
// <lambda_3481f373220821e3d79bdd245c2d7dc1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140737c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3481f373(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140737c20

// @f4 0x140737c90
// <lambda_0b6d3ac0a8d95699a25458a0a13ccb84>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140737ca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0b6d3ac0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140737ca0

// @f4 0x140737cb0
// <lambda_0b6d3ac0a8d95699a25458a0a13ccb84>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140737cc0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_0b6d3ac0(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140737cc0

// @f4 0x140737ce0
// BSCRC32::CRC<BGSShaderParticleGeometryData *>   bscrc32.h:107
namespace f4m_140737cf0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140737cf0

// @f4 0x140737d00
// BSCRC32::CRC<BGSShaderParticleGeometryData *>   bscrc32.h:96
namespace f4m_140737d10 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140737d10

// @f4 0x140737d20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:606
namespace f4m_140737d30 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140737d30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140737d30

// @f4 0x140737df0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:342
namespace f4m_140737e00 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140737e00

// @f4 0x140737e60
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:962
namespace f4m_140737e70 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

// One slot of a hash table: key, value and the chain link (null when the slot is empty).
struct HashEntry
{
    void* key;
    void* value;
    HashEntry* next;
};

// A hash table whose slots live in one heap block.
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;

    void BSTScatterTableBase_KillTable(void (*destroy)(void** key, void** value), bool release);
};

// Runs destroy on every used slot and empties it; with release, frees the slot block as well.
void HashTable::BSTScatterTableBase_KillTable(void (*destroy)(void** key, void** value), bool release)
{
    HashEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                destroy(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release)
        {
            HashEntry* block = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140737e70

// @f4 0x140737f20
// BGSLoadGameBuffer::LoadFormID<BGSShaderParticleGeometryData>   bgsloadgamebuffer.h:123
namespace f4m_140737f30 {
// src: RTTI
class BGSShaderParticleGeometryData : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSShaderParticleGeometryData; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSShaderParticleGeometryData** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSShaderParticleGeometryData*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140737f30

// @f4 0x140737f80
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:438
namespace f4m_140737f90 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140737f90

// @f4 0x1407380f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1058
namespace f4m_140738100 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140738100

// @f4 0x1407382a0
// ConcreteTempEffectFactory<BSTempEffectSPG,6>::ConcreteTempEffectFactory<BSTempEffectSPG,6>   bstempeffect.h:89
namespace f4m_1407382b0 {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cfde00[];

uint64_t ConcreteTempEffectFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfde00);
    ITempEffectFactory_RegisterFactory(6, arg1);
    return arg1;
}
}   // namespace f4m_1407382b0

// @f4 0x140738310
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1024
namespace f4m_140738320 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140738320

// @f4 0x140738410
// ConcreteTempEffectFactory<BSTempEffectSPG,6>::~ConcreteTempEffectFactory<BSTempEffectSPG,6>   bstempeffect.h:96
namespace f4m_140738420 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142cfde00[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfde00);
    ITempEffectFactory_UnregisterFactory(6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140738420

// @f4 0x140738460
// BSTScatterTableEntry<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140738470 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140738470

// @f4 0x1407384b0
// ConcreteTempEffectFactory<BSTempEffectSPG,6>::`scalar deleting destructor'
namespace f4m_1407384c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfde00[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfde00;
    ITempEffectFactory_UnregisterFactory(6, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_1407384c0

// @f4 0x140738520
// BSTempEffectSPG::`scalar deleting destructor'
namespace f4m_140738530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTempEffectSPG_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectSPG_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTempEffectSPG_dtor(apArg1, apArg2);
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
}   // namespace f4m_140738530

// @f4 0x140738580
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140738590 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140738590

// @f4 0x1407385f0
// ConcreteTempEffectFactory<BSTempEffectSPG,6>::Create   bstempeffect.h:104
namespace f4m_140738600 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned char u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfdc18[];
void MemoryManager_UpdateInitState(void*, void*);
void BSTempEffect_ctor(Result1*, unsigned int, float);

Result1* ConcreteTempEffectFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	BSTempEffect_ctor(r1, 0, 0.0f);
	r1->pVtable = DAT_142cfdc18;
	r1->u30 = 0;
	r1->u38 = 0;
	r1->u40 = 0;
	r1->u48 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140738600

// @f4 0x140738670
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140738680 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140738680

// @f4 0x1407386d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:301
namespace f4m_1407386e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407386e0

// @f4 0x140738730
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1133
namespace f4m_140738740 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140738740

// @f4 0x1407387d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:236
namespace f4m_1407387e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407387e0

// @f4 0x140738830
// BSTempEffectSPG::GetRTTI   bstempeffectspg.h:47
namespace f4m_140738840 {
struct NiRTTI;
extern const NiRTTI BSTempEffectSPG_ms_RTTI;

class BSTempEffectSPG {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectSPG::GetRTTI() const
{
    return &BSTempEffectSPG_ms_RTTI;
}
}   // namespace f4m_140738840

// @f4 0x140738840
// BSTempEffectSPG::GetType   bstempeffectspg.h:53
namespace f4m_140738850 {
// src: RTTI .?AVBSTempEffectSPG@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectSPG {
public:
    virtual uint32_t BSTempEffectSPG_GetType();  // vtable slot 47
};

// Returns the constant 6 for this class.
uint32_t BSTempEffectSPG::BSTempEffectSPG_GetType()
{
    return 6;
}
}   // namespace f4m_140738850

// @f4 0x140738850
// BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>::Hash   bstscattertable.h:1634
namespace f4m_140738860 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140738860

// @f4 0x1407388e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:148
namespace f4m_1407388f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1407388f0

// @f4 0x1407388f0
// BSTScatterTableDefaultKVStorage<BGSShaderParticleGeometryData *,BSTempEffectSPG *>::QKey   bstscattertable.h:1615
namespace f4m_140738900 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object) {
    return object;
}
}   // namespace f4m_140738900

// @f4 0x140738900
// BSTScatterTableEntry<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140738910 {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey(void* object) {
    return object;
}
}   // namespace f4m_140738910

// @f4 0x140738910
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:163
namespace f4m_140738920 {
// src: reasoned name

extern unsigned char DAT_143743c10[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_143743c10;
}
}   // namespace f4m_140738920

// @f4 0x140738920
// BSTScatterTableDefaultKVStorage<BGSShaderParticleGeometryData *,BSTempEffectSPG *>::QValue   bstscattertable.h:1616
namespace f4m_140738930 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableDefaultKVStorage_QValue(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_140738930

// @f4 0x140738930
// BSTScatterTableEntry<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140738940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140738940

// @f4 0x140738940
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:916
namespace f4m_140738950 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140738950

// @f4 0x140738a50
// BSTHashMapBase<BSTHashMapTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTDefaultScatterTable<BGSShaderParticleGeometryData *,BSTempEffectSPG *> > >::Remove   bsthashmap.h:238
namespace f4m_140738a60 {
struct UnkTable_140738a60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140738a60
{
    uint64_t unk00;
    UnkTable_140738a60 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140738a60* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140738a60* owner, uint64_t* key)
{
    UnkTable_140738a60* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140738a60

// @f4 0x140738aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:691
namespace f4m_140738ab0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140738ab0

// @f4 0x140738ac0
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1159
namespace f4m_140738ad0 {
struct HashMap_140738ad0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140738ad0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140738ad0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140738ad0

// @f4 0x140738b20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatt   bstscattertable.h:370
namespace f4m_140738b30 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140738b30

// @f4 0x140738c70
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1077
namespace f4m_140738c80 {
// The key and value object types are opaque here: only their addresses are used.
struct BGSShaderParticleGeometryData;         // src: PDB 1.10.155
struct BSTempEffectSPG;                       // src: PDB 1.10.155

// src: PDB 1.10.155 (BSTScatterTableBase for BGSShaderParticleGeometryData keys)
struct SpgScatterTable
{
    char reserved[0x20];
    void* pTable;                             // +0x20
};

struct NoOpPreviousValueFunctor {};           // src: PDB 1.10.155

unsigned int* BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt(SpgScatterTable* self, void* table, unsigned int crc,
                   const BGSShaderParticleGeometryData** key, BSTempEffectSPG** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash(SpgScatterTable* self);     // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_2(SpgScatterTable* self, const BGSShaderParticleGeometryData** aKey,
                   BSTempEffectSPG** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_140738c80

// @f4 0x142a64090
// `dynamic initializer for 'BSTempEffectSPG::AllEffectsMap''   bstempeffectspg.cpp:40
namespace f4m_142a640a0 {
void destroy_AllEffectsMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AllEffectsMap()
{
    atexit_f(destroy_AllEffectsMap);
}
}   // namespace f4m_142a640a0

// @f4 0x142a640a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a640b0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a640b0

// @f4 0x142a640d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a640e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a640e0

// @f4 0x142a640e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a640f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a640f0

// @f4 0x142a640f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a64100 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a64100

// @f4 0x142a64100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a64110 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a64110

// @f4 0x142a64110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a64120 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a64120

// @f4 0x142a64120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a64130 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a64130

// @f4 0x142a64130
// `dynamic initializer for 'BSTempEffectSPG::ms_RTTI''   bstempeffectspg.cpp:43
namespace f4m_142a64140 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectSPG_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectSPG type by name.  src: STRING "BSTempEffectSPG"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectSPG_ms_RTTI, "BSTempEffectSPG", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_142a64140

// @f4 0x142a64150
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a64160 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a64160

// @f4 0x142a64170
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a64180 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a64180

// @f4 0x142a64190
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a641a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a641a0

// @f4 0x142a641a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a641b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a641b0

// @f4 0x142a641c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a641d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a641d0

// @f4 0x142a641e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a641f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a641f0

// @f4 0x142a64200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a64210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a64210

// @f4 0x142a64220
// `anonymous namespace'::`dynamic initializer for 'sSPGTempEffectFactory''   bstempeffectspg.cpp:48
namespace f4m_142a64230 {
extern unsigned char DAT_143743c08[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sSPGTempEffectFactory();

void init_sSPGTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(6, DAT_143743c08);
    atexit_f(destroy_sSPGTempEffectFactory);
}
}   // namespace f4m_142a64230

// @f4 0x142a64250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a64260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05f14;
extern float DAT_145a05f18;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05f14 = fBS2HkScaleSC_f;
    DAT_145a05f18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a64260

// @f4 0x142a64280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a64290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05f04;
extern float DAT_145a05f08;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05f04 = fHk2BSScaleSC;
    DAT_145a05f08 = fHk2BSScaleSC;
}
}   // namespace f4m_142a64290

// @f4 0x142bbd4e0
// `dynamic atexit destructor for 'BSTempEffectSPG::AllEffectsMap''
namespace f4m_142bbd4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743bb0;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllEffectsMap() { BSTScatterTableBase_dtor(&DAT_143743bb0); }
}   // namespace f4m_142bbd4f0

// @f4 0x142bbd4f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbd500 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbd500() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbd500

// @f4 0x142bbd550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd560

// @f4 0x142bbd560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd570

// @f4 0x142bbd570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd580

// @f4 0x142bbd580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd590

// @f4 0x142bbd590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbd5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd5a0

// @f4 0x142bbd5a0
// `anonymous namespace'::`dynamic atexit destructor for 'sSPGTempEffectFactory''
namespace f4m_142bbd5b0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfde00[];
extern void* DAT_143743c08;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sSPGTempEffectFactory()
{
    DAT_143743c08 = DAT_142cfde00;
    ITempEffectFactory_UnregisterFactory(6);
    DAT_143743c08 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd5b0
