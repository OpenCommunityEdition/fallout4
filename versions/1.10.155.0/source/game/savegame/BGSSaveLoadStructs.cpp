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

// @f4 0x140cff3e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cff3f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cff3f0

// @f4 0x140cff430
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cff440 {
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
}   // namespace f4m_140cff440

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

// @f4 0x140cffdf0
// BGSSaveLoadStatsMap::CloseFile   bgssaveloadstructs.cpp:398
namespace f4m_140cffe00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadStatsMap_CloseFile(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
}
}   // namespace f4m_140cffe00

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

// @f4 0x140d00100
// BGSSaveLoadStatsMap::AddUnloadedForm   bgssaveloadstructs.cpp:866
namespace f4m_140d00110 {
enum ENUM_FORM_ID { kFormNone = 0 };
enum INITIAL_DATA_TYPE { kInitialDataNone = 0 };

class BGSChangeFlags {
public:
    unsigned int uiFlags;
};

class BGSFormChanges {
public:
    BGSChangeFlags ChangeFlags;
};

class TESObjectCELL;
class TESObjectREFR;
class BGSSaveFormBuffer;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03(); virtual void vfunc04(); virtual void vfunc05();
    virtual void vfunc06(); virtual void vfunc07(); virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc0a();
    virtual void vfunc0b(); virtual void vfunc0c(); virtual void vfunc0d(); virtual void vfunc0e(); virtual void vfunc0f();
    virtual void vfunc10();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) throw();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16();
    virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19(); virtual void vfunc1a(); virtual void vfunc1b();
    virtual void vfunc1c(); virtual void vfunc1d(); virtual void vfunc1e(); virtual void vfunc1f(); virtual void vfunc20();
    virtual void vfunc21(); virtual void vfunc22(); virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25();
    virtual void vfunc26(); virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc2a();
    virtual void vfunc2b(); virtual void vfunc2c(); virtual void vfunc2d(); virtual void vfunc2e(); virtual void vfunc2f();
    virtual void vfunc30(); virtual void vfunc31(); virtual void vfunc32();
    virtual TESObjectREFR* IsReference() throw();
    void SaveGameNoThrow(BGSSaveFormBuffer* apSaveGameBuffer) throw() { SaveGame(apSaveGameBuffer); }

    unsigned int GetFormID() const { return formID; }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

    char pad08[0xc];
    unsigned int formID;
    unsigned short pad18;
    unsigned char formType;
    unsigned char pad1b;
};

extern void TESForm_SetPersistentFlag(TESForm* self, bool abValue) throw();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(&uiRefCountAndHandle); }
    long uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& aHandle) throw();
};

class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL* apCell) throw();
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const throw();
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex) throw();
};
extern TESDataHandler* DAT_1458cf080;

class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm) throw();
    void InitForms(bool abLoadModels) throw();
};
extern BGSSaveLoadGame* pSaveLoadGame;

class BGSSaveLoadManager {
public:
    unsigned char GetMinorVersion() throw();
};
extern BGSSaveLoadManager* pSaveLoadManager;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer() throw();
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer() throw();
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) throw();
    unsigned int GetOverhead() throw();
    unsigned int GetBufferSize() const { return uiBufferPosition; }
    unsigned int uiFormID;
    BGSChangeFlags ChangeFlags;
    unsigned char cVersion;
    char pad21[7];
    TESForm* pForm;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apSaveGameBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags) throw();
};

class BGSSaveLoadStatsMap {
protected:
    void AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer& arSaveFormBuffer) throw();
    void AddForm(unsigned int aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded) throw();
};

// src: PC_PDB_2019 0x140d00110
void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges) {
    TESObjectREFR* pRef = apForm->IsReference();
    if (pRef) {
        TESForm_SetPersistentFlag(pRef, true);
        pRef->spExtraList->SetPersistentCell(static_cast<TESWorldSpace*>(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0))->GetPersistentCell());
    }
    pSaveLoadGame->LoadForm(apForm);
    pSaveLoadGame->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.ChangeFlags;
    saveFormBuffer.uiBufferPosition = 0;
    saveFormBuffer.SetHeader(apForm->GetFormID(), changeFlags, apForm->GetFormType(), pSaveLoadManager->GetMinorVersion());
    saveFormBuffer.pForm = apForm;
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGameNoThrow(&saveFormBuffer);
    unsigned int uiCompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(apForm->GetFormID(), apForm, apForm->GetFormType(), arChanges.ChangeFlags, saveFormBuffer.GetBufferSize(), uiCompressedSize,
            saveFormBuffer.GetOverhead(), 0, saveFormBuffer.cVersion, true);
    if (pRef) {
        pRef->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
    }
}
}   // namespace f4m_140d00110

