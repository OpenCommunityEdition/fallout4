#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140cff480
// BGSNumericIDIndex::GetNumericID   bgssaveloadstructs.cpp:49
namespace f4m_140cff490 {
class ColorTable;
extern uint8_t* pSaveLoadGame;
uint32_t BGSSaveLoadFormIDMap_GetFormID(void* table);

// Decodes a packed colour: bits 22-23 mark a literal (bit 22 keeps the alpha clear); otherwise uses the default colour.
uint32_t BGSNumericIDIndex_GetNumericID(const uint8_t* color) {
    uint32_t value = (color[1] << 8) + (color[0] << 16) + color[2];
    if (value & 0xc00000) {
        return ((value & 0x400000) ? 0 : 0xff000000) | (value & 0xff3fffff);
    }
    return BGSSaveLoadFormIDMap_GetFormID(pSaveLoadGame + 0x2b8);
}
}   // namespace f4m_140cff490

// @f4 0x140cff4d0
// BGSNumericIDIndex::SetNumericID   bgssaveloadstructs.cpp:65
namespace f4m_140cff4e0 {
struct GlobalObject
{
    uint8_t unknown000[0x2b8];
    uint32_t unknown2b8;
};

extern "C" GlobalObject* pSaveLoadGame;

extern "C" uint32_t BGSSaveLoadFormIDMap_AddFormID(uint32_t* state);

uint32_t BGSNumericIDIndex_SetNumericID(uint8_t* output, uint32_t value)
{
    uint32_t highByte = value >> 24;
    uint32_t result;
    if (value == 0 || (highByte != 0 && highByte != 0xff))
        result = BGSSaveLoadFormIDMap_AddFormID(&pSaveLoadGame->unknown2b8);
    else
        result = (highByte == 0 ? 0x400000 : 0x800000) | value;
    output[2] = (uint8_t)result;
    output[0] = (uint8_t)(result >> 16);
    output[1] = (uint8_t)(result >> 8);
    return result;
}
}   // namespace f4m_140cff4e0

// @f4 0x140cff540
// BGSSaveLoadFormInfo::GetFormType   bgssaveloadstructs.cpp:156
namespace f4m_140cff550 {
extern char cSaveGameFormTypes[];
extern uint32_t iSaveGameFormTypeCount;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFormInfo_GetFormType(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
    uint8_t value2 = value1 & 0x3f;
    uint32_t value3 = iSaveGameFormTypeCount;
    if (value2 < value3) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((cSaveGameFormTypes + value2 * 4));
        return value4;
    }
    return 0;
}
}   // namespace f4m_140cff550

// @f4 0x140cff570
// BGSSaveLoadFormInfo::SetFormType   bgssaveloadstructs.cpp:164
namespace f4m_140cff580 {
extern "C" {
extern unsigned char DAT_140000000[];
extern uint32_t iSaveGameFormTypeCount;
extern char DAT_142c4bb83[];
extern unsigned char DAT_142d38770[];
void SaveGameWarning(void* object, int32_t index, const char* text);
}

void BGSSaveLoadFormInfo_SetFormType(uint8_t* object, int32_t index)
{
    uint8_t value = DAT_140000000[0x5a736e0 + (uint64_t)index];
    if (value >= iSaveGameFormTypeCount)
    {
        const char* text;
        if (index < 0x9f)
        {
            text = *(const char**)&DAT_140000000[0x36d67d8 + (uint64_t)index * 24];
        }
        else
        {
            text = DAT_142c4bb83;
        }
        SaveGameWarning(DAT_142d38770, index, text);
    }
    *object &= 0xc0;
    *object |= value;
}
}   // namespace f4m_140cff580

