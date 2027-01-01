#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1402cb2e0
// BGSAutoWeaponSoundDef::BGSAutoWeaponSoundDef   bgsautoweaponsounddef.cpp:47
namespace f4m_1402cb2f0 {
// The class's vtable.  src: RTTI (BGSAutoWeaponSoundDef)
extern "C" const unsigned char DAT_142c6c2b8[];

// Initialises the heap block of a BSTArray.  src: reasoned (call order and body)
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// Initialises the element count of a BSTArray.  src: reasoned (call order and body)
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// A sound descriptor: the base class of every BGSSoundDescriptorForm user.
// src: PDB 1.10.155
struct BGSSoundDescriptor
{
    void* pVTable;          // 0x00
    void* pCategory;        // 0x08
    uint32_t uiAlternateID; // 0x10
    uint32_t pad014;        // 0x14
};

// The array of per-rate-of-fire data.  src: PDB 1.10.155
struct RateOfFireDataArray
{
    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x10
};

// src: PDB 1.10.155
struct BGSAutoWeaponSoundDef : BGSSoundDescriptor
{
    void* pBaseDescriptor;        // 0x18
    RateOfFireDataArray rateData; // 0x20

    BGSAutoWeaponSoundDef();
};

BGSAutoWeaponSoundDef::BGSAutoWeaponSoundDef()
{
    RateOfFireDataArray* pRateData = &rateData;
    BGSSoundDescriptor& head = *this;
    head.pCategory = nullptr;
    head.uiAlternateID = 0;
    head.pVTable = (void*)DAT_142c6c2b8;
    pBaseDescriptor = nullptr;
    BSTArrayHeapAllocator_ctor(&pRateData->allocator);
    BSTArrayBase_ctor(&pRateData->base);
}
}   // namespace f4m_1402cb2f0

// @f4 0x1402cb330
// BGSAutoWeaponSoundDef::~BGSAutoWeaponSoundDef   bgsautoweaponsounddef.cpp:50
namespace f4m_1402cb340 {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: RTTI (vtable ??_7BSISoundDescriptor@@6B@)
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor() throw();

    char pad08[0x18];
};

// src: RTTI (vtable ??_7BGSAutoWeaponSoundDef@@6B@)
class BGSAutoWeaponSoundDef : public BSISoundDescriptor
{
public:
    virtual ~BGSAutoWeaponSoundDef() throw();

    StoredArray sounds;     // 0x20
};

BGSAutoWeaponSoundDef::~BGSAutoWeaponSoundDef() throw()
{
}
}   // namespace f4m_1402cb340

// @f4 0x1402cb390
// BGSAutoWeaponSoundDef::GetTypeS   bgsautoweaponsounddef.cpp:32
namespace f4m_1402cb3a0 {
extern int DAT_1458e2cd0;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSAutoWeaponSoundDef_GetTypeS()
{
    if (DAT_1458e2cd0 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    return DAT_1458e2cd0;
}
}   // namespace f4m_1402cb3a0

// @f4 0x1402cb3d0
// BGSAutoWeaponSoundDef::GetAutoWeaponSoundHandle   bgsautoweaponsounddef.cpp:310
namespace f4m_1402cb3e0 {
struct SoundHandle;
struct SoundManager;
struct Weapon;
struct WeaponInstance;

struct WeaponInstanceView
{
    const Weapon* weapon;
    const WeaponInstance* instance;
};

struct SoundDescriptorDispatch;

struct SoundDescriptor
{
    const SoundDescriptorDispatch* dispatch;
};

struct SoundDefinition
{
    uint8_t formData[0x20];
    SoundDescriptor descriptor;
};

struct SoundParameter
{
    uint32_t nameId;
    const uint32_t* value;
};

extern uint32_t DAT_1458e2cd0;

float TESObjectWEAP_GetShotsPerSecond(const Weapon* weapon, const WeaponInstance* instance);
void BSCRC32_GenerateCRC(uint32_t* id, const char* name, uint32_t encoding, uint32_t seed);
SoundManager* BSAudioManager_QInstance();
bool BSAudioManager_GetSoundHandle(SoundManager* manager, SoundHandle* handle, SoundDescriptor* descriptor,
    float volume, uint32_t flags, const SoundParameter* parameter);

bool BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(SoundHandle* handle, SoundDefinition* definition, float volume,
    uint32_t flags, const WeaponInstanceView& weapon)
{
    const WeaponInstance* instance = weapon.instance;
    const Weapon* baseWeapon = weapon.weapon;
    const uint32_t rate = static_cast<uint32_t>(TESObjectWEAP_GetShotsPerSecond(baseWeapon, instance) * 60.0f);
    if (!DAT_1458e2cd0)
        BSCRC32_GenerateCRC(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);

    const SoundParameter parameter = { DAT_1458e2cd0, &rate };
    SoundDescriptor* descriptor = definition ? &definition->descriptor : 0;
    return BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), handle, descriptor, volume, flags, &parameter);
}
}   // namespace f4m_1402cb3e0

