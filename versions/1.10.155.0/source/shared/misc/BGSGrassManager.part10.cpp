#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x14018f860
// BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles   bgsgrassmanager.cpp:121
namespace f4m_14018f870 {
// BGSQueuedGrassModelHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BGSQueuedGrassModelHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BGSQueuedGrassModelHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142c4f558[];
extern const void* const DAT_142c4f610[];
extern const void* const DAT_142c5bc48[];
extern const void* const DAT_142c5bd00[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BGSQueuedGrassModelHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BGSQueuedGrassModelHandles (BSQueuedResourceCollection constructor inlined)
BGSQueuedGrassModelHandles* ConstructBGSQueuedGrassModelHandles(BGSQueuedGrassModelHandles* handles, void* arg1, void* arg2)
{
    BSQueuedResourceCollectionBase_ctor(handles, arg1, arg2, true);
    handles->vtable = DAT_142c4f558;
    handles->postFlushNotifyVtable = DAT_142c4f610;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142c5bc48;
    handles->postFlushNotifyVtable = DAT_142c5bd00;
    return handles;
}
}   // namespace f4m_14018f870

// @f4 0x14018fe40
// BGSGrassManager::~BGSGrassManager   bgsgrassmanager.cpp:185
namespace f4m_14018fe50 {
class BGSGrassManager;
class MemoryManager;
void BGSGrassManager_dtor(uint8_t *self);
class BGSGrassManager {
public:
    void Clear();
};
class MemoryManager {
    friend void BGSGrassManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_1458d0a98;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArray_dtor(uint8_t *);
void BSTScatterTableBase_dtor(uint8_t *);

inline uint32_t decref_19(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void BGSGrassManager_dtor(uint8_t *self)
{
    int64_t *v1;
    struct { uint32_t v; } w_v2;
    uint8_t *v3;
    int64_t *v4;

    w_v2.v = etMemContextS;
    etMemContextS = 0x20;
    ((BGSGrassManager *)(self))->Clear();
    v3 = *(uint8_t **)(self + 0x78);
    if (v3 != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
    }
    etMemContextS = w_v2.v;
    v4 = *(int64_t **)(self + 0x60);
    if (v4 != (int64_t *)0x0) {
        v1 = v4 + 1;
        decref_19(v1, v4);
    }
    BSTArray_dtor ((uint8_t *)(self + 0x40));
    BSTScatterTableBase_dtor ((uint8_t *)(self + 0x10));
    DAT_1458d0a98 = 0;
    return;
}
}   // namespace f4m_14018fe50

// @f4 0x140191150
// BGSGrassManager::AddCellGrassFromFile   bgsgrassmanager.cpp:830
namespace f4m_140191160 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool BSMultiStreamInstanceTriShape_bQueuedGroupAttach;
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(void *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, void *, unsigned, unsigned);
struct GrassAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T> struct GrassArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline GrassArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&size);
  }
  __forceinline void reserve(unsigned requested) {
    unsigned current = capacity;
    if (requested > current) {
      GrassAllocatorFunctor f = {DAT_142c4a948, this};
      BSTArrayBase_SetAllocSize(this, &f, current, requested, sizeof(T));
    }
  }
  __forceinline void push_back(const T &value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {DAT_142c4a948, this};
    unsigned index = BSTArrayBase_AddUninitialized(this, &f, current, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
  __forceinline void appendGroup(T value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {DAT_142c4a948, this};
    unsigned index = BSTArrayBase_AddUninitialized(this, &f, current, sizeof(T));
    f.vtable = DAT_142c496c8;
    {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};
class BSInstanceTriShape {
public:
  struct Methods {
    void *destructor;
    void (*deleteThis)(BSInstanceTriShape *);
  } *methods;
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer &operator=(T *next) {
    T *old = ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old) {
        long remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
          old->methods->deleteThis(old);
      }
    }
    return *this;
  }
};
struct CellGrassData {
  unsigned __int64 uiGrassTypeKey;
  BSFixedString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  GrassArray<unsigned> HandleA;
  __forceinline CellGrassData() {}
};
class ExtraDataList;
class TESWorldSpace {
public:
  struct Methods {
    void *formMethods[58];
    const char *(*editorID)(TESWorldSpace *);
  } *methods;
};
class TESObjectCELL {
public:
  char form[0x40];
  unsigned char cellFlags;
  ExtraDataList *extraList;
  char cellData[0x78];
  TESWorldSpace *worldSpace;
  TESWorldSpace *world() const { return cellFlags & 1 ? 0 : worldSpace; }
};
extern void TESObjectCELL_GetDataXandY(const TESObjectCELL *, int &, int &);
extern GrassArray<CellGrassData *> *ExtraDataList_GetGrassHandleArray(ExtraDataList *, bool);
extern CellGrassData *TESObjectCELL_GetGrassData(TESObjectCELL *, BSInstanceTriShape *);
extern int BSsprintf(char *, size_t, const char *, ...);
class BSIOStreamTraits {
public:
  void *spStream;
  bool bValid;
  BSFixedString FileName;
  unsigned Read(void *, unsigned) throw();
};
namespace BSResource {
class Location;
}
class BSIStream {
public:
  BSIOStreamTraits traits;
  BSIStream(const char *, BSResource::Location *, bool) throw();
  virtual ~BSIStream() throw();
};
class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange,
      fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam() throw();
};
class BGSGrassManager {
public:
  bool AddCellGrassFromFile(TESObjectCELL &arCell) throw();
};
extern BSInstanceTriShape *BGSGrassManager_LoadGrassType(BGSGrassManager *, GrassParam *, int,
                                         int, unsigned __int64 &,
                                         BSFixedString &);
extern void BSMultiStreamInstanceTriShape_AddGroupQueued(BSInstanceTriShape *, BSIStream *,
                          GrassArray<unsigned> *);
extern unsigned BSMultiStreamInstanceTriShape_AddGroup(BSInstanceTriShape *, BSIStream *);

// src: PC_PDB_2019 0x140191160
bool BGSGrassManager::AddCellGrassFromFile(TESObjectCELL &arCell) throw() {
  int icellx = 0;
  int icelly = 0;
  TESObjectCELL_GetDataXandY(&arCell, icellx, icelly);
  const int grassX = icellx / 12, grassY = icelly / 12;
  GrassArray<CellGrassData *> *records = ExtraDataList_GetGrassHandleArray(arCell.extraList, true);
  bool loaded = false;
  char pfilename[260];
  TESWorldSpace *world = arCell.world();
  BSsprintf(pfilename, sizeof(pfilename), "Grass\\%sx%04dy%04d.gid",
                world->methods->editorID(world), icellx, icelly);
  BSIStream is(pfilename, 0, false);
  if (is.traits.bValid) {
    loaded = true;
    unsigned uinumdata;
    is.traits.Read(&uinumdata, sizeof(uinumdata));
    records->reserve(records->size + uinumdata);
    for (unsigned i = 0; i < uinumdata; ++i) {
      char modelfilename[260];
      unsigned uimodelfilenamelen;
      is.traits.Read(&uimodelfilenamelen, sizeof(uimodelfilenamelen));
      is.traits.Read(modelfilename, uimodelfilenamelen);
      GrassParam gp;
      gp.pcGeomFilename = modelfilename;
      is.traits.Read(&gp.fWavePeriod, 4);
      is.traits.Read(&gp.iGrassID, 4);
      is.traits.Read(&gp.bFitToSlope, 1);
      is.traits.Read(&gp.bUniformScaing, 1);
      is.traits.Read(&gp.bVertexLighting, 1);
      unsigned uinumgroups;
      is.traits.Read(&uinumgroups, 4);
      BSFixedString grassName;
      unsigned __int64 uitypekey;
      BSInstanceTriShape *shape =
          BGSGrassManager_LoadGrassType(this, &gp, grassX, grassY, uitypekey, grassName);
      if (shape) {
        CellGrassData *record = TESObjectCELL_GetGrassData(&arCell, shape);
        if (!record) {
          if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
          record = new (
              MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                            sizeof(CellGrassData), 0, false)) CellGrassData;
          record->pTriShape = shape;
          record->uiGrassTypeKey = uitypekey;
          record->GrassModelKey = grassName;
          records->push_back(record);
        }
        for (unsigned group = 0; group < uinumgroups; ++group) {
          if (BSMultiStreamInstanceTriShape_bQueuedGroupAttach)
            BSMultiStreamInstanceTriShape_AddGroupQueued(shape, &is, &record->HandleA);
          else
            record->HandleA.appendGroup(BSMultiStreamInstanceTriShape_AddGroup(shape, &is));
        }
      } else {
        i = uinumdata;
      }
    }
  }
  return loaded;
}
}   // namespace f4m_140191160