// @f4 0x140cff5e0
// BGSSaveLoadFormInfo::InitSaveGameFormTypes   bgssaveloadstructs.cpp:140
namespace f4m_140cff5f0 {
class BGSSaveLoadFormInfo {
public:
    static void InitSaveGameFormTypes();
};

enum ENUM_FORM_ID : int;

enum { kFormTypeCount = 159, kSaveFormTypeCount = 50, kUnsupportedFormType = 0xFF };

extern const ENUM_FORM_ID cSaveGameFormTypes[kSaveFormTypeCount];  // Compact save index to form type.
extern uint8_t cSaveGameFormTypeArray[kFormTypeCount];                 // Form type to compact save index.
extern unsigned int iSaveGameFormTypeCount;                           // Number of supported save form types.

// src: PC_PDB_2019 0x140cff5f0
void BGSSaveLoadFormInfo::InitSaveGameFormTypes()
{
    memset(cSaveGameFormTypeArray, kUnsupportedFormType, sizeof(cSaveGameFormTypeArray));
    iSaveGameFormTypeCount = kSaveFormTypeCount;
    for (uint8_t index = 0; index < iSaveGameFormTypeCount; ++index)
        cSaveGameFormTypeArray[cSaveGameFormTypes[index]] = index;
}
}   // namespace f4m_140cff5f0

// @f4 0x140cff630
// BGSSaveLoadUtilities::CompressBuffer   bgssaveloadstructs.cpp:208
namespace f4m_140cff640 {
// src: PC_PDB_2019 0x140cff640
class ScrapHeap {
public:
    void* Allocate(unsigned long long size, unsigned long long alignment);
    void Deallocate(void* block);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct internal_state;
struct z_stream {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned int total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned int total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned int adler;
    unsigned int reserved;
};

extern "C" int deflate(z_stream* strm, int flush);
extern "C" int deflateEnd(z_stream* strm);
int deflateInit(z_stream* strm, int level, const char* version, int size);
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZAllocator {
    void* memory;
    unsigned long long size;
};

class BGSSaveLoadUtilities {
public:
    static unsigned int CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize);
};

unsigned int BGSSaveLoadUtilities::CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize)
{
    unsigned int result = 0;
    if (auiInputBufferSize >= 0x20) {
        unsigned int cap = auiInputBufferSize - 1;
        if (auiOutputBufferSize < cap) {
            cap = auiOutputBufferSize;
        }
        ZAllocator allocator;
        allocator.memory = GetMemoryManager().GetThreadScrapHeap()->Allocate(0x41720, 8);
        allocator.size = 0x41720;
        z_stream zstream;
        zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
        zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
        zstream.opaque = &allocator;
        zstream.state = 0;
        if (deflateInit(&zstream, -1, "1.2.7", 0x58) == 0) {
            zstream.avail_in = auiInputBufferSize;
            zstream.next_in = (unsigned char*)apInputBuffer;
            zstream.avail_out = cap;
            zstream.next_out = (unsigned char*)apOutputBuffer;
            if (deflate(&zstream, 4) == 1) {
                result = cap - zstream.avail_out;
            }
        }
        deflateEnd(&zstream);
        GetMemoryManager().GetThreadScrapHeap()->Deallocate(allocator.memory);
    }
    return result;
}
}   // namespace f4m_140cff640

// @f4 0x140cff790
// BGSSaveLoadUtilities::DecompressBuffer   bgssaveloadstructs.cpp:253
namespace f4m_140cff7a0 {
struct internal_state;

struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" {
    int inflateInit_(z_stream_s*, const char*, int);
    int inflate(z_stream_s*, int);
    int inflateEnd(z_stream_s*);
    void* ScrapHeap_Allocate(void*, uint64_t, uint64_t);
    void ScrapHeap_Deallocate(void*, void*);
}

void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZLibAllocator {
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    ZLibAllocator(unsigned int size) {
        pBuffer = (char*)ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), size, 8);
        uiSize = size;
        uiPosition = 0;
    }

    ~ZLibAllocator() {
        ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), pBuffer);
    }
};

bool BGSSaveLoadUtilities_DecompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize, bool abPartial)
{
    ZLibAllocator allocator(0x9be8);
    z_stream_s zstream;
    zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
    zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
    zstream.opaque = &allocator;
    zstream.state = 0;

    int result = inflateInit_(&zstream, "1.2.7", sizeof(zstream));
    if (result == 0) {
        zstream.avail_in = auiInputBufferSize;
        zstream.next_in = (unsigned char*)apInputBuffer;
        zstream.avail_out = auiOutputBufferSize;
        zstream.next_out = (unsigned char*)apOutputBuffer;
        result = inflate(&zstream, abPartial ? 2 : 4);
    }
    inflateEnd(&zstream);
    return result >= 0;
}
}   // namespace f4m_140cff7a0

