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