// @f4 0x140d01d60
// BGSSaveLoadStatsMap::SaveForm   bgssaveloadstructs.cpp:894
namespace f4m_140d01d70 {
// addr: 0x140d01d70
// src: reasoned; PC_PDB_2019 0x140d01d70 (BGSSaveLoadStatsMap::SaveForm; apForm, aiChangeFlags, apSaveFormBuffer)

class BGSSaveFormBuffer_140d01d70;

class BGSChangeFlags_140d01d70 {
public:
    uint32_t uiFlags;
};

class TESForm_140d01d70 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void SaveGame(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer);
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

enum ENUM_FORM_ID_140d01d70 {
    FORM_ID_NONE_140d01d70 = 0
};

class BGSSaveFormBuffer_140d01d70 {
public:
    char pad00[0x14];
    uint32_t uiPosition;
    char pad18[0x10];
    TESForm_140d01d70* pForm;
};

class BGSSaveLoadManager_140d01d70;
class BGSSaveLoadStatsMap_140d01d70;

extern BGSSaveLoadManager_140d01d70* pSaveLoadManager;

// BGSSaveLoadManager::GetMinorVersion
uint8_t BGSSaveLoadManager_GetMinorVersion(BGSSaveLoadManager_140d01d70* apThis);
// BGSSaveFormBuffer::SetHeader
void BGSSaveFormBuffer_SetHeader(BGSSaveFormBuffer_140d01d70* apThis, uint32_t aiFormID, BGSChangeFlags_140d01d70 aiChangeFlags, ENUM_FORM_ID_140d01d70 aeFormType, uint8_t acVersion);
// BGSSaveLoadInitialData::SaveInitialData
int BGSSaveLoadInitialData_SaveInitialData(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer, TESForm_140d01d70* apForm, BGSChangeFlags_140d01d70 aiChangeFlags);

void BGSSaveLoadStatsMap_SaveForm(BGSSaveLoadStatsMap_140d01d70* apThis, TESForm_140d01d70* apForm, BGSChangeFlags_140d01d70 aiChangeFlags, BGSSaveFormBuffer_140d01d70* apSaveFormBuffer)
{
    apSaveFormBuffer->uiPosition = 0;
    ENUM_FORM_ID_140d01d70 eFormType = static_cast<ENUM_FORM_ID_140d01d70>(apForm->cFormType);
    uint32_t iFormID = apForm->iFormID;
    BGSSaveFormBuffer_SetHeader(apSaveFormBuffer, iFormID, aiChangeFlags, eFormType, BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager));
    apSaveFormBuffer->pForm = apForm;
    BGSSaveLoadInitialData_SaveInitialData(apSaveFormBuffer, apForm, aiChangeFlags);
    apForm->SaveGame(apSaveFormBuffer);
}
}   // namespace f4m_140d01d70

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

// @f4 0x140d02160
// <lambda_9072a7e466de57c57081c73367ae565b>::operator()   bgsbasealias.h:166
namespace f4m_140d02170 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_9072a7e4_op_call: notify the optional object, then report success.
int lambda_9072a7e4_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d02170

// @f4 0x140d02190
// <lambda_9072a7e466de57c57081c73367ae565b>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140d021a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_9072a7e4(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140d021a0

// @f4 0x140d02240
// <lambda_6cfb874f47711bb47e745f2cad6179cf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d02250 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_6cfb874f_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d02250

// @f4 0x140d022c0
// <lambda_0619db327a39c1361ae794320c9b7b5d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d022d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0619db32_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d022d0

// @f4 0x140d02350
// <lambda_d66d8a00c03adc79bd2eecb33ed51ab4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d02360 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d66d8a00_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d02360

// @f4 0x140d02370
// <lambda_d66d8a00c03adc79bd2eecb33ed51ab4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d02380 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d66d8a00(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d02380

// @f4 0x140d023c0
// <lambda_014cfa1b6666664e8710a3fb5b7a74eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d023d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_014cfa1b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d023d0

// @f4 0x140d02410
// <lambda_014cfa1b6666664e8710a3fb5b7a74eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d02420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_014cfa1b(ManagedObject* const& object)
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
}   // namespace f4m_140d02420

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

// @f4 0x140d02690
// ArrayQuickSortRecursive<BGSChangeFlagStats,ArrayQuickSortFunctor<BGSChangeFlagStats>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140d026a0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140d026a0

// @f4 0x140d02720
// ArrayQuickSortRecursive<BGSSaveLoadBaseObjectStats,ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140d02730 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_2(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_2(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_2(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140d02730

// @f4 0x140d027b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140d027c0 {
struct ScatterTableEntry140d027c0
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry140d027c0* next;
};