// @f4 0x140cff8f0
// SavedFormData::GetFormName   bgssaveloadstructs.cpp:291
namespace f4m_140cff900 {
// SavedFormData::GetFormName: copies a display name for the saved form into a buffer, falling back to the editor ID,
// and marks forms that are not loaded.

class TESObjectREFR;

// src: RTTI (class key)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (class key)
class TESForm : public BaseFormComponent {
public:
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
    virtual TESObjectREFR* AsReference();  // src: reasoned name
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;  // src: modding community

    uint64_t unk08;
    uint32_t formFlags;  // 10  src: modding community
    uint32_t formID;     // 14  src: modding community
    uint16_t unk18;
    uint8_t formType;    // 1A  src: modding community
};

// src: modding community (form type values)
enum ENUM_FORM_ID {
    kFormType_INFO = 0x4F  // src: modding community
};

// src: RTTI (class key)
class TESFullName : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140052980
    virtual const char* GetFullName() const;

    // src: PC_PDB_2019 0x1401599b0
    static const char* GetFullName(const TESForm* apForm);

    uint64_t unk08;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x14040bc60
    const char* GetBaseFullName() const;
};

// src: RTTI (class key)
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint64_t unk20;
};

// src: RTTI (class key)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
};

// src: RTTI (class key)
class TESTopic : public TESForm, public TESFullName {
public:
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;  // 40  src: modding community
};

// src: RTTI (class key)
class TESTopicInfo : public TESForm {
public:
    TESTopic* parentTopic;  // 20  src: modding community
};

// src: PC_PDB_2019 (class key)
struct SavedFormData {
    // src: PC_PDB_2019 0x140cff900
    void GetFormName(char* apBuffer, uint32_t auiBufferSize);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESForm* form;  // 18  src: reasoned name
    uint8_t unk20;
    bool unloaded;  // 21  src: reasoned name
};

// src: PC_PDB_2019 0x140cff900
void SavedFormData::GetFormName(char* apBuffer, uint32_t auiBufferSize)
{
    if (!form) {
        strcpy_s(apBuffer, auiBufferSize, "UNLOADED");
        return;
    }
    TESObjectREFR* ref = form->AsReference();
    strcpy_s(apBuffer, auiBufferSize,
             ref && ref->GetBaseFullName() ? ref->GetBaseFullName() : TESFullName::GetFullName(form));
    if (!strlen(apBuffer)) {
        strcpy_s(apBuffer, auiBufferSize, form->GetFormEditorID());
    }
    if (!strlen(apBuffer) && form->formType == kFormType_INFO) {
        strcpy_s(apBuffer, auiBufferSize, static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest->GetFormEditorID());
    }
    if (unloaded) {
        char name[260] = "UNLOADED - ";
        strcat_s(name, sizeof(name), apBuffer);
        strcpy_s(apBuffer, auiBufferSize, name);
    }
}
}   // namespace f4m_140cff900

// @f4 0x140cffa50
// BGSSaveLoadStatsMap::BGSSaveLoadStatsMap   bgssaveloadstructs.cpp:368
namespace f4m_140cffa60 {
extern "C" void* NiMalloc(uint64_t size);
extern "C" void* memset_f(void* dest, int value, uint64_t count);
extern "C" void* DAT_142d386b8;
extern "C" void* DAT_142d38738;

struct Cls_140cffa60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls_140cffa60* BGSSaveLoadStatsMap_ctor(Cls_140cffa60* self, uint32_t flags)
{
    void* vtbl1 = &DAT_142d386b8;
    void* vtbl2 = &DAT_142d38738;
    self->vtable = vtbl1;
    self->unk08 = 0x25;
    self->unk18 = 0;
    void* mem = NiMalloc(0x128);
    uint64_t size = static_cast<uint64_t>(self->unk08) << 3;
    self->unk10 = mem;
    memset_f(mem, 0, size);
    self->vtable = vtbl2;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = flags;
    return self;
}
}   // namespace f4m_140cffa60