// @f4 0x1401919e0
// BGSGrassManager::ShowCellGrass   bgsgrassmanager.cpp:959
namespace f4m_1401919f0 {
struct Slot {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
    uint8_t active;
};

struct SlotTable {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    Slot** slots;
};

struct Entry {
    uint64_t key;
    SlotTable** binding;
    Entry* next;
};

struct IndexIterator {
    IndexIterator(uint32_t* p) : ptr(p) {}
    uint32_t operator*() const { return *ptr; }
    IndexIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const IndexIterator& other) const { return ptr != other.ptr; }
    uint32_t* ptr;
};

struct IndexArray {
    IndexIterator begin() { return IndexIterator(size == 0 ? 0 : data); }
    IndexIterator end() { return IndexIterator(size == 0 ? 0 : data + size); }
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Item {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    IndexArray indices;
};

struct ItemArray {
    Item** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Source {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* owner;
};

class Registry {
public:
    void BGSGrassManager_ShowCellGrass(Source* source, bool flag);
    bool Lookup(const Item* item, uint32_t hash, SlotTable**& binding);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    Entry* sentinel;
    uint64_t unk28;
    Entry* entries;
};

ItemArray* ExtraDataList_GetGrassHandleArray(void* owner, uint32_t arg);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

bool Registry::Lookup(const Item* item, uint32_t hash, SlotTable**& binding)
{
    Entry* found = 0;
    Entry* entry = 0;
    if (entries)
        entry = (Entry*)((uint8_t*)entries + (size_t)((capacity - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == item->key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    bool ok = found != 0;
    if (ok)
        binding = found->binding;
    return ok;
}

void Registry::BGSGrassManager_ShowCellGrass(Source* source, bool flag)
{
    ItemArray* array = ExtraDataList_GetGrassHandleArray(source->owner, 0);
    if (!array)
        return;
    for (uint32_t i = 0; i < array->size; ++i) {
        Item* item = array->data[i];
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, item->key, 0);
        SlotTable** binding;
        if (Lookup(item, hash, binding)) {
            SlotTable* table = *binding;
            if (table) {
                IndexIterator it = item->indices.begin();
                IndexIterator end = item->indices.end();
                for (; it != end; ++it) {
                    Slot* slot = table->slots[*it];
                    if (slot)
                        slot->active = (flag == 0);
                }
            }
        }
    }
}
}   // namespace f4m_1401919f0

// @f4 0x140191d10
// BGSGrassManager::SetEnabled   bgsgrassmanager.cpp:1164
namespace f4m_140191d20 {
extern "C" uint8_t DAT_1436d8af0;
extern "C" float DAT_1436d8b08;
extern "C" float DAT_1436d8b68;
extern "C" float DAT_142c4b1a0;

extern "C" void BGSGrassManager_SetEnabled(void* self, uint8_t flag)
{
    if (flag != 0 && DAT_1436d8af0 != 0) {
        float threshold = DAT_142c4b1a0 + DAT_1436d8b08;
        if (DAT_1436d8b68 >= threshold) {
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x80) = 1;
            return;
        }
    }
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x80) = 0;
}
}   // namespace f4m_140191d20

// @f4 0x140191d50
// BGSGrassManager::UpdateGrassRadius   bgsgrassmanager.cpp:194
namespace f4m_140191d60 {
class BSGrassShaderProperty { public: static void SetFadeParameters(float, float, float, float); };

class BGSGrassManager {
public:
    char pad[0x58];
    float fGrassRadius;
    void UpdateGrassRadius();
};

extern float DAT_1436d8b50;
extern float DAT_1436d8b68;
extern uint32_t DAT_1436d9b50;

// src: PC_PDB_2019 0x140191d60
void BGSGrassManager::UpdateGrassRadius() {
    fGrassRadius = DAT_1436d8b68 + DAT_1436d8b50;
    float limit = (float)(int64_t)(uint32_t)(DAT_1436d9b50 << 12);
    if (fGrassRadius > limit) fGrassRadius = limit;
    float nearFade = DAT_1436d8b68;
    if (nearFade > fGrassRadius) nearFade = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, nearFade, fGrassRadius);
}
}   // namespace f4m_140191d60

