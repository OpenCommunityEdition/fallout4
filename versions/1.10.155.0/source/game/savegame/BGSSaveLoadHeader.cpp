#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <new>

// @f4 0x140ce8c90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce8ca0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce8ca0

// @f4 0x140ce8ce0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce8cf0 {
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
}   // namespace f4m_140ce8cf0

// @f4 0x140ce9150
// BGSSaveLoadHeader::LoadHeaderData   bgssaveloadheader.cpp:246
namespace f4m_140ce9160 {
// Loads a settings record from a save stream: checks the stream header string, then
// reads the version and, from version 11 on, the record's fields into the target.

extern __declspec(thread) int32_t etMemContextS;   // current allocation context of this thread
extern const char* pSaveGameHeaderString;                   // expected header string

struct StoredPair {
    int32_t first;
    int32_t second;
};
extern StoredPair BSTPoint2_ZERO;                    // default pair values

struct AllocationContextScope {
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct SaveLoader;
struct RecordReader;
struct LoadedRecord;

void BGSSaveLoadFile_SeekSet(SaveLoader* loader, int32_t flags);
void BGSSaveLoadFile_Read(SaveLoader* loader, char* buffer, size_t length);
int32_t BGSSaveLoadFile_GetFilePosition(SaveLoader* loader);
void BGSLoadGameBuffer_ctor(RecordReader* reader);
void BGSLoadGameBuffer_dtor(RecordReader* reader);
void BGSLoadGameBuffer_Load(RecordReader* reader, SaveLoader* loader);
void BGSLoadGameBuffer_LoadDataEndian(RecordReader* reader, void* destination, uint32_t size, uint32_t count);
const char* BGSLoadGameBuffer_LoadStringA(RecordReader* reader, char* buffer);
void* TESForm_GetFormByEditorID(const char* editorID);
char* op_new_array(size_t size);
void BGSSaveLoadFileEntry_SetPlayerName(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetLocation(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetPlayTime(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetRaceName(LoadedRecord* record, char* name);
void BGSSaveLoadFileEntry_SetSaveTime(LoadedRecord* record, int32_t first, int32_t second);

struct RecordReader {
    void* stream;
    uint64_t position;
    uint64_t size;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    template <class T> void Read(T& value) { BGSLoadGameBuffer_LoadDataEndian(this, &value, sizeof(T), sizeof(T)); }
};

struct NamedObject {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedForm {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NamedObject name;   // 0x20
};

struct Point2 {
    float x;
    float y;
    Point2() : x(0.0f), y(0.0f) {}
};

struct LoadedRecord {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t version;    // 0x30
    int32_t unk34;
    int32_t unk38;
    Point2 offset;      // 0x3c
    int32_t unk44;
    int32_t unk48;
    int32_t unk4C;
    int32_t unk50;
    int32_t unk54;
    int32_t unk58;
    int32_t unk5C;
    int32_t unk60;
    uint8_t unk64;
    bool invalid;       // 0x65
};

void BGSSaveLoadHeader_LoadHeaderData(SaveLoader* loader, LoadedRecord* record)
{
    AllocationContextScope scope;
    scope.Enter(0x58);
    BGSSaveLoadFile_SeekSet(loader, 0);
    char header[260] = "";
    BGSSaveLoadFile_Read(loader, header, static_cast<uint32_t>(strlen(pSaveGameHeaderString)));
    if (strcmp(header, pSaveGameHeaderString) != 0) {
        record->invalid = true;
    } else {
        RecordReader reader;
        BGSLoadGameBuffer_ctor(&reader);
        BGSLoadGameBuffer_Load(&reader, loader);
        int32_t version;
        reader.Read(version);
        record->version = version;
        if (version >= 11) {
            int32_t unk34 = 0;
            reader.Read(unk34);
            record->unk34 = unk34;
            BGSSaveLoadFileEntry_SetPlayerName(record, BGSLoadGameBuffer_LoadStringA(&reader, 0));
            int32_t unk38 = 0;
            reader.Read(unk38);
            record->unk38 = unk38;
            BGSSaveLoadFileEntry_SetLocation(record, BGSLoadGameBuffer_LoadStringA(&reader, 0));
            BGSSaveLoadFileEntry_SetPlayTime(record, BGSLoadGameBuffer_LoadStringA(&reader, 0));
            NamedForm* form = static_cast<NamedForm*>(TESForm_GetFormByEditorID(BGSLoadGameBuffer_LoadStringA(&reader, header)));
            if (form) {
                const char* name = form->name.GetName();
                size_t length = strlen(name);
                char* copy = op_new_array(length + 1);
                strcpy_s(copy, length + 1, name);
                BGSSaveLoadFileEntry_SetRaceName(record, copy);
            }
            int16_t unused = 0;
            reader.Read(unused);
            float offsetX = 0.0f;
            float offsetY = 0.0f;
            reader.Read(offsetX);
            reader.Read(offsetY);
            record->offset.x = offsetX;
            record->offset.y = offsetY;
            int32_t first;
            reader.Read(first);
            int32_t second;
            reader.Read(second);
            BGSSaveLoadFileEntry_SetSaveTime(record, first, second);
            StoredPair pair;
            pair.first = BSTPoint2_ZERO.first;
            pair.second = BSTPoint2_ZERO.second;
            reader.Read(pair.first);
            reader.Read(pair.second);
            record->unk44 = pair.first;
            record->unk48 = pair.second;
            record->unk4C = BGSSaveLoadFile_GetFilePosition(loader);
        }
        BGSLoadGameBuffer_dtor(&reader);
    }
    scope.Leave();
}
}   // namespace f4m_140ce9160

// @f4 0x140ce94b0
// BGSSaveLoadHeader::LoadScreenshot   bgssaveloadheader.cpp:332
namespace f4m_140ce94c0 {
struct HeapManager;
struct ScrapHeap;
struct ImageReader;
struct RendererTextures;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern RendererTextures BSGraphics_gRenderer;
extern const char* DAT_143789a98;
extern const char* DAT_143789a80;

// An interned engine string (one pointer).
struct FixedString {
    const char* data;
};

// A reference-counted texture object.
struct Texture {
    virtual ~Texture();
    virtual void DeleteThis();

    long refCount;          // 08
    uint32_t unk0c;         // 0c
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    void* unk30;            // 30
    void* rendererTexture;  // 38
};

// A smart pointer to a texture.
struct TexturePointer {
    Texture* object;

    TexturePointer& operator=(Texture* texture)
    {
        Texture* old = object;
        if (old != texture) {
            _InterlockedIncrement(&texture->refCount);
            object = texture;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);
void BGSSaveLoadFile_SeekSet(ImageReader* reader, uint32_t level);
void BGSSaveLoadFile_Read(ImageReader* reader, void* buffer, uint32_t size);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
Texture* NiTexture_CreateEmpty(const FixedString* name, uint32_t flags, uint32_t extra);
void* BSGraphics_Renderer_CreateTextureFromBuffer(RendererTextures* textures, uint32_t width, uint32_t height, const void* pixels, bool a, bool b, uint32_t format, uint32_t usage, bool c);

// Reads one level of an image into scrap memory and wraps it in a new renderer texture.
void BGSSaveLoadHeader_LoadScreenshot(TexturePointer* out, ImageReader* reader, uint32_t level, uint32_t width, uint32_t height, int alternate, uint32_t format)
{
    BGSSaveLoadFile_SeekSet(reader, level);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    uint32_t size = width * height * 4;
    void* pixels = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), size, 8);
    BGSSaveLoadFile_Read(reader, pixels, size);
    Texture* texture;
    {
        // The texture's name string only lives for the create call.
        FixedString name;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor(&name, alternate == 0 ? DAT_143789a80 : DAT_143789a98), 0, 0);
        BSFixedString_dtor(&name);
    }
    texture->rendererTexture = BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, pixels, false, false, format, 0x1c, false);
    *out = texture;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), pixels);
}
}   // namespace f4m_140ce94c0

// @f4 0x140ce9620
// BGSSaveLoadHeader::GetFileCreationDate   bgssaveloadheader.cpp:149
namespace f4m_140ce9630 {
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(void* lpSystemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* lpSystemTime, void* lpFileTime);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const void* lpLocalFileTime, void* lpFileTime);
extern "C" void* DAT_142c17150;
extern "C" void* DAT_142c17158;
extern "C" void* DAT_142c17148;

extern "C" int BGSSaveLoadHeader_GetFileCreationDate(void* out)
{
    uint8_t systemTime[16];
    uint8_t fileTime[8];
    GetLocalTime(systemTime);
    SystemTimeToFileTime(systemTime, fileTime);
    return LocalFileTimeToFileTime(fileTime, out);
}
}   // namespace f4m_140ce9630