// @f4 0x140cffad0
// BGSSaveLoadStatsMap::~BGSSaveLoadStatsMap   bgssaveloadstructs.cpp:373
namespace f4m_140cffae0 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}void NiFree_f(void*);extern void* DAT_142d38738[];extern void* DAT_142d386f8[];extern void* DAT_142d386b8[];struct List{void* data;List* next;void FreeData(){for(List* p=this;p;p=p->next)Free(p->data);}void BSSimpleList_dtor();};struct Item{Item* next;unsigned key;List* value;};struct Owned{virtual ~Owned();};struct Map;struct MapVtable{void* slot0;unsigned (*Hash)(const Map*,unsigned);};struct Map{MapVtable* vtable;unsigned count,field0c;Item** buckets;void* field18;List list;Owned* owned;Item* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(Item*& pos,unsigned& key,List*& value)const{Item* item=pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=vtable->Hash(this,item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll();void BGSSaveLoadStatsMap_dtor();};void Map::BGSSaveLoadStatsMap_dtor(){vtable=(MapVtable*)DAT_142d38738;delete owned;Item* pos=First();while(pos){unsigned key;List* value;Next(pos,key,value);if(value)value->FreeData();}list.FreeData();list.BSSimpleList_dtor();vtable=(MapVtable*)DAT_142d386f8;NiTMapBase_RemoveAll();vtable=(MapVtable*)DAT_142d386b8;NiTMapBase_RemoveAll();NiFree_f(buckets);}
}   // namespace f4m_140cffae0

// @f4 0x140cffc60
// BGSSaveLoadStatsMap::OutputSaveLoadStats   bgssaveloadstructs.cpp:411
namespace f4m_140cffc70 {
struct Map_140cffc70;
struct StatsObject_140cffc70;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void* DAT_142d386b8;
extern "C" void* DAT_142d38738;
extern "C" const char DAT_142c9e8d4[];
extern "C" const char DAT_142d387cc[];

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void* NiMalloc(size_t size);
extern "C" void* memset_f(void* destination, int value, size_t count);
extern "C" StatsObject_140cffc70* BSFile_ctor(void* memory, const char* path, uint32_t mode, uint32_t flags, bool flag);
extern "C" void BGSSaveLoadStatsMap_BuildStatsMap(Map_140cffc70* map);
extern "C" void BGSSaveLoadStatsMap_OutputStats(Map_140cffc70* map);
extern "C" void BGSSaveLoadStatsMap_dtor(Map_140cffc70* map);

extern "C" int (*imp_strcpy_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_strcat_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_access)(const char* path, int mode);
extern "C" int (*imp_DeleteFileA)(const char* path);
extern "C" void* (*imp_ShellExecuteA)(void* hwnd, const char* verb, const char* file, const char* parameters, const char* directory, int showCmd);

struct Map_140cffc70
{
    void* vtable;                     
    uint32_t bucketCount;             
    uint32_t unk0c;                   
    void* buckets;                    
    uint32_t count;                   
    uint32_t unk1c;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    StatsObject_140cffc70* stats;     
    uint32_t arg2;                    
    uint32_t unk3c;                   
};

struct StatsObject_140cffc70
{
    virtual void unk00(uint32_t flags) = 0;
};

// src: PC_PDB_2019 0x140cffc70
void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char* filename, uint32_t arg2)
{
    Map_140cffc70 map;
    char path[0x104];

    map.bucketCount = 0x25;
    map.vtable = &DAT_142d386b8;
    map.count = 0;
    map.buckets = NiMalloc(0x128);
    memset_f(map.buckets, 0, (size_t)map.bucketCount << 3);

    map.vtable = &DAT_142d38738;
    map.unk20 = 0;
    map.unk28 = 0;
    map.stats = 0;
    map.arg2 = arg2;

    imp_strcpy_s(path, 0x104, filename);
    imp_strcat_s(path, 0x104, DAT_142c9e8d4);

    if (imp_access(path, 0) != -1)
        imp_DeleteFileA(path);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1b0, 0, false);
    StatsObject_140cffc70* stats = 0;
    if (memory)
    {
        stats = BSFile_ctor(memory, path, 1, 0x2800, false);
    }
    else
    {
        stats = 0;
    }
    map.stats = stats;

    BGSSaveLoadStatsMap_BuildStatsMap(&map);
    BGSSaveLoadStatsMap_OutputStats(&map);

    StatsObject_140cffc70* released = map.stats;
    if (released)
        released->unk00(1);