// @f4 0x140191db0
// BGSGrassManager::CreateCellGrassDirectory   bgsgrassmanager.cpp:1196
namespace f4m_140191dc0 {
struct ResourceId
{
    uint32_t fileHash;
    uint32_t extension;
    uint32_t directoryHash;
};

struct FileNameHash
{
    uint32_t nameHash;
    uint32_t extension;
};

extern ResourceId CellGrassDir_f;

ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
FileNameHash* BSResource_FileID_ctor(FileNameHash* hash, const char* name);
void BSResource_SDirectory2_ReplicateDirTo(const ResourceId* path, const ResourceId* replacement, bool matchExtension, uint32_t extension);

void BGSGrassManager_CreateCellGrassDirectory()
{
    ResourceId grassDirectory;
    BSResource_ID_ctor(&grassDirectory, "meshes\\landscape\\grass\\");

    FileNameHash nifName;
    const FileNameHash* nif = BSResource_FileID_ctor(&nifName, ".nif");
    BSResource_SDirectory2_ReplicateDirTo(&grassDirectory, &CellGrassDir_f, true, nif->extension);
}
}   // namespace f4m_140191dc0

// @f4 0x140192820
// BGSGrassManager::CheckCreateFromDensity   bgsgrassmanager.cpp:442
namespace f4m_140192830 {
namespace BSRandom { int Int(int aMin, int aMax); }

class BGSGrassManager
{
public:
    bool CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY);
};

// src: PC_PDB_2019 0x140192830
bool BGSGrassManager::CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY)
{
    float fx = afX * 2.0f * fgrassSizeInv;
    float fy = afY * 2.0f * fgrassSizeInv;
    int ix = (int)fx;
    int iy = (int)fy;
    fx -= (float)ix;
    fy -= (float)iy;
    float d00 = apfDensityA[iy * 3 + ix];
    float d01 = apfDensityA[iy * 3 + ix + 1];
    float d10 = apfDensityA[(iy + 1) * 3 + ix];
    float d11 = apfDensityA[(iy + 1) * 3 + ix + 1];
    float density = ((1.0f - fx) * d00 + fx * d01) * (1.0f - fy) + ((1.0f - fx) * d10 + fx * d11) * fy;
    int threshold = (int)(__int64)(density * 32768.0f);
    return threshold != 0 && BSRandom::Int(0, 0x7fff) < threshold;
}
}   // namespace f4m_140192830

// @f4 0x140193140
// `anonymous namespace'::ReadFromBuffer   bgsgrassmanager.cpp:713
namespace f4m_140193150 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

unsigned int ReadFromBuffer_f(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned __int64 v0 = apArg1->u0;
	if (v0 < auiArg0)
	{
	unsigned int v1;
	v1 = (unsigned int)auiArg3;
	if (((unsigned __int64)((unsigned int)auiArg3) + v0) > auiArg0)
	{
	v1 = (unsigned int)auiArg0 - (unsigned int)v0;
	}
	memcpy_s((void*)auiArg2, (unsigned int)auiArg3, (const void*)v0, v1);
	apArg1->u0 = apArg1->u0 + (unsigned __int64)v1;
	return v1;
	}
	return 0;
}
}   // namespace f4m_140193150

// @f4 0x140193400
// <lambda_e7c8f72a0deffc55adec06036104642f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140193410 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e7c8f72a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140193410

// @f4 0x140193480
// <lambda_ac16a980c6e93d50aa346ee45e5114be>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140193490 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ac16a980_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140193490