// @f4 0x1402cb4a0
// BGSAutoWeaponSoundDef::InitItem   bgsautoweaponsounddef.cpp:55
namespace f4m_1402cb4b0 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436e0428[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);

void BGSAutoWeaponSoundDef_InitItem(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  if (((*(int64_t *)(argument1 + 0x18) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x18), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436e0428), (int)(0));
    *(uint64_t *)(argument1 + 0x18) = value1;
  }
  return;
}
}   // namespace f4m_1402cb4b0

// @f4 0x1402cb800
// BGSAutoWeaponSoundDef::DoGetType   bgsautoweaponsounddef.cpp:190
namespace f4m_1402cb810 {
extern int DAT_1458e2cd0;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSAutoWeaponSoundDef_DoGetType()
{
    if (DAT_1458e2cd0 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    return DAT_1458e2cd0;
}
}   // namespace f4m_1402cb810

// @f4 0x1402cb840
// BGSAutoWeaponSoundDef::DoGetMaxAudibleDistance   bgsautoweaponsounddef.cpp:197
namespace f4m_1402cb850 {
extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* rcx);

extern "C" float DAT_142c48d68;

struct Obj_1402cb850 {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" float BGSAutoWeaponSoundDef_DoGetMaxAudibleDistance(Obj_1402cb850* self)
{
    void* ptr = self->unk18;
    if (ptr != nullptr)
    {
        return BGSSoundDescriptorForm_GetMaxAudibleDistance(ptr);
    }
    return DAT_142c48d68;
}
}   // namespace f4m_1402cb850

// @f4 0x1402cb860
// BGSAutoWeaponSoundDef::DoGetIsLoop   bgsautoweaponsounddef.cpp:206
namespace f4m_1402cb870 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

unsigned char BGSSoundDescriptorForm_GetIsLoop(unsigned __int64);

unsigned char BGSAutoWeaponSoundDef_DoGetIsLoop(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	unsigned char r0 = BGSSoundDescriptorForm_GetIsLoop(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1402cb870

// @f4 0x1402cb890
// BGSAutoWeaponSoundDef::DoHasChildForm   bgsautoweaponsounddef.cpp:213
namespace f4m_1402cb8a0 {
struct Child_1402cb8a0
{
    bool BGSSoundDescriptorForm_HasChildForm(void* arg, uint32_t depth);
};

class Owner_1402cb8a0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool Check(void* arg, uint32_t depth);   // slot 10

    uint8_t pad[0x10];
    Child_1402cb8a0* child;     // 0x18
};

bool Owner_1402cb8a0::Check(void* arg, uint32_t depth)
{
    if (child && depth && child->BGSSoundDescriptorForm_HasChildForm(arg, depth - 1))
        return true;
    return false;
}
}   // namespace f4m_1402cb8a0

// @f4 0x1402cb8d0
// BGSAutoWeaponSoundDef::DoResolve   bgsautoweaponsounddef.cpp:219
namespace f4m_1402cb8e0 {
namespace BSCRC32 {
    enum ForceCaseMode { PreserveCase }; // inferred label
    unsigned GenerateCRC(unsigned&, const char* __restrict, ForceCaseMode, unsigned);
}

extern unsigned DAT_1458e2cd0; // uiAutoWeaponSoundDefKey
extern const char DAT_142c6c390[]; // "BGSAutoWeaponSoundDef"

namespace BSResource {
    struct FileID {
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        unsigned uiDir;

        ID& operator=(const ID& other)
        {
            uiDir = other.uiDir;
            uint64_t file = (uint64_t(other.uiExt) << 32) | other.uiFile;
            uiFile = unsigned(file);
            uiExt = unsigned(file >> 32);
            return *this;
        }
    };
}

class BSISoundDescriptor {
public:
    struct Resolution {
        BSResource::ID File;
        unsigned uiSourceID;
    };
    struct ExtraResolutionData {
        unsigned uiTypeID;
        void* pPayload;
    };
    virtual ~BSISoundDescriptor();
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // inferred member name
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BGSSoundCategory;

class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category; // inferred from InitItem
    unsigned uiUnknown10; // meaning unknown
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
    const T& GetLast() const { return (*this)[size - 1]; }
};

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
protected:
    virtual bool DoResolve(Resolution&, float, ExtraResolutionData*) const;
private:
    struct RateOfFireData {
        unsigned rate; // inferred
        BSResource::ID file; // inferred
    };
    BGSSoundDescriptorForm* pBaseDescriptor;
    BSTArray<RateOfFireData> RateDataA;
};

// src: PC_PDB_2019 0x1402cb8e0
bool BGSAutoWeaponSoundDef::DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const
{
    if (!pBaseDescriptor || !pBaseDescriptor->DoResolve(arResolution, afDistance, apData))
        return false;
    if (apData) {
        if (!DAT_1458e2cd0)
            BSCRC32::GenerateCRC(DAT_1458e2cd0, DAT_142c6c390, BSCRC32::PreserveCase, 0);
        if (apData->uiTypeID == DAT_1458e2cd0 && 0 < RateDataA.size) {
            unsigned rate = *static_cast<const unsigned*>(apData->pPayload);
            unsigned index = 0;
            if (rate <= RateDataA[0].rate) {
                arResolution.File = RateDataA[0].file;
            } else {
                const RateOfFireData& last = RateDataA.GetLast();
                if (rate >= last.rate) {
                    arResolution.File = last.file;
                    index = RateDataA.size - 1;
                } else {
                    bool found = false;
                    for (unsigned i = 1; !found && i < RateDataA.size; ++i) {
                        if (RateDataA[i].rate >= rate) {
                            found = true;
                            int above = int(RateDataA[i].rate - rate);
                            int below = int(rate - RateDataA[i - 1].rate);
                            index = above > below ? i - 1 : i;
                            arResolution.File = RateDataA[index].file;
                        }
                    }
                }
            }
            arResolution.uiSourceID |= index << 24;
        }
    }
    return true;
}
}   // namespace f4m_1402cb8e0

// @f4 0x1402cbaa0
// BGSAutoWeaponSoundDef::DoMultiResolve   bgsautoweaponsounddef.cpp:284
namespace f4m_1402cbab0 {
// The argument reset.  src: traced callee
extern "C" void BSTArray_SetSize(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool BGSStandardSoundDef_DoMultiResolve(SoundDef* self, SoundArg* arg, void* a3)
{
    BSTArray_SetSize(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, a3);
}
}   // namespace f4m_1402cbab0

// @f4 0x1402cbaf0
// BGSAutoWeaponSoundDef::DoAudibilityTest   bgsautoweaponsounddef.cpp:293
namespace f4m_1402cbb00 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual bool unknown018();
};

struct ContainingObject
{
    uint8_t unknown000[0x20];
    Interface unknown020;
};

struct Object
{
    uint8_t unknown000[0x18];
    ContainingObject* unknown018;
};

bool BGSAutoWeaponSoundDef_DoAudibilityTest(Object* object)
{
    ContainingObject* container = object->unknown018;
    if (container != NULL && container->unknown020.unknown018())
        return true;
    return false;
}
}   // namespace f4m_1402cbb00