    map.stats = 0;
    imp_ShellExecuteA(0, DAT_142d387cc, path, 0, 0, 5);
    BGSSaveLoadStatsMap_dtor(&map);
}
}   // namespace f4m_140cffc70

// @f4 0x140cffe20
// BGSSaveLoadStatsMap::AddForm   bgssaveloadstructs.cpp:840
namespace f4m_140cffe30 {
struct TESForm;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

static inline void *allocateRecord(size_t bytes) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}

template <class T> struct PackedField {
  unsigned char storage[sizeof(T)];
  operator T() const {
    T value;
    memcpy(&value, storage, sizeof(T));
    return value;
  }
  PackedField &operator=(T value) {
    memcpy(storage, &value, sizeof(T));
    return *this;
  }
};
struct ChangeFlags {
  unsigned bits;
  operator unsigned() const { return bits; }
};
struct SavedFormData {
  PackedField<unsigned> id, changeFlags, length, source, offset, extra;
  PackedField<TESForm *> data;
  unsigned char version, flags;
  SavedFormData() { changeFlags = 0; }
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
  // Compare the combined size of the three saved-data sections.
  int compare(const SavedFormData &other) const {
    unsigned lhs = length + offset + extra,
             rhs = other.length + other.offset + other.extra;
    return lhs > rhs ? -1 : lhs < rhs ? 1 : 0;
  }
};

static_assert(sizeof(SavedFormData) == 34, "Unexpected saved record layout");
struct SavedFormList {
  SavedFormData *item;
  SavedFormList *next;
  SavedFormList(SavedFormData *item = 0) : item(item), next(0) {}
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
};
struct SavedFormMap;
extern void NiTMapBase_SetAt(SavedFormMap *, unsigned, SavedFormList *);
struct SavedFormMap {
  struct Entry {
    Entry *next;
    unsigned formType;
    SavedFormList *value;
  };
  virtual ~SavedFormMap();
  virtual unsigned bucket(unsigned) const;
  virtual bool equal(unsigned, unsigned) const;
  unsigned bucketCount;
  Entry **buckets;
  void BGSSaveLoadStatsMap_AddForm(unsigned id, struct TESForm *data, unsigned formType,
                     ChangeFlags changes, unsigned length, unsigned source,
                     unsigned offset, unsigned extra, unsigned char version,
                     unsigned char flags);
};

void SavedFormMap::BGSSaveLoadStatsMap_AddForm(unsigned id, struct TESForm *data,
                                 unsigned formType, ChangeFlags changes,
                                 unsigned length, unsigned source,
                                 unsigned offset, unsigned extra,
                                 unsigned char version, unsigned char flags) {
  SavedFormData *record = new SavedFormData;
  record->id = id;
  record->data = data;
  record->changeFlags = changes;
  record->length = length;
  record->source = source;
  record->offset = offset;
  record->extra = extra;
  record->version = version;
  record->flags = flags;

  Entry *entry = buckets[bucket(formType)];
  while (entry && !equal(formType, entry->formType))
    entry = entry->next;
  SavedFormList *list;
  if (entry)
    list = entry->value;
  else {
    list = new SavedFormList;
    NiTMapBase_SetAt(this, formType, list);
  }
  SavedFormList *node = list;
  SavedFormList *prev = 0;
  bool inserted = false;
  for (; node && !inserted; prev = node, node = node->next) {
    if (!node->item) {
      node->item = record;
      inserted = true;
    } else if (record->compare(*node->item) > 0) {
      if (!node->next) {
        node->next = new SavedFormList(record);
        inserted = true;
      }
    } else {
      if (!prev) {
        if (list->item) {
          SavedFormList *old = new SavedFormList(list->item);
          old->next = list->next;
          list->next = old;
        }
        list->item = record;
      } else {
        prev->next = new SavedFormList(record);
        prev->next->next = node;
      }
      inserted = true;
    }
  }
}
}   // namespace f4m_140cffe30

// @f4 0x140d01f00
// BGSSaveLoadStatsMap::WriteFile   bgssaveloadstructs.cpp:921
namespace f4m_140d01f10 {
struct Stream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(const char* source, uint32_t length);
    uint64_t total;
};