// @f4 0x140193550
// <lambda_37513625fb3207750a0e03ad25c18d9c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140193560 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_37513625_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140193560

// @f4 0x140193570
// <lambda_37513625fb3207750a0e03ad25c18d9c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140193580 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_37513625(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140193580

// @f4 0x1401935e0
// <lambda_ab5d7a4dedb79428a4ebd478fdb72280>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401935f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab5d7a4d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401935f0

// @f4 0x140193630
// <lambda_ab5d7a4dedb79428a4ebd478fdb72280>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140193640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab5d7a4d(ManagedObject* const& object)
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
}   // namespace f4m_140193640

// @f4 0x1401936b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<vo   bsresourceentrycache.h:415
namespace f4m_1401936c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
extern ResourceEntry DAT_1436d4100;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x1401936c0
template <>
template <>
ResourceEntry *Cache::Acquire<void(const ResourceEntry &)>(
    const ID &arID, void (&arFunctor)(const ResourceEntry &)) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *old = ppTable[i];
        if (old && old != &DAT_1436d4100)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1401936c0

// @f4 0x140193a40
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<<l   bsresourceentrycache.h:415
namespace f4m_140193a50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_94f3b8e40301ab4a3ff1ae6b97e1f822 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436d4100;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x140193a50
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_94f3b8e40301ab4a3ff1ae6b97e1f822>(
    const ID &arID, const lambda_94f3b8e40301ab4a3ff1ae6b97e1f822 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4100)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_140193a50

// @f4 0x140193e60
// AllocateSufficient<CellGrassData *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_140193e70 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_f(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_140193e70

// @f4 0x1401943f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_140194400 {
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
}   // namespace f4m_140194400

// @f4 0x140194560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,GrassType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_140194570 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140194570

// @f4 0x140194d00
// CellGrassData::CellGrassData
namespace f4m_140194d10 {
// src: PC_PDB_2019 0x140194d10


// Constructor: it builds the shared member at +0x08, clears a pointer-sized member, then constructs
// the array member (element count, then heap allocator).  Neither BSTArrayBase constructor is
// declared in include/BSTArray.h yet, so both are called by placeholder, as that header asks.

void BSFixedString_ctor(void* apThis);   // constructor of the member at +0x08

struct MemberCtor_140194d10
{
	void BSFixedString_ctor();
	void* m_pData;      // +0x00
	MemberCtor_140194d10() { BSFixedString_ctor(); }
};

struct ArrayCountCtor_140194d10
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_140194d10() { BSTArrayHeapAllocator_ctor(); }
};

struct HeapCtor_140194d10
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_140194d10() { BSTArrayBase_ctor(); }
};

struct ArrayPair_140194d10
{
	ArrayCountCtor_140194d10 m_count;   // +0x00
	HeapCtor_140194d10       m_alloc;   // +0x10
};

class C_140194d10
{
public:
	C_140194d10();

	unsigned char m_auPad00[0x08];
	MemberCtor_140194d10 m_m08;        // +0x08
	unsigned long long    m_q10;       // +0x10
	ArrayPair_140194d10   m_arr;       // +0x18
};

C_140194d10::C_140194d10()
	: m_q10(0)
{
}
}   // namespace f4m_140194d10

// @f4 0x140194e40
// BSResource::LooseFileLocation::LooseFileLocation   bsresourceloosefiles.h:41
namespace f4m_140194e50 {
// A resource location that names a loose file on disk: the vtable, a flag,
// the file name string and two trailing fields.  src: RTTI
// (??_7LooseFileLocation@BSResource@@6B@)
struct LooseFileLocation
{
    void* vtable;       // 0x00
    uint8_t flag08;     // 0x08
    uint8_t pad09[7];
    void* name;         // 0x10 (BSFixedString)
    uint32_t flags18;   // 0x18
    uint8_t flag1c;     // 0x1c
};

extern "C" void* DAT_142c5bbd8[];  // src: RTTI - LooseFileLocation vtable

// Constructs a BSFixedString from a character string.
// src: symbol (??0BSFixedString@@QEAA@PEBD@Z)
extern "C" void BSFixedString_ctor_3(void* string, const char* text);

// Builds a loose-file location for the given path.
extern "C" void* BSResource_LooseFileLocation_ctor(LooseFileLocation* self, const char* path)
{
    self->flag08 = 0;
    self->vtable = DAT_142c5bbd8;
    BSFixedString_ctor_3(&self->name, path);
    self->flags18 = 0x10000;
    self->flag1c = 0;
    return self;
}
}   // namespace f4m_140194e50