// @f4 0x140ce96b0
// <lambda_3c80042afa46ebbdccf700e8012b642a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce96c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3c80042a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce96c0

// @f4 0x140ce9730
// <lambda_656f2fe7e13bc524b4c40ddbaa36d77b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce9740 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_656f2fe7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce9740

// @f4 0x140ce97c0
// <lambda_c8fe3bdd5c0b2c66b0459141fdf210f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce97d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c8fe3bdd_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce97d0

// @f4 0x140ce97e0
// <lambda_c8fe3bdd5c0b2c66b0459141fdf210f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce97f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_c8fe3bdd(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce97f0

// @f4 0x140ce9830
// <lambda_bd60cc0fbfad82e6b05f2f2b86cb3d33>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce9840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd60cc0f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce9840

// @f4 0x140ce9880
// <lambda_bd60cc0fbfad82e6b05f2f2b86cb3d33>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce9890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd60cc0f(ManagedObject* const& object)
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
}   // namespace f4m_140ce9890

// @f4 0x140ce9970
// BGSSaveLoadFileEntry::SetLocation   bgssaveloadfile.h:102
namespace f4m_140ce9980 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140ce9980_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BGSSaveLoadFileEntry_SetLocation(FUN_140ce9980_Struct* self, void* param_rdx)
{
    void* old = self->unk18;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, old, false);
    self->unk18 = param_rdx;
}
}   // namespace f4m_140ce9980