struct Owner
{
    uint8_t unknown000[0x30];
    Stream* stream;
};

void BGSSaveLoadStatsMap_WriteFile(Owner* object, const char* source)
{
    Stream* stream = object->stream;
    if (stream == NULL)
        return;
    size_t length = strlen(source);
    uint64_t written = stream->unknown030(source, (uint32_t)length);
    stream->total += written;
}
}   // namespace f4m_140d01f10

// @f4 0x140d01f40
// BGSSaveLoadStatsMap::AddMiscSaveStat   bgssaveloadstructs.cpp:937
namespace f4m_140d01f50 {
struct Heap {};
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(Heap*, unsigned*);
void* MemoryManager_Allocate(Heap*, size_t, unsigned, bool);

static inline void* allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct FileEntry {
    char path[260];
    unsigned first, second;
    unsigned total() const { return first + second; }
    static int compare(const FileEntry& a, const FileEntry& b) {
        const unsigned left = a.total();
        const unsigned right = b.total();
        if (left > right)
            return -1;
        return left < right;
    }
};

struct EntryNode {
    FileEntry* entry;
    EntryNode* next;
    static void* operator new(size_t size) { return allocate(size); }
    explicit EntryNode(FileEntry* value) : entry(value), next(0) {}
};

struct FileList {
    char header[32];
    EntryNode head;
};

void BGSSaveLoadStatsMap_AddMiscSaveStat(FileList* list, const char* name, unsigned first, unsigned second) {
    FileEntry* entry = static_cast<FileEntry*>(allocate(sizeof(FileEntry)));
    strcpy_s(entry->path, sizeof(entry->path), name);
    entry->first = first;
    entry->second = second;
    EntryNode* firstNode = &list->head;
    bool inserted = false;
    EntryNode* node = firstNode;
    EntryNode* previous = 0;
    for (; node && !inserted; previous = node, node = node->next) {
        if (!node->entry) {
            node->entry = entry;
            inserted = true;
        } else if (FileEntry::compare(*entry, *node->entry) > 0) {
            if (!node->next) {
                node->next = new EntryNode(entry);
                inserted = true;
            }
        } else {
            if (!previous) {
                EntryNode& head = *firstNode;
                if (head.entry) {
                    EntryNode* copy = new EntryNode(head.entry);
                    copy->next = head.next;
                    head.next = copy;
                }
                head.entry = entry;
            } else {
                previous->next = new EntryNode(entry);
                previous->next->next = node;
            }
            inserted = true;
        }
    }
}
}   // namespace f4m_140d01f50

// @f4 0x140d024b0
// ArrayPartitionRecursive<BGSChangeFlagStats,ArrayQuickSortFunctor<BGSChangeFlagStats>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140d024c0 {
struct BGSChangeFlagStats {
    unsigned changeFlag;
    unsigned count;
    unsigned size;
};

template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.size > item.size;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d024c0
unsigned ArrayPartitionRecursive(BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSChangeFlagStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const BGSChangeFlagStats& pivot = arArray[aiLowIndex];
    BGSChangeFlagStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_140d024c0

// @f4 0x140d025a0
// ArrayPartitionRecursive<BGSSaveLoadBaseObjectStats,ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_140d025b0 {
struct BGSSaveLoadBaseObjectStats {
    unsigned statsBeforeSortKey[3];
    unsigned sortKey;
    unsigned remainingStats[2];
};

class ScrapHeap;
template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.sortKey > item.sortKey;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned char* QBuffer() { return static_cast<unsigned char*>(this->data); }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(QBuffer())[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d025b0
unsigned ArrayPartitionRecursive(BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(BGSSaveLoadBaseObjectStats);
    const BGSSaveLoadBaseObjectStats& pivot = arArray[aiLowIndex];
    BGSSaveLoadBaseObjectStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    unsigned char* storage = arArray.QBuffer();
    BSTArrayInternal_SwapElements(storage + firstOffset, reinterpret_cast<BGSSaveLoadBaseObjectStats*>(storage) + last, &temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_140d025b0

// @f4 0x140d038e0
// BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::GatherUnloadedFormsFunctor
namespace f4m_140d038f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140d038f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140d038f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140d038f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140d038f0* BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor(InitObject_140d038f0* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140d038f0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d038f0

// @f4 0x140d03a00
// BGSSaveLoadUtilities::ZLibDeflateAllocator::ZLibDeflateAllocator   bgssaveloadstructs.cpp:197
namespace f4m_140d03a10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d03a10 {
    void* data;
    uint64_t count;
};

extern "C" Cls_140d03a10* BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor(Cls_140d03a10* self)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* alloc = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* mem = ScrapHeap_Allocate(alloc, 0x41720, 8);
    self->count = 0x41720;
    self->data = mem;
    return self;
}
}   // namespace f4m_140d03a10

// @f4 0x140d03a60
// BGSSaveLoadUtilities::ZLibInflateAllocator::ZLibInflateAllocator   bgssaveloadstructs.cpp:198
namespace f4m_140d03a70 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d03a70 {
    void* data;
    uint64_t count;
};

extern "C" Cls_140d03a70* BGSSaveLoadUtilities_ZLibInflateAllocator_ctor(Cls_140d03a70* self)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, 0x9be8, 8);
    self->count = 0x9be8;
    self->data = result;
    return self;
}
}   // namespace f4m_140d03a70