// @f4 0x140194e80
// `anonymous namespace'::NameContext::NameContext   bgsgrassmanager.cpp:80
namespace f4m_140194e90 {
extern "C" {
    void* BSResource_PrepareName(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* NameContext_ctor(TargetObject* self, void* param2) {
    const char* mesh_path = "meshes\\";
    void* result = BSResource_PrepareName(self, 0x104, (const char*)param2, mesh_path);
    ((TargetObject*)self)->unk_field_33 = result;
    return self;
}
}   // namespace f4m_140194e90

// @f4 0x140194fc0
// TESGrassAreaParam::TESGrassAreaParam
namespace f4m_140194fd0 {
void GrassParam_ctor(void* apThis);

void* TESGrassAreaParam_ctor(void* apThis)
{
	GrassParam_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140194fd0

// @f4 0x140195590
// BGSQueuedGrassModelHandles::~BGSQueuedGrassModelHandles
namespace f4m_1401955a0 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace f4m_1401955a0

// @f4 0x140195660
// BSResource::LooseFileLocation::~LooseFileLocation   bsresourceloosefiles.h:47
namespace f4m_140195670 {
uint64_t BSFixedString_dtor(uint64_t);
extern uint64_t (*DAT_142c5bb78)(uint64_t);

extern unsigned char DAT_142c5bbd8[];
extern unsigned char DAT_142c5bb68[];

uint64_t BSResource_LooseFileLocation_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142c5bbd8);
    BSFixedString_dtor((arg1 + 16));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    if (value3 == 0) {
        return reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    }
    return DAT_142c5bb78(arg1);
}
}   // namespace f4m_140195670

// @f4 0x1401958c0
// BSTIOStream::TIStream<BSIOStreamTraits>::operator>>   bstiostream.h:68
namespace f4m_1401958d0 {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_op_shift_right(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Read(auiArg0 + 8, auiArg1, 1);
	return auiArg0;
}
}   // namespace f4m_1401958d0

// @f4 0x1401958f0
// BSTIOStream::TIStream<BSIOStreamTraits>::operator>>   bstiostream.h:88
namespace f4m_140195900 {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_op_shift_right_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Read(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195900

// @f4 0x140195920
// BSTIOStream::TIStream<BSIOStreamTraits>::operator>>   bstiostream.h:103
namespace f4m_140195930 {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_op_shift_right_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Read(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195930

// @f4 0x140195950
// BSTIOStream::TOStream<BSIOStreamTraits>::operator<<   bstiostream.h:186
namespace f4m_140195960 {
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_op_shift_left(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Write(auiArg0 + 8, auiArg1, 1);
	return auiArg0;
}
}   // namespace f4m_140195960

// @f4 0x140195980
// BSTIOStream::TOStream<BSIOStreamTraits>::operator<<   bstiostream.h:206
namespace f4m_140195990 {
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_op_shift_left_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Write(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195990

// @f4 0x1401959b0
// BSTIOStream::TOStream<BSIOStreamTraits>::operator<<   bstiostream.h:221
namespace f4m_1401959c0 {
void BSIOStreamTraits_Write(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TOStream_op_shift_left_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Write(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_1401959c0

// @f4 0x140195d20
// BGSQueuedGrassModelHandles::`scalar deleting destructor'
namespace f4m_140195d30 {
// src: PC_PDB_2019 0x140195d30
// BGSQueuedGrassModelHandles::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x140195d30
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BGSQueuedGrassModelHandles_scalar_deleting_destructor(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_140195d30

// @f4 0x140195db0
// CellGrassData::`scalar deleting destructor'
namespace f4m_140195dc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void CellGrassData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CellGrassData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    CellGrassData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140195dc0

// @f4 0x140195ec0
// BSResource::Location::`scalar deleting destructor'
namespace f4m_140195ed0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace BSResource
{
    class Location;
}

extern void (*const DAT_142c5bb78)(BSResource::Location* location);

namespace BSResource
{
    class Location
    {
    public:
        virtual ~Location()
        {
            if (mounted)
                DAT_142c5bb78(this);
        }

        bool mounted;
    };
}

BSResource::Location* BSResource_Location_scalar_deleting_destructor(BSResource::Location* location, uint32_t flags)
{
    location->BSResource::Location::~Location();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, location, false);
    }
    return location;
}
}   // namespace f4m_140195ed0

// @f4 0x1401960a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireIfE   bsresourceentrycache.h:296
namespace f4m_1401960b0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4100;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4100);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4100 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1401960b0

// @f4 0x1401962c0
// BSTArray<CellGrassData *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401962d0 {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(CellGrassData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CellGrassDataPtrArray::BSTArray_Add_2(CellGrassData* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CellGrassData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellGrassData**>(data)[index]) CellGrassData*(item);
    }
    return index;
}
}   // namespace f4m_1401962d0

// @f4 0x140196440
// BSTArray<CellGrassData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140196450 {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CellGrassDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellGrassData*));
}
}   // namespace f4m_140196450

// @f4 0x140196580
// BSGeometry::AttachProperty   bsgeometry.h:121
namespace f4m_140196590 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


class BSGeometry;

// src: PDB 1.10.155 (class names and base classes)
class NiProperty : public NiRefObject
{
};

class NiShadeProperty : public NiProperty
{
public:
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
    virtual void unknown068();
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
    virtual void unknown140();
    virtual void unknown148();
    // src: PDB 1.10.155 (virtual function name, vtable slot 42)
    virtual bool SetupGeometry(BSGeometry*);
};

class BSGeometry
{
public:
    void AttachProperty(NiShadeProperty* apProp);

    uint8_t unknown000[0x130];
    NiPointer<NiProperty> spProperties[2];   // src: PDB 1.10.155 (member name and type)
};

// src: PC_PDB_2019 0x140196590 (function name)
// src: PDB 1.10.155 (parameter name)
void BSGeometry::AttachProperty(NiShadeProperty* apProp)
{
    if (apProp != NULL)
    {
        apProp->SetupGeometry(this);
    }
    spProperties[1] = apProp;
}
}   // namespace f4m_140196590

// @f4 0x140196890
// BSTObjectArena<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1401968a0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1401968a0

// @f4 0x140196c10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_140196c20 {
struct LocalString_140196c20
{
    const char* text;
};

struct NiPtr_140196c20
{
    void* p;
};

struct QueryContext_140196c20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPtr_140196c20 data;
    unsigned int userFlags;
};

struct EntryObject_140196c20
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual bool unk78(const LocalString_140196c20* str) = 0;

    uint32_t unk08Data;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* context, const char* name, QueryContext_140196c20* query,
                       EntryObject_140196c20** entry, int* state, bool flag);
void BSResource_RHandleType_op_assign(void* arg4, QueryContext_140196c20* query);
void BSFixedString_ctor(LocalString_140196c20* str);
const char* BSFixedString_QString(LocalString_140196c20* str);
void BSModelDB_DBTraits_Create(EntryObject_140196c20** entry, const char* name, void* arg5,
                   NiPtr_140196c20& first, unsigned int& second);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(QueryContext_140196c20* query);
void BSFixedString_dtor(LocalString_140196c20* str);

uint32_t BSResource_EntryDBBase_DemandEntry(void* context, const char* name, QueryContext_140196c20* query,
                       void* arg4, void* arg5, bool flag)
{
    EntryObject_140196c20* entry = 0;
    int state = 0;

    uint32_t result = BSResource_EntryDBBaseUtil_DemandEntryAction(context, name, query, &entry, &state, flag);
    BSResource_RHandleType_op_assign(arg4, query);

    if (state == 1)
    {
        const char* pName = name;
        LocalString_140196c20 text;
        BSFixedString_ctor(&text);

        if (name == 0 || *name == 0)
        {
            if (entry->unk78(&text))
                pName = BSFixedString_QString(&text);
        }

        BSModelDB_DBTraits_Create(&entry, pName, arg5, query->data, query->userFlags);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(query);
        BSFixedString_dtor(&text);
    }

    if (entry != 0)
        entry->DecRef();

    return result;
}
}   // namespace f4m_140196c20