// @f4 0x1402cbb20
// BGSAutoWeaponSoundDef::DoGetMultiResolves   bgsautoweaponsounddef.cpp:299
namespace f4m_1402cbb30 {
class BGSAutoWeaponSoundDef;

// src: RTTI and CommonLibF4, BSISoundDescriptor::DoGetMultiResolves, slot 4.
extern "C" bool BGSAutoWeaponSoundDef_DoGetMultiResolves(const BGSAutoWeaponSoundDef*)
{
    return false;
}
}   // namespace f4m_1402cbb30

// @f4 0x1402cbb30
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::ConstructItems<BGSAutoWeaponSoundDef::RateOfFireData const &>   bstarray.inl:1352
namespace f4m_1402cbb40 {
void BSTArray_ConstructItems(int64_t *argument1,uint64_t argument2,uint32_t argument3,uint32_t *argument4)



{

  uint32_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  

  destination1 = (uint32_t *)((argument2 & 0xffffffff) * 0x10 + *argument1);

  if (argument3 != 0) {

    destination2 = destination1 + 3;

    value3 = (uint64_t)argument3;

    do {

      if (destination1 != (uint32_t *)0x0) {

        *destination1 = *argument4;

        destination2[-2] = argument4[1];

        destination2[-1] = argument4[2];

        *destination2 = argument4[3];

      }

      destination1 = destination1 + 4;

      destination2 = destination2 + 4;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_1402cbb40

// @f4 0x1402cbb80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:962
namespace f4m_1402cbb90 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1402cbb90

// @f4 0x1402cbc10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<uns   bstscattertable.h:438
namespace f4m_1402cbc20 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402cbc20

// @f4 0x1402cbd80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:1058
namespace f4m_1402cbd90 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash of a 32-bit key.
inline uint32_t Hash(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

struct HashEntry;
struct MapValue;

// Hash map keyed by 32-bit values with its buckets at 0xd8.
struct HashMap
{
    uint8_t header[0xd8];
    HashEntry* entries;  // 0xd8

    bool BSTScatterTableKernel_SetAt(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue* value, void* extra);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl(const uint32_t* key, MapValue* value, void* extra);
};

// Inserts the key, growing the table until the insert succeeds.
void HashMap::BSTScatterTableBase_SetAtImpl(const uint32_t* key, MapValue* value, void* extra)
{
    uint32_t hash = Hash(*key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_1402cbd90

// @f4 0x1402cbe20
// AutoRegisterCreator<BGSAutoWeaponSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::AutoRegisterCreator<BGSAutoWeaponSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescripto   bstcreatefactory.h:124
namespace f4m_1402cbe30 {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl_2(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BGSSoundDescriptor>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const uint32_t& key);
};

typedef AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8> >
    AutoWeaponSoundCreator;

// Constructs the creator for automatic-weapon sound descriptors and registers it under key.
template <>
AutoWeaponSoundCreator* AutoWeaponSoundCreator::AutoRegisterCreator_ctor(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1402cbe30

// @f4 0x1402cbe70
// AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDef,BGSSoundDescriptor>,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDe   bstfactory.h:205
namespace f4m_1402cbe80 {
class BGSSoundDescriptor;
class BGSAutoWeaponSoundDef;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}
    AutoRegisterFactory* AutoRegisterFactory_ctor(const uint32_t& key);

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl_2(key, this);
    }
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>,
    BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8>
> AutoWeaponSoundFactory;

template <>
AutoWeaponSoundFactory* AutoWeaponSoundFactory::AutoRegisterFactory_ctor(const uint32_t& key)
{
    this->AutoWeaponSoundFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_1402cbe80

// @f4 0x1402cbec0
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402cbed0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402cbed0

// @f4 0x1402cbee0
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_1402cbef0 {
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTArray with a 24-byte inline buffer (BSTSmallArray layout: the capacity's high bit marks inline storage).
// src: reasoned name
struct BSTSmallArray24 {
    BSTSmallArray24();

    uint32_t capacity;
    uint64_t inlineBuffer[3];
    BSTArrayBase base;
};

BSTSmallArray24::BSTSmallArray24()
{
    capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
}
}   // namespace f4m_1402cbef0

// @f4 0x1402cc020
// BSTSmallArray<BSAudioMonitor::Request,3>::BSTSmallArray<BSAudioMonitor::Request,3>   bstsmallarray.inl:129
namespace f4m_1402cc030 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402cc030

// @f4 0x1402cc0f0
// BGSAudio::FXContext::FXContext   bgsaudio.h:78
namespace f4m_1402cc100 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSAudio_FXContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "sound\\");
	return apThis;
}
}   // namespace f4m_1402cc100

// @f4 0x1402cc150
// BSISoundDescriptor::Resolution::Resolution   bsisounddescriptor.h:63
namespace f4m_1402cc160 {
extern "C" uint32_t DAT_1458d4178;
extern "C" uint8_t DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" uint8_t QEmptyString_2_destroy_empty;

extern "C" void BSFixedString_ctor(void* object, const char* text);
extern "C" void atexit_f(void* target);
extern "C" void* BSFixedString_QString(void* text);

struct Pair1402cc160_1402cc160
{
    uint32_t low;                        
    uint32_t high;                       
};

struct InitializedObject1402cc160_1402cc160
{
    uint64_t unk00;                      
    uint32_t unk08;                      
    Pair1402cc160_1402cc160 unk0c;                 
    uint32_t unk14;                      
    Pair1402cc160_1402cc160 unk18;                 
    Pair1402cc160_1402cc160 unk20;                 
    Pair1402cc160_1402cc160 unk28;                 
    uint32_t unk30;                      
    uint32_t unk34;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    BSTArrayBase array;                  
};

extern "C" void BSResource_ID_ctor(InitializedObject1402cc160_1402cc160* object, void* value);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

InitializedObject1402cc160_1402cc160* BSISoundDescriptor_Resolution_ctor(InitializedObject1402cc160_1402cc160* object)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    void* value = BSFixedString_QString(&DAT_1458d4170);
    BSResource_ID_ctor(object, value);
    uint64_t zero = 0;
    *(uint64_t*)&object->unk0c = zero;
    object->unk14 = (uint32_t)zero;
    *(uint64_t*)&object->unk18 = zero;
    *(uint64_t*)&object->unk20 = zero;
    *(uint64_t*)&object->unk28 = zero;
    object->unk30 = 0x80000000;
    BSTArrayBase_ctor(&object->array);
    return object;
}
}   // namespace f4m_1402cc160

// @f4 0x1402cc1f0
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::~BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402cc200 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402cc200

// @f4 0x1402cc230
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::~BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_1402cc240 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x10];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_2(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_1402cc240

// @f4 0x1402cc2c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:1024
namespace f4m_1402cc2d0 {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void BSTScatterTableKernel_NoOpFunctor(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void BSTScatterTableBase_dtor(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace f4m_1402cc2d0

// @f4 0x1402cc380
// BSTSmallArray<BSAudioMonitor::Request,3>::~BSTSmallArray<BSAudioMonitor::Request,3>
namespace f4m_1402cc390 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1402cc390 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1402cc390 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1402cc390 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1402cc390::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1402cc390

// @f4 0x1402cc410
// BSISoundDescriptor::Resolution::~Resolution
namespace f4m_1402cc420 {
// Destroys the small-buffer array member at +0x30: frees its storage when it has any, clears the count, then runs
// the BSTArrayBase destructor. The top bit of the array's first field selects its inline storage.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray1402cc420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x18];
    } storage;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray1402cc420* array);   // frees the storage
void BSTArrayBase_dtor(BSTArrayBase* base);           // BSTArrayBase's destructor

struct Owner1402cc420 {
    uint8_t unk00[0x30];
    SmallArray1402cc420 array;
};

void BSISoundDescriptor_Resolution_dtor(Owner1402cc420* owner)
{
    SmallArray1402cc420* array = &owner->array;
    void* data = (array->flags & 0x80000000) ? static_cast<void*>(array->storage.local) : array->storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_1402cc420

// @f4 0x1402cc480
// AutoRegisterCreator<BGSAutoWeaponSoundDef,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::`scalar deleting destructor'
namespace f4m_1402cc490 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc490

// @f4 0x1402cc4d0
// AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDef,BGSSoundDescriptor>,BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8> >::`scalar deleting destructor'
namespace f4m_1402cc4e0 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterFactory_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* object, uint32_t flags)
{
    object->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cc4e0

// @f4 0x1402cc520
// BSTDerivedCreator<BGSAutoWeaponSoundDef,BGSSoundDescriptor>::`scalar deleting destructor'
namespace f4m_1402cc530 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc530

// @f4 0x1402cc570
// BSTScatterTableEntry<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402cc580 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402cc580

// @f4 0x1402cc5c0
// IBSTCreator<BGSSoundDescriptor>::`scalar deleting destructor'
namespace f4m_1402cc5d0 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* IBSTCreator_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc5d0

// @f4 0x1402cc610
// BGSAutoWeaponSoundDef::`scalar deleting destructor'
namespace f4m_1402cc620 {
extern "C" const void* const DAT_142c6c2b8[];
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BGSSoundDescriptor_dtor(void* object);

struct AutoWeaponSoundArray_1402cc620 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct AutoWeaponSoundDef_1402cc620 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AutoWeaponSoundArray_1402cc620 array;
};

AutoWeaponSoundDef_1402cc620* BGSAutoWeaponSoundDef_scalar_deleting_destructor(AutoWeaponSoundDef_1402cc620* object, uint32_t flags)
{
    object->vtable = DAT_142c6c2b8;
    object->array.Destroy();
    BGSSoundDescriptor_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1402cc620

// @f4 0x1402cc6b0
// BGSSoundDescriptor::`scalar deleting destructor'
namespace f4m_1402cc6c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSSoundDescriptor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSoundDescriptor_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSSoundDescriptor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cc6c0

// @f4 0x1402cc710
// BSISoundDescriptor::`scalar deleting destructor'
namespace f4m_1402cc720 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6c228;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundDescriptor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6c228;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402cc720

// @f4 0x1402cc760
// BSISoundDescriptor::Resolution::`scalar deleting destructor'
namespace f4m_1402cc770 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct TableEntry
{
    uint64_t payload[6];
    EntryValues values;

    TableEntry* BSISoundDescriptor_Resolution_scalar_deleting_destructor(uint32_t flags);
};

TableEntry* TableEntry::BSISoundDescriptor_Resolution_scalar_deleting_destructor(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402cc770

// @f4 0x1402cc7f0
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402cc800 {
// BGSAutoWeaponSoundDef::RateOfFireData
struct BGSAutoWeaponSoundDef_RateOfFireData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSAutoWeaponSoundDef_RateOfFireData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::Add(const BGSAutoWeaponSoundDef_RateOfFireData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSAutoWeaponSoundDef_RateOfFireData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSAutoWeaponSoundDef_RateOfFireData*>(data)[index]) BGSAutoWeaponSoundDef_RateOfFireData(item);
    }
    return index;
}
}   // namespace f4m_1402cc800

// @f4 0x1402cc870
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402cc880 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSAutoWeaponSoundDef::RateOfFireData) */);
}
}   // namespace f4m_1402cc880

// @f4 0x1402cc8d0
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402cc8e0 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402cc8e0

// @f4 0x1402cc900
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402cc910 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;             // 0x00
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
struct StackArray_1402cc910;
void BSTSmallArrayHeapAllocatorCore_Deallocate(StackArray_1402cc910* array) throw();

// Havok-style array head: capacity with a DONT_DEALLOCATE flag, and its data pointer.
struct StackArray_1402cc910 {
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    void* data;                     // 0x08
};

struct Element_1402cc910 {
    char pad00[0x30];
    StackArray_1402cc910 array;     // 0x30
    char pad40[0x10];
    BSTArrayBase base;              // 0x50
    char pad54[4];

    void Destroy() throw()
    {
        void* block = (array.capacityAndFlags & 0x80000000) ? (void*)&array.data : array.data;
        BSTArrayBase* b = &base;
        if (block) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&array);
            b->size = 0;
        }
        BSTArrayBase_dtor(b);
    }
};

struct ElementArray_1402cc910 : BSScrapArrayAllocator {
    Element_1402cc910* entries;     // 0x08
    uint32_t pad10;
    uint32_t pad14;
    BSTArrayBase base;              // 0x18

    void BSTArray_Clear(bool deallocate);
};

void ElementArray_1402cc910::BSTArray_Clear(bool deallocate)
{
    Element_1402cc910* e = entries;
    if (e) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            e[i].Destroy();
        if (deallocate)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1402cc910

// @f4 0x1402cc9a0
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_1402cc9b0 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1402cc9b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray_1402cc9b0 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_1402cc9b0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1402cc9b0::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1402cc9b0

// @f4 0x1402cc9e0
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1402cc9f0 {
namespace BSResource
{
    struct ID
    {
        uint32_t m_file;
        uint32_t m_ext;
        uint32_t m_dir;
    };
}

void BSTArrayBase_ctor(BSTArrayBase* a_array);
namespace BSResource { struct ID; }
void BSResource_ID_ctor(BSResource::ID* a_id, const char* a_name);

void BSFixedString_ctor(BSFixedString* a_string, const char* a_text);
extern BSFixedString DAT_1458d4170;
extern int DAT_1458d4178;
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*a_function)());

struct Resolution_1402cc9f0
{
    BSResource::ID m_id;
    uint32_t m_unk0c;
    uint32_t m_unk10;
    uint32_t m_unk14;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint32_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    BSTArrayBase m_array;

    void Init()
    {
        const char* name = EmptyName();
        BSResource_ID_ctor(&m_id, name);
        m_unk0c = 0;
        m_unk10 = 0;
        m_unk14 = 0;
        m_unk18 = 0;
        m_unk20 = 0;
        m_unk28 = 0;
        uint32_t& sentinel = m_unk30;
        sentinel = 0x80000000;
        BSTArrayBase_ctor(&m_array);
    }

    static const char* EmptyName()
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty_2);
        }
        return DAT_1458d4170.QString();
    }
};