// @f4 0x140d03ac0
// BSScrapArray<BGSSaveLoadBaseObjectStats>::~BSScrapArray<BGSSaveLoadBaseObjectStats>
namespace f4m_140d03ad0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d03ad0

// @f4 0x140d03f50
// BGSSaveLoadUtilities::ZLibDeflateAllocator::~ZLibDeflateAllocator
namespace f4m_140d03f60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140d03f60

// @f4 0x140d03fa0
// BGSSaveLoadUtilities::ZLibInflateAllocator::~ZLibInflateAllocator
namespace f4m_140d03fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibInflateAllocator_dtor(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140d03fb0

// @f4 0x140d04100
// BGSSaveLoadGameUtil::BuildStatsFunctor::operator()   bgssaveloadstructs.cpp:442
namespace f4m_140d04110 {
class TESForm {
public:
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad[0x1A];
	uint8_t cFormType;
};

class BGSChangeFlags {
public:
	uint32_t uiFlags;
};

class BGSSaveFormBuffer {
public:
	uint32_t GetOverhead();
	uint8_t pad[0x14];
	uint32_t uiUncompressedSize;
	uint8_t pad2[0x20 - 0x18];
	uint8_t ucVersion;
};

class BGSUnloadedFormBuffer {
public:
	uint32_t GetOverhead() const;
	uint32_t GetDataSize() const;
	uint32_t GetUncompressedSize() const;
	const uint8_t* pData;
};

class BGSFormChanges {
public:
	BGSChangeFlags iChangeFlags;
	BGSUnloadedFormBuffer UnloadedFormBuffer;
};

enum ENUM_FORM_ID { kFormIDDummy = 0x7FFFFFFF };

namespace BGSSaveLoadGameUtil { struct BuildStatsFunctor; }

class BGSSaveLoadStatsMap {
public:
	friend struct BGSSaveLoadGameUtil::BuildStatsFunctor;
protected:
	void AddForm(uint32_t aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aChangeFlags, uint32_t auiUncompressedSize, uint32_t auiDataSize, uint32_t auiOverhead, uint32_t auiExtra, uint8_t aucVersion, bool abFlag);
	void SaveForm(TESForm* apForm, BGSChangeFlags aChangeFlags, BGSSaveFormBuffer* apBuffer);
	uint32_t GetCompressedSize(const BGSSaveFormBuffer& arBuffer);
public:
	uint8_t pad[0x38];
	uint32_t uiFlags;
};

extern uint32_t iSaveGameFormTypeCount;
extern uint32_t cSaveGameFormTypes[];

namespace BSContainer {
	enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSSaveLoadGameUtil {
	struct BuildStatsFunctor {
		BSContainer::ForEachResult operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const;
		BGSSaveLoadStatsMap* pMap;
		BGSSaveFormBuffer* pBuffer;
	};
}

// src: PC_PDB_2019 0x140d04110
BSContainer::ForEachResult BGSSaveLoadGameUtil::BuildStatsFunctor::operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const
{
	const uint8_t* pData = arChanges.UnloadedFormBuffer.pData;
	if (pData && ((uint8_t)(pMap->uiFlags >> 1) & 1) == 0) {
		uint8_t ucType = pData[0];
		ucType &= 0x3F;
		uint8_t ucVersion = pData[1];
		ENUM_FORM_ID eFormType = (ENUM_FORM_ID)(ucType < iSaveGameFormTypeCount ? cSaveGameFormTypes[ucType] : 0);
		uint32_t uiOverhead = arChanges.UnloadedFormBuffer.GetOverhead();
		uint32_t uiDataSize = arChanges.UnloadedFormBuffer.GetDataSize();
		uint32_t uiUncompressed = arChanges.UnloadedFormBuffer.GetUncompressedSize();
		pMap->AddForm(aiFormID, 0, eFormType, arChanges.iChangeFlags, uiUncompressed, uiDataSize, uiOverhead, 0, ucVersion, false);
	} else if (!arChanges.UnloadedFormBuffer.pData) {
		TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
		if (pForm) {
			pMap->SaveForm(pForm, arChanges.iChangeFlags, pBuffer);
			uint32_t uiCompressed = pMap->GetCompressedSize(*pBuffer);
			ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
			uint8_t ucVersion = pBuffer->ucVersion;
			uint32_t uiUncompressed = pBuffer->uiUncompressedSize;
			uint32_t uiOverhead = pBuffer->GetOverhead();
			pMap->AddForm(aiFormID, pForm, eFormType, arChanges.iChangeFlags, uiUncompressed, uiCompressed, uiOverhead, 0, ucVersion, false);
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140d04110

// @f4 0x140d04260
// BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator()   bgssaveloadstructs.cpp:470
namespace f4m_140d04270 {
// addr: 0x140d04270
// src: public symbol PC_PDB_2019 0x140d04270 (BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator())

void BSCRC32_GenerateCRC(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

class BGSFormChanges_140d04270
{
public:
    char pad0[8];
    void* pData;   // 0x08
};

struct Entry_140d04270;

struct NoOpPreviousValueFunctor_140d04270
{
};

struct Kernel_140d04270
{
    char pad0[0x20];
    Entry_140d04270* entries;   // 0x20

    bool BSTScatterTableKernel_SetAt(Entry_140d04270* apEntries, uint32_t auiHash, const uint32_t& akKey, const BGSFormChanges_140d04270& akValue, NoOpPreviousValueFunctor_140d04270& arFunctor) throw();   // SetAt
    void BSTScatterTableBase_Rehash() throw();   // Rehash

    static __forceinline uint32_t CalcHash(const uint32_t& akKey)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, akKey, 0);
        return hash;
    }

    __forceinline void Insert(const uint32_t& akKey, const BGSFormChanges_140d04270& akValue)
    {
        const uint32_t hash = CalcHash(akKey);
        NoOpPreviousValueFunctor_140d04270 functor;
        while (!BSTScatterTableKernel_SetAt(entries, hash, akKey, akValue, functor))
            BSTScatterTableBase_Rehash();
    }
};

enum ForEachResult_140d04270
{
    FER_STOP_140d04270 = 0,
    FER_CONTINUE_140d04270 = 1
};

class GatherUnloadedFormsFunctor_140d04270
{
public:
    char pad0[8];
    Kernel_140d04270 kUnloadedForms;   // 0x08

    ForEachResult_140d04270 BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_op_call(unsigned int aiFormID, const BGSFormChanges_140d04270& arChanges);
};

ForEachResult_140d04270 GatherUnloadedFormsFunctor_140d04270::BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_op_call(unsigned int aiFormID, const BGSFormChanges_140d04270& arChanges)
{
    if (arChanges.pData)
        kUnloadedForms.Insert(aiFormID, arChanges);
    return FER_CONTINUE_140d04270;
}
}   // namespace f4m_140d04270

// @f4 0x140d044b0
// BGSSaveLoadStatsMap::`scalar deleting destructor'
namespace f4m_140d044c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSSaveLoadStatsMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadStatsMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSSaveLoadStatsMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d044c0

// @f4 0x142a9d920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9d930 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9d930

// @f4 0x142a9d930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9d940 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9d940

// @f4 0x142bd8a10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd8a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd8a20

// @f4 0x142bd8a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd8a30