// @f4 0x140197410
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_140197420 {
// The result of a lookup: the found entry plus the query options it was found with.  src: reasoned name
struct QueryResult {
    void* entry;      // 0x00

    uint8_t flag0 : 1;   // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t rest : 2;

    uint8_t pad[7];
};

// Keeps the global lookup table alive for the duration of the query.  src: reasoned name
struct RefGuard {
    void* value;
    uint8_t pad[8];
};

struct QueryOwner {
    uint8_t unknown00[0x100];
    uint8_t map[0x20];
};

void BSFixedString_ctor(RefGuard* guard);
void BSFixedString_dtor(RefGuard* guard);
void* BSResource_Streamer_PopRequestIfSameOrBetter(void* map, uint32_t id, QueryResult* result);
bool BSResource_EntryDBBase_LoadEntryFromQueue(void* self, void* entry, QueryResult* result, bool flag);

// Looks the id up, feeds every match to the handler until one accepts it, and reports whether the id was found.
// src: reasoned name
bool queryEntries(QueryOwner* self, uint32_t id, bool flag)
{
    QueryResult result;
    QueryResult& query = result;
    memset(&query.entry, 0, sizeof(query.entry));
    query.flag0 = true;
    query.flag1 = false;
    query.flag2 = true;
    query.flag3 = true;
    query.flag4 = false;
    query.flag5 = true;

    RefGuard guard;
    BSFixedString_ctor(&guard);

    void* entry = BSResource_Streamer_PopRequestIfSameOrBetter(self->map, id, &query);
    bool found = entry != 0;
    if (found) {
        if (!BSResource_EntryDBBase_LoadEntryFromQueue(self, entry, &query, flag)) {
            entry = BSResource_Streamer_PopRequestIfSameOrBetter(self->map, id, &query);
            while (entry) {
                if (BSResource_EntryDBBase_LoadEntryFromQueue(self, entry, &query, flag))
                    break;
                entry = BSResource_Streamer_PopRequestIfSameOrBetter(self->map, id, &query);
            }
        }
    }

    BSFixedString_dtor(&guard);
    return found;
}
}   // namespace f4m_140197420

// @f4 0x140197510
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:626
namespace f4m_140197520 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheObject;
struct ObjectHandle { CacheObject* object; };

struct CacheEntry
{
    uint64_t priorityKey;
    CacheEntry* root;
    CacheEntry* left;
    CacheEntry* right;
    CacheEntry* sibling;
    uintptr_t parentAndMark;
    CacheEntry** lookupSlot;
    CacheObject* object;

    CacheEntry* Parent() const
    {
        return reinterpret_cast<CacheEntry*>(parentAndMark & ~uintptr_t(1));
    }

    CacheEntry* Predecessor()
    {
        CacheEntry* child = this;
        CacheEntry* result = 0;
        if (right)
        {
            result = right;
            while (result->left)
                result = result->left;
        }
        else
        {
            for (CacheEntry* parent = Parent(); parent && !result;)
            {
                if (parent->left == child)
                    result = parent;
                else
                {
                    child = parent;
                    parent = parent->Parent();
                }
            }
        }
        return result;
    }
};

struct EntryProperties
{
    uint32_t key;
    uint32_t options;
    uint8_t enabled : 1;
    uint8_t persistent : 1;
    uint8_t requested : 1;
    uint8_t ready : 1;
    uint8_t resident : 1;
    uint8_t retained : 1;
    ObjectHandle attachment;
};

ObjectHandle* BSFixedString_op_assign(ObjectHandle* target, const ObjectHandle* source);

inline void CopyProperties(EntryProperties& target, const EntryProperties& source)
{
    target.key = source.key;
    target.options = source.options;
    target.enabled = source.enabled;
    target.persistent = source.persistent;
    target.requested = source.requested;
    target.ready = source.ready;
    target.resident = source.resident;
    target.retained = source.retained;
    BSFixedString_op_assign(&target.attachment, &source.attachment);
}