struct ResolutionArray_1402cc9f0
{
    void* m_allocator;
    Resolution_1402cc9f0* m_data;

    void BSTArray_ConstructDefaultItems(uint32_t a_start, uint32_t a_count);
};

void ResolutionArray_1402cc9f0::BSTArray_ConstructDefaultItems(uint32_t a_start, uint32_t a_count)
{
    Resolution_1402cc9f0* entry = &m_data[a_start];
    for (uint32_t i = 0; i < a_count; ++i, ++entry)
    {
        if (entry != 0)
            entry->Init();
    }
}
}   // namespace f4m_1402cc9f0

// @f4 0x1402ccac0
// BSTDerivedCreator<BGSAutoWeaponSoundDef,BGSSoundDescriptor>::Create   bstcreatefactory.h:110
namespace f4m_1402ccad0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray {
    Allocator storage;
    BSTArrayBase count;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

class BGSSoundDescriptor {
    void* sound;
    unsigned flags;
public:
    BGSSoundDescriptor() : sound(0), flags(0) {}
    virtual ~BGSSoundDescriptor();
};

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
    void* descriptor;
    BSTArray<BGSSoundDescriptor*, BSTArrayHeapAllocator> sounds;
public:
    BGSAutoWeaponSoundDef() : descriptor(0) {}
    virtual ~BGSAutoWeaponSoundDef();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1402ccad0
BGSSoundDescriptor* BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSAutoWeaponSoundDef), 0, false);
    return new (storage) BGSAutoWeaponSoundDef;
}
}   // namespace f4m_1402ccad0