struct ScatterTable140d027c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d027c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_140d027c0(ScatterTable140d027c0* table, ScatterTableEntry140d027c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d027c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d027c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140d027c0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d027c0

// @f4 0x140d028d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1505
namespace f4m_140d028e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::BuildStatsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Counts the saved changes of each form.  src: modding community (Buffout 4 PDB, name)
struct BuildStatsFunctor {
    // BGSSaveLoadGameUtil::BuildStatsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_BuildStatsFunctor_op_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_BuildStatsFunctor_op_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl<BGSSaveLoadGameUtil::BuildStatsFunctor>(BGSSaveLoadGameUtil::BuildStatsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140d028e0

// @f4 0x140d02970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1520
namespace f4m_140d02980 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Gathers the forms whose changes are saved but that are not loaded.  src: modding community (Buffout 4 PDB, name)
struct GatherUnloadedFormsFunctor {
    // BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_op_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_op_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_2<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>(BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140d02980

// @f4 0x140d02a10
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_140d02a20 {
// src: PC_PDB_2019 0x140d02a20

struct TESForm {
    unsigned char data[32];
};

enum BGSChangeFlags : unsigned int {
    kChangeNone = 0
};

struct BGSSaveLoadBaseObjectStats {
    TESForm* pBaseObject;       // +0x00
    unsigned int uiCount;       // +0x08
    unsigned int uiSize;        // +0x0C
    BGSChangeFlags iChangeFlags;// +0x10
};

struct BSTScatterTableEntry {
    TESForm* key;                       // +0x00
    BGSSaveLoadBaseObjectStats value;   // +0x08
    BSTScatterTableEntry* next;         // +0x20
};

struct BSTScatterTableKernel {
    unsigned char pad0[4];              // +0x00
    unsigned int mask;                  // +0x04
    unsigned char pad8[8];              // +0x08
    BSTScatterTableEntry* end;          // +0x10
};

bool BSTScatterTableKernel_GetAt(const BSTScatterTableKernel* self, const BSTScatterTableEntry* apTable,
                   unsigned int auiHashValue, TESForm** aKey, BGSSaveLoadBaseObjectStats& aValue)
{
    const BSTScatterTableEntry* found = nullptr;
    if (apTable) {
        const BSTScatterTableEntry* entry = &apTable[auiHashValue & (self->mask - 1)];
        if (entry && entry->next) {
            TESForm* key = *aKey;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != self->end);
        }
    }
    const bool result = (found != nullptr);
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_140d02a20

// @f4 0x140d02af0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140d02b00 {
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_140d02b00 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node_140d02b00 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" uint32_t BSTScatterTableBase_KillTable(Cls_140d02b00* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_140d02b00* node = static_cast<Node_140d02b00*>(self->unk20);
    uint32_t result = 0;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk18 != nullptr) {
                    callback(node, &node->unk08);
                    node->unk18 = nullptr;
                }
                node = reinterpret_cast<Node_140d02b00*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_140d02b00

// @f4 0x140d02b90
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_140d02ba0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable_2(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d02ba0

// @f4 0x140d02c50
// QuickSort<BGSChangeFlagStats,ArrayQuickSortFunctor<BGSChangeFlagStats>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140d02c60 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140d02c60

// @f4 0x140d02cd0
// QuickSort<BGSChangeFlagStats,BSTArrayHeapAllocator>   bstarrayalg.inl:107
namespace f4m_140d02ce0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_f(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_140d02ce0

// @f4 0x140d02d50
// QuickSort<BGSSaveLoadBaseObjectStats,ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140d02d60 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_2(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_3(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_2(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_2(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_2(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140d02d60

// @f4 0x140d02dd0
// QuickSort<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>   bstarrayalg.inl:107
namespace f4m_140d02de0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_4();
};

uint32_t ArrayPartitionRecursive_2(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_2(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_2(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_2(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_2(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_4()
{
    SortAll(this, &Less());
}
}   // namespace f4m_140d02de0

// @f4 0x140d031b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_140d031c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140d031c0

// @f4 0x140d03240
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_140d03250 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140d03250

// @f4 0x140d032e0
// BSScrapArray<BGSSaveLoadBaseObjectStats>::BSScrapArray<BGSSaveLoadBaseObjectStats>   bsscraparray.inl:35
namespace f4m_140d032f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSSaveLoadBaseObjectStats>: a BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>.
class BGSSaveLoadBaseObjectStatsScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapArray* BGSSaveLoadBaseObjectStatsScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace f4m_140d032f0

// @f4 0x140d033b0
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140d033c0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0xc);
    return fields;
}
}   // namespace f4m_140d033c0

// @f4 0x140d03410
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140d03420 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
class BGSSaveLoadBaseObjectStatsScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapBSTArray* BGSSaveLoadBaseObjectStatsScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace f4m_140d03420

// @f4 0x140d034a0
// BSTDefaultScrapScatterTable<unsigned int,BGSFormChanges>::BSTDefaultScrapScatterTable<unsigned int,BGSFormChanges>   bstscraphashmap.h:61
namespace f4m_140d034b0 {
extern const char DAT_14378a010[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_14378a010;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140d034b0

// @f4 0x140d03520
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScrapScatterTable<unsigned int,BGSFormChanges> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScrapSca   bsthashmap.h:151
namespace f4m_140d03530 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d03530

// @f4 0x140d035c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1004
namespace f4m_140d035d0 {
extern const char DAT_14378a010[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_14378a010;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140d035d0

// @f4 0x140d03700
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,BGSFormChanges,BSTSca   bstscraphashmap.h:32
namespace f4m_140d03710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140d03710

// @f4 0x140d03740
// BSTScrapHashMap<unsigned int,BGSFormChanges>::BSTScrapHashMap<unsigned int,BGSFormChanges>   bstscraphashmap.h:81
namespace f4m_140d03750 {
// The two handles the object takes from the database.
struct DatabaseHandles_140d03750
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140d03750
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140d03750 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140d03750* BSTScrapHashMap_ctor(InitObject_140d03750* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140d03750 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d03750

// @f4 0x140d037a0
// NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>   nitmap.h:66
namespace f4m_140d037b0 {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> constructor.  The two vtables below are the
// NiTMapBase and NiTMap vtables of this instantiation (src: RTTI / vtable names).
extern void* DAT_142d386b8;
extern void* DAT_142d386f8;

void* NiMalloc(uint32_t size);

struct NiTMapImpl {
    void* vtable;
    uint32_t bucketCount;
    uint32_t padding;
    void* buckets;
    uint32_t itemCount;
};

// src: RTTI vtable symbols of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>.
NiTMapImpl* NiTMap_ctor(NiTMapImpl* self, uint32_t count) {
    self->vtable = &DAT_142d386b8;
    self->bucketCount = count;
    self->itemCount = 0;
    self->buckets = NiMalloc(count * 8);
    memset(self->buckets, 0, (size_t)self->bucketCount * 8);
    self->vtable = &DAT_142d386f8;
    return self;
}
}   // namespace f4m_140d037b0

// @f4 0x140d03800
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFor   nitmapbase.inl:21
namespace f4m_140d03810 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142d386b8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142d386b8;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140d03810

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

// @f4 0x140d03990
// BGSSaveLoadUtilities::ZLibAllocator::ZLibAllocator   bgssaveloadstructs.cpp:183
namespace f4m_140d039a0 {
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ScrapBuffer {
    __forceinline explicit ScrapBuffer(uint32_t capacity)
        : data(GetMemoryManager()->GetThreadScrapHeap()->ScrapHeap_Allocate(capacity, 8)), capacity(capacity), size(0) {}

    ScrapBuffer* BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t capacity);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Constructs the buffer in place on the thread's scrap heap.
ScrapBuffer* ScrapBuffer::BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t capacity) {
    this->ScrapBuffer::ScrapBuffer(capacity);
    return this;
}
}   // namespace f4m_140d039a0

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

// @f4 0x140d03af0
// BSSimpleList<MiscSaveStat *>::~BSSimpleList<MiscSaveStat *>   bssimplelist.inl:40
namespace f4m_140d03b00 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140d03b00

// @f4 0x140d03b90
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::~BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d03ba0 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSChangeFlagStatsArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d03ba0

// @f4 0x140d03bd0
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::~BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140d03be0 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d03be0

// @f4 0x140d03c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_140d03c70 {
struct Object_140d03c70
{
    uint64_t key;                 
    uint64_t value;               
    uint64_t unk10;               
    Object_140d03c70* next;        
};

struct Owner_140d03c70
{
    uint32_t unk00;               
    uint32_t count;               
    uint32_t unk08;               
    uint32_t unk0c;               
    uint64_t unk10;               
    void* allocator;              
    Object_140d03c70* buckets;     
};

void BSTScatterTableKernel_NoOpFunctor(Object_140d03c70* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* allocator, void* block);

void BSTScatterTableBase_dtor(Owner_140d03c70* owner)
{
    Object_140d03c70* entry = owner->buckets;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(owner->allocator, owner->buckets);
        owner->count = 0;
        owner->unk08 = 0;
        owner->buckets = 0;
        owner->unk0c = 0;
    } else {
        owner->count = 0;
        owner->unk08 = 0;
        owner->unk0c = 0;
    }
}
}   // namespace f4m_140d03c70

// @f4 0x140d03d00
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_140d03d10 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_2(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_2(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140d03d10

// @f4 0x140d03e30
// NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::~NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>   nitmap.inl:17
namespace f4m_140d03e40 {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142d386f8[];
extern const void* const DAT_142d386b8[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (NiTMapBase destructor inlined)
void DestroyNiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map)
{
    map->vtable = DAT_142d386f8;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142d386b8;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_140d03e40

// @f4 0x140d03e70
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::~NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFo   nitmapbase.inl:34
namespace f4m_140d03e80 {
void NiTMapBase_RemoveAll(char*);
void NiFree_f(char*);
extern char DAT_142d386b8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d386b8;
    NiTMapBase_RemoveAll(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    NiFree_f(value2);
}
}   // namespace f4m_140d03e80

// @f4 0x140d03f00
// BGSSaveLoadUtilities::ZLibAllocator::~ZLibAllocator   bgssaveloadstructs.cpp:184
namespace f4m_140d03f10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibAllocator_dtor(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140d03f10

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

// @f4 0x140d04310
// BSSimpleList<MiscSaveStat *>::`scalar deleting destructor'
namespace f4m_140d04320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSimpleList_RemoveAll(apArg1, 0, 0);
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
}   // namespace f4m_140d04320

// @f4 0x140d04370
// BSTScatterTableEntry<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140d04380 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d04380

// @f4 0x140d043c0
// NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::`scalar deleting destructor'
namespace f4m_140d043d0 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142d386f8[];
extern const void* const DAT_142d386b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d386f8;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142d386b8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d043d0

// @f4 0x140d04440
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::`scalar deleting destructor'
namespace f4m_140d04450 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142d386b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d386b8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d04450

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

// @f4 0x140d04510
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140d04520 {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct Element_14027eb10 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array_14027eb10 {
    Element_14027eb10* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_Add(Array_14027eb10* self, Element_14027eb10* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    Element_14027eb10* dest = reinterpret_cast<Element_14027eb10*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace f4m_140d04520

// @f4 0x140d04580
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140d04590 {
// BGSSaveLoadBaseObjectStats
struct BGSSaveLoadBaseObjectStats {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSSaveLoadBaseObjectStats& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::Add(const BGSSaveLoadBaseObjectStats& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSaveLoadBaseObjectStats));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSSaveLoadBaseObjectStats*>(data)[index]) BGSSaveLoadBaseObjectStats(item);
    }
    return index;
}
}   // namespace f4m_140d04590

// @f4 0x140d04600
// BSSimpleList<MiscSaveStat *>::AddHead   bssimplelist.inl:93
namespace f4m_140d04610 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d04610

// @f4 0x140d046a0
// BSSimpleList<SavedFormData *>::AddHead   bssimplelist.inl:93
namespace f4m_140d046b0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead_2(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d046b0

// @f4 0x140d04770
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d04780 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSChangeFlagStatsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSChangeFlagStats) */);
}
}   // namespace f4m_140d04780

// @f4 0x140d047b0
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d047c0 {
struct BGSSaveLoadBaseObjectStats;  // BGSSaveLoadBaseObjectStats
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
}
}   // namespace f4m_140d047c0

// @f4 0x140d047f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140d04800 {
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

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d04800

// @f4 0x140d04860
// DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_140d04870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140d04870

// @f4 0x140d048c0
// BGSSaveLoadUtilities::ZLibAllocator::Allocate   bgssaveloadstructs.cpp:186
namespace f4m_140d048d0 {
struct ZlibWorkBuffer
{
    char* memory;           // 0x00
    unsigned int capacity;  // 0x08
    unsigned int used;      // 0x0c
};

// Allocation callback given to zlib: takes the next piece of the work buffer.
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate_2(void* opaque, unsigned int itemCount, unsigned int itemSize)
{
    ZlibWorkBuffer* buffer = static_cast<ZlibWorkBuffer*>(opaque);
    void* piece = buffer->memory + buffer->used;
    buffer->used += itemCount * itemSize;
    return piece;
}
}   // namespace f4m_140d048d0

// @f4 0x140d04a00
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d04a10 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSChangeFlagStatsArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d04a10

// @f4 0x140d04a30
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d04a40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d04a40

// @f4 0x140d04a60
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::ClearValue   nitmapbase.inl:197
namespace f4m_140d04a70 {
enum ENUM_FORM_ID : int;

struct SavedFormData;

template <class T> class BSSimpleList;

template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>'s vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiTMapBase_ClearValue(NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>* object)
{
}
}   // namespace f4m_140d04a70

// @f4 0x140d04a70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:209
namespace f4m_140d04a80 {
void BSTScatterTableKernel_ConstructEntry(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[2] = *argument4;

    *(uint64_t *)(argument1 + 4) = 0;

    *(uint64_t *)(argument1 + 4) = *(uint64_t *)(argument4 + 2);

    *(uint64_t *)(argument1 + 6) = argument2;

  }

  return;

}
}   // namespace f4m_140d04a80

// @f4 0x140d04aa0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:209
namespace f4m_140d04ab0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_2(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg3);
        *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
        char* value3 = *reinterpret_cast<char**>((arg3 + 0x8));
        *reinterpret_cast<char**>((arg0 + 0x10)) = value3;
        char* value4 = *reinterpret_cast<char**>((arg3 + 0x10));
        *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
        *reinterpret_cast<char**>((arg0 + 0x18)) = value4;
    }
}
}   // namespace f4m_140d04ab0

// @f4 0x140d04ad0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d04ae0 {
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
}   // namespace f4m_140d04ae0

// @f4 0x140d04b20
// DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_140d04b30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d04b30

// @f4 0x140d04b60
// NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::DeleteItem   nitmap.inl:33
namespace f4m_140d04b70 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_140d04b70

// @f4 0x140d04cb0
// BGSSaveLoadUtilities::ZLibAllocator::Free   bgssaveloadstructs.cpp:187
namespace f4m_140d04cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BGSSaveLoadUtilities_ZLibAllocator_Free_2()
{
}
}   // namespace f4m_140d04cc0

// @f4 0x140d04d00
// BSTHashMapBase<BSTHashMapTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTDefaultScatterTable<TESForm *,BGSSaveLoadBaseObjectStats> > >::GetAt   bsthashmap.h:211
namespace f4m_140d04d10 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140d04d10

// @f4 0x140d04db0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:301
namespace f4m_140d04dc0 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

struct KeyReference
{
    void* pointer;
};

Entry* BSTScatterTableKernel_GetAt_2(Table* table, Entry* buckets, uint32_t hash, KeyReference* key)
{
    Entry* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        Entry* entry = &buckets[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace f4m_140d04dc0

// @f4 0x140d04e10
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::GetAt   nitmapbase.inl:148
namespace f4m_140d04e20 {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall NiTMapBase_GetAt(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::NiTMapBase_GetAt(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace f4m_140d04e20

// @f4 0x140d04ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_140d04ed0 {
// Hash helper: writes the CRC32 of a key into a_crc.
void BSCRC32_GenerateCRC(uint32_t* a_crc, uint32_t a_key, uint32_t a_initial);

// src: PDB 1.10.155
struct BGSFormChanges
{
	struct ChangeFlags
	{
		uint64_t iFlags;
	};
	ChangeFlags iChangeFlags;
	struct UnloadedFormBufferState
	{
		struct BufferState
		{
			void* pBuffer;
		};
		BufferState Buffer;
	};
	UnloadedFormBufferState UnloadedFormBuffer;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	uint32_t Key;
	BGSFormChanges Value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	void* unk08;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl(BSTScatterTableBase* a_this, const uint32_t& a_key, BGSFormChanges& a_value)
{
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);

	BSTScatterTableEntry* found = nullptr;
	if (a_this->pTable != nullptr)
	{
		BSTScatterTableEntry* entry = &a_this->pTable[hash & (a_this->uiSize - 1)];
		if (entry != nullptr && entry->pNext != nullptr)
		{
		scan:
			if (entry->Key == a_key)
			{
				found = entry;
			}
			else
			{
				entry = entry->pNext;
				if (entry != nullptr && entry != a_this->pTerminator)
				{
					goto scan;
				}
			}
		}
	}

	const bool result = found != nullptr;
	if (result)
	{
		a_value = found->Value;
	}
	return result;
}
}   // namespace f4m_140d04ed0

// @f4 0x140d04f60
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_140d04f70 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d04f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_140d04f70::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_140d04f70* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140d04f70

// @f4 0x140d050a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_140d050b0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140d050b0

// @f4 0x140d050f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_140d05100 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_2(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_2(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140d05100

// @f4 0x140d05170
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::GetNext   nitmapbase.inl:214
namespace f4m_140d05180 {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall NiTMapBase_GetNext(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::NiTMapBase_GetNext(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace f4m_140d05180

// @f4 0x140d05390
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140d053a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace f4m_140d053a0

// @f4 0x140d053d0
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140d053e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140d053e0

// @f4 0x140d05450
// BSSimpleList<MiscSaveStat *>::Insert   bssimplelist.inl:478
namespace f4m_140d05460 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05460)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05460)(void* item, void* userData);

extern "C" void BSSimpleList_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05460 alloc, void* userData);

namespace sl_140d05460 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05460

extern "C" void BSSimpleList_Insert(BSSimpleList<void*>* self, void* const item, CmpFn_140d05460 cmp, AllocFn_140d05460 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_AddHead(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05460

// @f4 0x140d055f0
// BSSimpleList<SavedFormData *>::Insert   bssimplelist.inl:478
namespace f4m_140d05600 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05600)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05600)(void* item, void* userData);

extern "C" void BSSimpleList_AddHead_2(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05600 alloc, void* userData);

namespace sl_140d05600 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05600

extern "C" void BSSimpleList_Insert_2(BSSimpleList<void*>* self, void* const item, CmpFn_140d05600 cmp, AllocFn_140d05600 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_AddHead_2(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05600

// @f4 0x140d05790
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_140d057a0 {
// NiTMapBase_IsKeysEqual: whether the two 32-bit values passed in are equal (the object itself is not used).
// src: reasoned (name unknown)
struct Object_140d057a0 {
    uint64_t unk00;  // 00

    bool NiTMapBase_IsKeysEqual(uint32_t a_lhs, uint32_t a_rhs);
};

bool Object_140d057a0::NiTMapBase_IsKeysEqual(uint32_t a_lhs, uint32_t a_rhs)
{
    return a_lhs == a_rhs;
}
}   // namespace f4m_140d057a0

// @f4 0x140d057a0
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_140d057b0 {
// Reasoned: the bucket of a signed key (key modulo the bucket count at 0x08).
struct FUN_140d057b0_Table
{
    uint32_t NiTMapBase_KeyToHashIndex(int32_t key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_140d057b0_Table::NiTMapBase_KeyToHashIndex(int32_t key) const
{
    return (uint32_t)((uint64_t)(int64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_140d057b0

// @f4 0x140d057b0
// NiTMap<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::NewItem   nitmap.inl:26
namespace f4m_140d057c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140d057c0

// @f4 0x140d057f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_140d05800 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d05800

// @f4 0x140d05800
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_140d05810 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d05810

// @f4 0x140d05810
// BSTScatterTableDefaultKVStorage<TESForm *,BGSSaveLoadBaseObjectStats>::QKey   bstscattertable.h:1615
namespace f4m_140d05820 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140d05820

// @f4 0x140d05820
// BSTScatterTableEntry<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140d05830 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140d05830

// @f4 0x140d05830
// BSTHashMapBase<BSTHashMapTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTDefaultScatterTable<TESForm *,BGSSaveLoadBaseObjectStats> > >::QSize   bsthashmap.h:309
namespace f4m_140d05840 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140d05840

// @f4 0x140d05840
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1243
namespace f4m_140d05850 {
struct Record_140d05850
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_140d05850* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140d05850

// @f4 0x140d05850
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:163
namespace f4m_140d05860 {
extern char DAT_14378a010;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14378a010;
}
}   // namespace f4m_140d05860

// @f4 0x140d05860
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:163
namespace f4m_140d05870 {
extern char DAT_14378a014;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14378a014;
}
}   // namespace f4m_140d05870

// @f4 0x140d05870
// BSTScatterTableDefaultKVStorage<TESForm *,BGSSaveLoadBaseObjectStats>::QValue   bstscattertable.h:1616
namespace f4m_140d05880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d05880

// @f4 0x140d05880
// BSTScatterTableEntry<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140d05890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d05890

// @f4 0x140d05890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_140d058a0 {
// Table implementation of the form-change map held while a save is loaded.
// Real name: BSTScatterTableBase<...unsigned int,BGSFormChanges...>::Rehash  // src: PDB 1.10.155

struct ScrapHeap;  // src: PDB 1.10.155

struct BGSFormChanges
{
    int iChangeFlags;         // BGSChangeFlags
    char* pUnloadedFormBuffer;  // BGSSaveLoadBuffer holds only this pointer
};

struct BSTScatterTableEntry
{
    unsigned int uiKey;
    BGSFormChanges Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;

    void BSTScatterTableBase_Rehash();
};

void* ScrapHeap_Allocate(ScrapHeap* pThreadScrapHeap, uint64_t uiSize, unsigned int uiAlignment);
void ScrapHeap_Deallocate(ScrapHeap* pThreadScrapHeap, void* pMemory);
void BSCRC32_GenerateCRC(unsigned int* pOut, unsigned int uiKey, unsigned int uiInitial);
void BSTScatterTableKernel_SetAt_3(BSTScatterTableBase* pOwner, BSTScatterTableEntry* pEntries, unsigned int uiHash,
                   BSTScatterTableEntry* pEntry);

void BSTScatterTableBase::BSTScatterTableBase_Rehash()
{
    unsigned int uiSize = this->uiSize;
    BSTScatterTableEntry* pOldTable = this->pTable;
    unsigned int uiNewSize = uiSize ? 2 * uiSize : 8;
    BSTScatterTableEntry* pNewTable =
        (BSTScatterTableEntry*)ScrapHeap_Allocate(this->pThreadScrapHeap, 32LL * uiNewSize, 0x10u);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->pTable = pNewTable;
    this->uiLastFree = uiNewSize;
    if (pNewTable != nullptr && uiNewSize != 0)
    {
        BSTScatterTableEntry** ppNext = &pNewTable->pNext;
        do
        {
            *ppNext = nullptr;
            ppNext += 4;
            --uiNewSize;
        } while (uiNewSize != 0);
    }
    if (pOldTable != nullptr)
    {
        unsigned int uiHash;
        BSTScatterTableEntry* pEntry = pOldTable;
        for (; uiSize != 0; ++pEntry)
        {
            --uiSize;
            if (pEntry->pNext != nullptr)
            {
                BSCRC32_GenerateCRC(&uiHash, pEntry->uiKey, 0);
                BSTScatterTableKernel_SetAt_3(this, this->pTable, uiHash, pEntry);
            }
        }
        ScrapHeap_Deallocate(this->pThreadScrapHeap, pOldTable);
    }
}
}   // namespace f4m_140d058a0

// @f4 0x140d05960
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_140d05970 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140d05970
{
    unsigned __int64 key;
    void* value[3];
    Entry_FUN_140d05970* next;
};

struct Table_FUN_140d05970
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d05970* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140d05970* table, Entry_FUN_140d05970* entries, unsigned int hash, Entry_FUN_140d05970* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140d05970* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d05970* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d05970* entries = (Entry_FUN_140d05970*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d05970), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140d05970* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d05970

// @f4 0x140d05a70
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScrapScatterTable<unsigned int,BGSFormChanges> > >::Remove   bsthashmap.h:238
namespace f4m_140d05a80 {
struct UnkMap_140d05a80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140d05a80
{
    uint64_t unk00;
    UnkMap_140d05a80 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140d05a80* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140d05a80* a_this, const uint32_t* a_key)
{
    UnkMap_140d05a80* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140d05a80

// @f4 0x140d05ac0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:691
namespace f4m_140d05ad0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140d05ad0

// @f4 0x140d05ae0
// BSSimpleList<MiscSaveStat *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140d05af0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140d05af0

// @f4 0x140d05bb0
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::RemoveAll   nitmapbase.inl:130
namespace f4m_140d05bc0 {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_140d05bc0

// @f4 0x140d05c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1159
namespace f4m_140d05c70 {
struct UnkMap_140d05c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140d05c70* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140d05c70* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140d05c70

// @f4 0x140d05cd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_140d05ce0 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d05ce0

// @f4 0x140d05e60
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_140d05e70 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140d05e70

// @f4 0x140d05fb0
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::SetAt   nitmapbase.inl:53
namespace f4m_140d05fc0 {
// src: New Vegas Hash-map insert or update; second address reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void NiTMapBase_SetAt(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::NiTMapBase_SetAt(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace f4m_140d05fc0

// @f4 0x140d06070
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_140d06080 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140d06080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140d06080* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140d06080* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140d06080* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140d06080

// @f4 0x140d06100
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_140d06110 {
struct HashMap_140d06110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140d06110* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140d06110* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140d06110* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140d06110

// @f4 0x140d06200
// NiTMapBase<DFALL<NiTMapItem<enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *> >,enum ENUM_FORM_ID,BSSimpleList<SavedFormData *> *>::SetValue   nitmapbase.inl:189
namespace f4m_140d06210 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_SetValue(void* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = arg2;
    *reinterpret_cast<char**>((arg1 + 0x10)) = arg3;
}
}   // namespace f4m_140d06210

// @f4 0x140d06210
// BSTArray<BGSChangeFlagStats,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140d06220 {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_Swap(SwappedItemArrayC* array, uint32_t first, uint32_t second)
{
    SwappedItemC scratch;
    BSTArrayInternal_SwapElements(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItemC));
}
}   // namespace f4m_140d06220

// @f4 0x140d06250
// BSTArray<BGSSaveLoadBaseObjectStats,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_140d06260 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap_2(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_140d06260

// @f4 0x140d06290
// BSTArrayInternal::SwapItems<BGSChangeFlagStats,12>::Swap   bstarray.inl:1231
namespace f4m_140d062a0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 12);
}
}   // namespace f4m_140d062a0

// @f4 0x140d062b0
// BSTArrayInternal::SwapItems<BGSSaveLoadBaseObjectStats,24>::Swap   bstarray.inl:1231
namespace f4m_140d062c0 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap_2(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_140d062c0

// @f4 0x142a9d8b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9d8c0 {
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
}   // namespace f4m_142a9d8c0

// @f4 0x142a9d8e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9d8f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9d8f0

// @f4 0x142a9d8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9d900 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9d900

// @f4 0x142a9d900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9d910 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9d910

// @f4 0x142a9d910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9d920 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9d920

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

// @f4 0x142a9d940
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9d950 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9d950

// @f4 0x142a9d960
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9d970 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9d970

// @f4 0x142a9d980
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9d990 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9d990

// @f4 0x142a9d990
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9d9a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9d9a0

// @f4 0x142a9d9b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9d9c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9d9c0

// @f4 0x142a9d9d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9d9e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9d9e0

// @f4 0x142a9d9f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9da00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9da00

// @f4 0x142a9da10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9da20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a736d4;
extern float DAT_145a736d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a736d4 = fBS2HkScaleSC_f;
	DAT_145a736d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9da20

// @f4 0x142a9da40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9da50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a736c4;
extern float DAT_145a736c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a736c4 = fHk2BSScaleSC;
	DAT_145a736c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9da50

// @f4 0x142bd8980
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd8990 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd8990

// @f4 0x142bd89e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd89f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd89f0

// @f4 0x142bd89f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd8a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8a00

// @f4 0x142bd8a00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8a10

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