struct CacheLock
{
    long state;

    void Acquire()
    {
        unsigned int waits = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (waits < 10000)
            {
                ++waits;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct ObjectCache
{
    CacheEntry* lookup[8192];
    CacheEntry entries[4096];
    unsigned char pendingQueue[0x10200];
    unsigned char freeQueue[0x10200];
    EntryProperties properties[4096];
    CacheLock lock;
    unsigned char treeState[0x8c];
    CacheEntry* firstEntry;
    CacheEntry* vacantSlot;
    uint32_t entryCount;
};

bool BSResource_Streamer_ConsumeToSchedule(ObjectCache* cache, CacheEntry** discarded);
CacheEntry* BSResource_Streamer_PruneHeadProcessed(ObjectCache* cache, CacheEntry** discarded);
void BSTIntrusiveRBTree_Remove(CacheEntry* entry);
void BSResource_Streamer_ReleaseRequestList(ObjectCache* cache, CacheEntry** discarded);

struct CacheLockScope
{
    CacheLock* lock;

    void Enter(CacheLock* target)
    {
        lock = target;
        lock->Acquire();
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

CacheObject* BSResource_Streamer_PopRequestIfSameOrBetter(ObjectCache* cache, uint32_t cutoff, EntryProperties* properties)
{
    CacheObject* object = 0;
    CacheEntry* discarded = 0;
    BSResource_Streamer_ConsumeToSchedule(cache, &discarded);
    CacheLock* lock = &cache->lock;
    do
    {
        lock->Acquire();
        CacheEntry* entry = BSResource_Streamer_PruneHeadProcessed(cache, &discarded);
        if (entry && uint32_t(entry->priorityKey >> 32) <= cutoff)
        {
            object = entry->object;
            uint32_t index = uint32_t(entry - cache->entries);
            CopyProperties(*properties, cache->properties[index]);
            entry->object = 0;
            if (entry == cache->firstEntry)
                cache->firstEntry = entry->Predecessor();
            BSTIntrusiveRBTree_Remove(entry);
            *entry->lookupSlot = (&cache->vacantSlot)[0];
            CacheEntry* previous = discarded;
            entry->lookupSlot = 0;
            --cache->entryCount;
            discarded = entry;
            entry->right = previous;
        }
        if (lock)
            lock->Release();
    } while (!object && BSResource_Streamer_ConsumeToSchedule(cache, &discarded));
    BSResource_Streamer_ReleaseRequestList(cache, &discarded);
    return object;
}
}   // namespace f4m_140197520

// @f4 0x140197770
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:273
namespace f4m_140197780 {
struct TrackedTreeObj_140197780 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_140197780 {
    uint64_t fields0[2];
    TaggedRBNode_140197780* left;
    TaggedRBNode_140197780* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_140197780* obj;

    TaggedRBNode_140197780* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140197780*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_140197780 {
    uint8_t headerData[0x88490];
    TaggedRBNode_140197780* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_140197780* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_140197780* PruneExpiredTreeNodes_140197780(RBTreeOwner_140197780* owner, TaggedRBNode_140197780** freeList) {
    TaggedRBNode_140197780* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_140197780* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_140197780* child = cur;
        TaggedRBNode_140197780* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_140197780* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_140197780

// @f4 0x140198010
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::RemoveTomb   bsresourceentrycache.h:881
namespace f4m_140198020 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4100;

struct _140198020_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140198020 {
    uint64_t f00;
    _140198020_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140198020_Page {
    _140198020_Entry* items[128];
    _140198020_Page* next;
};

struct _140198020_Iter {
    _140198020_Entry** cur;
    _140198020_Page* page;

    _140198020_Iter(_140198020_Entry** c, _140198020_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140198020_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140198020_Alloc {
    uint64_t unk00;
    _140198020_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _140198020_ChunkQueue {
    _140198020_Alloc alloc;
    _140198020_Page* head;
    _140198020_Page** tailNext;
    _140198020_Page* tail;
    _140198020_Page* freeList;
    _140198020_Entry** tailEnd;
    _140198020_Entry** headPtr;
    uint32_t count;

    _140198020_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140198020_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _140198020_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140198020_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140198020_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_140198020_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140198020_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140198020_Entry** EndPtr() const {
        _140198020_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140198020_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140198020_Iter(EndPtr(), NULL)
            : _140198020_Iter(head ? headPtr : NULL, head);
    }

    _140198020_Iter End() const {
        return _140198020_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140198020::RehashClearTombstones() {
    if (count != 0) {
        _140198020_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140198020_Entry* const* slot = &buckets[i];
            _140198020_Entry* e = *slot;
            if (e && e != (_140198020_Entry*)&DAT_1436d4100) {
                _140198020_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140198020_Iter it = queue.Begin();
        _140198020_Iter end = queue.End();
        while (it != end) {
            _140198020_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140198020_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140198020

// @f4 0x140198650
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_140198660 {
// A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
struct EntryKey
{
    uint32_t id;
    uint32_t group;
    uint32_t variant;

    uint64_t GroupAndId() const
    {
        return (static_cast<uint64_t>(group) << 32) | id;
    }

    bool operator==(const EntryKey& other) const
    {
        return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
    }
};

// An open-addressed table of EntryKey: the bucket array, its power-of-two capacity and an entry count.
// An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
struct EntryTable
{
    uint64_t entryCount;
    EntryKey** buckets;
    uint32_t capacity;

    EntryKey** BSResource_REntryCache_Search(const EntryKey& key, const EntryKey* deleted);
};

// Probes the table for key and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
EntryKey** EntryTable::BSResource_REntryCache_Search(const EntryKey& key, const EntryKey* deleted)
{
    uint32_t remaining = capacity;
    const uint32_t hash = key.id;
    const uint32_t mask = remaining - 1;
    EntryKey** result = 0;
    uint32_t index = hash & mask;
    do
    {
        EntryKey* entry = buckets[index];
        if (!entry)
        {
            // Empty bucket: a usable insertion point, and the search stops here.
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == deleted)
        {
            // Tombstone: remember it as an insertion point but keep looking for the key itself.
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == key)
        {
            // The key is already stored here.
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace f4m_140198660

// @f4 0x140198710
// BSTArray<CellGrassData *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140198720 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140198720

// @f4 0x140198970
// BSLightingShaderProperty::SetDiffuseTexture   bslightingshaderproperty.h:319
namespace f4m_140198980 {
struct RefObject_140198980 {
    virtual void unk00();
    virtual void unk08() = 0;

    uint64_t field08;
    long refCount;
};

struct HolderSlot_140198980 {
    uint64_t unk00[9];
    RefObject_140198980* current;
};

struct RefHolder_140198980 {
    uint64_t unk00[11];
    HolderSlot_140198980* slot;
};

void BSLightingShaderProperty_SetDiffuseTexture(RefHolder_140198980* holder, RefObject_140198980* object)
{
    HolderSlot_140198980* slot = holder->slot;
    RefObject_140198980* previous = slot->current;

    if (previous != object) {
        if (object != 0)
            _InterlockedIncrement((long*)&object->field08);

        slot->current = object;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_140198980

// @f4 0x1401989a0
// BSLightingShaderProperty::SetEmitColor   bslightingshaderproperty.h:576
namespace f4m_1401989b0 {
// An object with a position pointer at +0xb8.  src: reasoned name
struct Object {
    char unknown000[0xb8];
    NiPoint3* position;

    void BSLightingShaderProperty_SetEmitColor(const NiPoint3* value);
};

// Copies the value into the position.
void Object::BSLightingShaderProperty_SetEmitColor(const NiPoint3* value)
{
    *position = *value;
}
}   // namespace f4m_1401989b0

// @f4 0x140198a90
// BSMultiStreamInstanceTriShape::ShowGroup   bsmultistreaminstancetrishape.h:145
namespace f4m_140198aa0 {
void BSMultiStreamInstanceTriShape_ShowGroup(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
    if (!(value2 == 0)) {
        *reinterpret_cast<uint8_t*>(value2 + 0x51) = static_cast<uint8_t>(static_cast<uint8_t>(arg3) == 0);
    }
}
}   // namespace f4m_140198aa0

// @f4 0x1429ae300
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ae310 {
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
}   // namespace f4m_1429ae310

// @f4 0x1429ae330
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ae340 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ae340

// @f4 0x1429ae350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ae360 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ae360

// @f4 0x1429ae360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ae370 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ae370

// @f4 0x1429ae370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ae380 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ae380

// @f4 0x1429ae380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ae390 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ae390

// @f4 0x1429ae390
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ae3a0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429ae3a0

// @f4 0x1429ae3a0
// `anonymous namespace'::`dynamic initializer for 'CellGrassDir''   bgsgrassmanager.cpp:90
namespace f4m_1429ae3b0 {
// src: reasoned name

extern unsigned char CellGrassDir_f[];
void* BSResource_ID_ctor(void*, void*);

void* init_CellGrassDir()
{
    return BSResource_ID_ctor(CellGrassDir_f, "meshes\\landscape\\cellgrass\\");
}
}   // namespace f4m_1429ae3b0

// @f4 0x1429ae3c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ae3d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ae3d0

// @f4 0x1429ae770
// `dynamic initializer for 'fGrassStartFadeDistance''   bgsgrassmanager.cpp:51
namespace f4m_1429ae780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DAT_1436d8b38;
extern float DAT_1436d8b68;
extern unsigned char fGrassStartFadeDistance_f[];
void SettingT_InitCollection(float);
void atexit_f(void (*)());
void destroy_fGrassStartFadeDistance();

void init_fGrassStartFadeDistance()
{
    DAT_1436d8b68 = DAT_1436d8b38;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection(DAT_1436d8b38);
    SettingT_pCollection->vf1(fGrassStartFadeDistance_f);
    etMemContextS = value;
    atexit_f(destroy_fGrassStartFadeDistance);
}
}   // namespace f4m_1429ae780

// @f4 0x142b58f00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b58f10 {
class BSHandleRefObject142b58f10 {
public:
    virtual ~BSHandleRefObject142b58f10();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58f10 {
    BSHandleRefObject142b58f10* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58f10 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58f10()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58f10* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58f10* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58f10

// @f4 0x142b58f70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b58f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b58f80

// @f4 0x142b58f80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b58f90

// @f4 0x142b58f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b58fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b58fa0

// @f4 0x142b58fa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b58fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b58fb0

// @f4 0x142b58fb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b58fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b58fc0

// @f4 0x142b59100
// ``anonymous namespace'::BGSGrassManagerDemandGrassModel'::`2'::`dynamic atexit destructor for 'cellGrassArgs''
namespace f4m_142b59110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BGSGrassManagerDemandGrassModel_2_destroy_cellGrassArgs()
{
}
}   // namespace f4m_142b59110