// @f4 0x1402ccb60
// BSTDerivedCreator<BGSAutoWeaponSoundDef,BGSSoundDescriptor>::Destroy   bstcreatefactory.h:111
namespace f4m_1402ccb70 {
class BGSAutoWeaponSoundDef;

class BGSSoundDescriptor {
public:
    virtual ~BGSSoundDescriptor();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> {
    virtual ~BSTDerivedCreator();
    virtual BGSAutoWeaponSoundDef* Create();
    virtual void Destroy(BGSSoundDescriptor* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Destroy(BGSSoundDescriptor* object)
{
    delete object;
}
}   // namespace f4m_1402ccb70

// @f4 0x1402ccb80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<uns   bstscattertable.h:211
namespace f4m_1402ccb90 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1402ccb90

// @f4 0x1402ccb90
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402ccba0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1402ccba0

// @f4 0x1402ccba0
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402ccbb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<24>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

template<>
// src: PC_PDB_2019 0x1402ccbb0
void BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSISoundDescriptor::Resolution Resolution;
    Resolution* next = static_cast<Resolution*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Resolution();
}
}   // namespace f4m_1402ccbb0

// @f4 0x1402ccc50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<uns   bstscattertable.h:236
namespace f4m_1402ccc60 {
// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BGSSoundDescriptor>*: the counts of a hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorBGSSoundDescriptorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntryKernel::BSTScatterTableKernel_GetNewEntry(UintIBSTCreatorBGSSoundDescriptorEntry* entries)
{
    UintIBSTCreatorBGSSoundDescriptorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402ccc60

// @f4 0x1402ccd00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<uns   bstscattertable.h:148
namespace f4m_1402ccd10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402ccd10

// @f4 0x1402ccd10
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1402ccd20 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402ccd20 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_1402ccd20* p) { return p->value; }
}   // namespace f4m_1402ccd20

// @f4 0x1402ccd20
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,8,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1402ccd30 {
// src: PC_PDB_2019 0x1402ccd30
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BGSSoundDescriptor;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436e06b8;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436e06b8), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e2ce0;
extern uint32_t DAT_1458e2dd8;
extern FactoryInstance DAT_1458e2cf0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e2ce0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e2ce0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e2ce0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2dd8 & 1))
    {
        DAT_1458e2dd8 |= 1;
        new (&DAT_1458e2cf0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e2ce0 = 2;
    }
    return DAT_1458e2cf0;
}
}   // namespace f4m_1402ccd30