// @f4 0x140ce99d0
// BGSSaveLoadFileEntry::SetPlayTime   bgssaveloadfile.h:103
namespace f4m_140ce99e0 {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetPlayTime(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
}
}   // namespace f4m_140ce99e0

// @f4 0x140ce9a50
// BGSSaveLoadFileEntry::SetPlayerName   bgssaveloadfile.h:98
namespace f4m_140ce9a60 {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetPlayerName(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
}
}   // namespace f4m_140ce9a60

// @f4 0x140ce9ab0
// BGSSaveLoadFileEntry::SetRaceName   bgssaveloadfile.h:104
namespace f4m_140ce9ac0 {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetRaceName(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
}
}   // namespace f4m_140ce9ac0

// @f4 0x142a9c9d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9c9e0 {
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
}   // namespace f4m_142a9c9e0

// @f4 0x142a9ca00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9ca10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9ca10

// @f4 0x142a9ca10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9ca20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9ca20

// @f4 0x142a9ca20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9ca30 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9ca30

// @f4 0x142a9ca30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9ca40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9ca40

// @f4 0x142a9ca40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9ca50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9ca50

// @f4 0x142a9ca60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9ca70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9ca70

// @f4 0x142a9ca80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9ca90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9ca90

// @f4 0x142a9ca90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9caa0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9caa0

// @f4 0x142a9cab0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9cac0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9cac0

// @f4 0x142a9cad0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9cae0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9cae0

// @f4 0x142a9caf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9cb00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9cb00

// @f4 0x142a9cbd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9cbe0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73474;
extern float DAT_145a73478;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73474 = fBS2HkScaleSC_f;
	DAT_145a73478 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9cbe0

// @f4 0x142a9cc00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9cc10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73464;
extern float DAT_145a73468;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73464 = fHk2BSScaleSC;
	DAT_145a73468 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9cc10

// @f4 0x142bd81c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd81d0 {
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
void DestroyNiPtrArray_142bd81d0() {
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
}   // namespace f4m_142bd81d0

// @f4 0x142bd8220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8230

// @f4 0x142bd8230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8240

// @f4 0x142bd8240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8250