// @f4 0x1402cce70
// BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,8,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1402cce80 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_2(&member, first, &second);
    return true;
}
}   // namespace f4m_1402cce80

// @f4 0x1402cce90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:916
namespace f4m_1402ccea0 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1402ccea0

// @f4 0x1402ccf50
// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1402ccf60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1402ccf60

// @f4 0x1402ccfa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<uns   bstscattertable.h:370
namespace f4m_1402ccfb0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1402ccfb0

// @f4 0x1402cd0f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsig   bstscattertable.h:1077
namespace f4m_1402cd100 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash(Unk1402cd100* self);

void BSTScatterTableBase_SetAtImpl_2(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *value, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt(self, self->field_d8, id, value, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash(self);
        } while (!BSTScatterTableKernel_SetAt(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_1402cd100

// @f4 0x1402cd180
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402cd190 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

namespace bst_ss_1402cd190 {

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct InnerSmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[3];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(inlineData) : heapData;
    }
};
struct InnerSmallArr {
    InnerSmallAlloc alloc;
    BSTArrayBase base;
    __forceinline ~InnerSmallArr() {
        if (alloc.Data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&alloc);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct Elem {
    uint64_t f00[6];
    InnerSmallArr arr30;
};
struct Arr {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_1402cd190

extern "C" bool BSScrapArrayAllocator_Allocate(bst_ss_1402cd190::ScrapAlloc* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(bst_ss_1402cd190::ScrapAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems(bst_ss_1402cd190::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_DestructItems_2(bst_ss_1402cd190::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize(bst_ss_1402cd190::Arr* self, uint32_t newSize) {
    using namespace bst_ss_1402cd190;
    bool ok = true;
    if (newSize == 0) {
        Elem* p = static_cast<Elem*>(self->alloc.data);
        if (p) {
            uint32_t cnt = self->base.size;
            for (uint32_t i = 0; i < cnt; ++i) {
                p[i].~Elem();
            }
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSScrapArrayAllocator_Allocate(&self->alloc, newSize, 0x58);
            } else {
                ok = BSScrapArrayAllocator_Reallocate(&self->alloc, newSize, oldSize, 0, 0, 0x58);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            BSTArray_DestructItems_2(self, newSize, oldSize - newSize);
        } else {
            BSTArray_ConstructDefaultItems(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_1402cd190

// @f4 0x1429c07f0
// `anonymous namespace'::`dynamic initializer for 'registerBGSSoundDescriptorCompound''   bgsautoweaponsounddef.cpp:24
namespace f4m_1429c0800 {
extern uint32_t DAT_1458e2cd0;
extern void* DAT_1458e2cd8;
extern char DAT_142c6c358;
extern char DAT_142c6c378;
extern char destroy_registerBGSSoundDescriptorCompound;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorCompound() {
    if (DAT_1458e2cd0 == 0) {
        BSCRC32_GenerateCRC(&DAT_1458e2cd0, "BGSAutoWeaponSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1458e2cd0;
        DAT_1458e2cd8 = &DAT_142c6c358;
        void* factory = &DAT_1458e2cd8;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    DAT_1458e2cd8 = &DAT_142c6c378;
    return atexit_f(&destroy_registerBGSSoundDescriptorCompound);
}
}   // namespace f4m_1429c0800

// @f4 0x142b62420
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,8,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b62430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2cf8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458e2cf8); }
}   // namespace f4m_142b62430

// @f4 0x142b62430
// `anonymous namespace'::`dynamic atexit destructor for 'registerBGSSoundDescriptorCompound''
namespace f4m_142b62440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1458e2cd8;

void destroy_registerBGSSoundDescriptorCompound_2()
{
    DAT_1458e2cd8 = &DAT_142c6c318;
}
}   // namespace f4m_142b62440
