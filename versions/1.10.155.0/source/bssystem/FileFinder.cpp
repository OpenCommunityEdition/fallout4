#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>
#include <io.h>

// @f4 0x141b4ec80
// FileFinder::FileFinder   filefinder.cpp:54
namespace f4m_141b4ec90 {
// The singleton being built: two base subobjects.  src: reasoned name
struct SingletonObject {
    uint8_t m_pad00[0x10];      // 0x00
    uint8_t m_kSecond[0x08];    // 0x10
};

// The thread-local allocation tag the singleton construction switches.
// src: reasoned name (.tls 0x9c0)
extern "C" __declspec(thread) int32_t etMemContextS;

// The singleton and the flag published with it.  src: reasoned name
extern "C" void* FileFinder_pFinder;
extern "C" bool FileFinder_bUseDDXTextures;

// Initialises the two base subobjects.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* object);
extern "C" void BSTArrayBase_ctor(void* object);

// Registers a teardown function.  src: traced callee
extern "C" void NiFile_SetFileCreateFunc(void* function);
extern "C" void NiFile_SetFileAccessFunc(void* function);

// The registered teardown functions.  src: traced callee
extern "C" char FileFinder_GetFile[];
extern "C" char FileFinder_AccessFile[];

// Builds the singleton, registers its teardown and publishes the flag.
// src: reasoned name
void* FileFinder_ctor(void* self, void* unused1, void* unused2, bool flag)
{
    SingletonObject* object = (SingletonObject*)self;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object->m_kSecond);

    int32_t savedTag = etMemContextS;
    etMemContextS = 9;

    if (FileFinder_pFinder == NULL)
        FileFinder_pFinder = self;

    NiFile_SetFileCreateFunc(FileFinder_GetFile);
    NiFile_SetFileAccessFunc(FileFinder_AccessFile);
    FileFinder_bUseDDXTextures = flag;

    etMemContextS = savedTag;
    return self;
}
}   // namespace f4m_141b4ec90

// @f4 0x141b4eef0
// FileFinder::GetFile   filefinder.cpp:153
namespace f4m_141b4ef00 {
void FileFinder_GetFile_2(void*, void*, void*, int);

void FileFinder_GetFile_3(void* apArg1, void* apArg2, void* apArg3)
{
    FileFinder_GetFile_2(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace f4m_141b4ef00

// @f4 0x141b4f230
// FileFinder::BuildFileList   filefinder.cpp:595
namespace f4m_141b4f240 {
void* AllocateDefaultAlignedBytes(size_t size);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const char DAT_142c4be78[];
extern const char DAT_142c9e97c[];
extern bool ArchiveManager_bUseArchives;
extern bool ArchiveManager_bInvalidateOlderFiles;

struct UnkResult
{
    UnkResult() : unk00(0), unk08(0) {}

    void* unk00;
    void* unk08;
};

UnkResult* FileFinder_BuildSingleFileList(const char* path, const char* name, uint32_t mode, UnkResult* result);
void FileFinder_PlatformBuildFileList(const char* path, const char* name, UnkResult* result);
void ArchiveManager_AddToFileList(UnkResult* result, const char* path, const char* name, uint32_t mode);
void BSSimpleList_dtor(UnkResult* result);

UnkResult* FileFinder_BuildFileList(const char* path, const char* name, uint32_t mode, UnkResult* result)
{
    if (!path || !name) {
        return 0;
    }
    if (!strstr(path, DAT_142c4be78) && !strstr(path, DAT_142c9e97c)) {
        return FileFinder_BuildSingleFileList(path, name, mode, result);
    }
    if (!result) {
        result = new (AllocateDefaultAlignedBytes(sizeof(UnkResult))) UnkResult();
    }
    if (!ArchiveManager_bUseArchives || ArchiveManager_bInvalidateOlderFiles) {
        FileFinder_PlatformBuildFileList(path, name, result);
    }
    ArchiveManager_AddToFileList(result, path, name, mode);
    if (!result->unk08 && !result->unk00) {
        BSSimpleList_dtor(result);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(result, false);
        result = 0;
    }
    return result;
}
}   // namespace f4m_141b4f240

// @f4 0x141b4f5a0
// FileFinder::DeleteFileNameList   filefinder.cpp:690
namespace f4m_141b4f5b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSSimpleList_dtor(void*);

void FileFinder_DeleteFileNameList(Object* apArg1)
{
    void* value3;
    void* value;
    void* result;
    void* result2;
    Object3* value5;
    Object2* value6;
    void* value7;
    void* result3;
    void* result4;
    void* result5;
    void* value17;
    void* value13;
    void* result6;
    void* result7;
    void* result8;
    if (apArg1->m0 != 0)
    {
        void* value11;
        void* value12;
        do
        {
            if (!(apArg1->m0->m8 != 0 || apArg1->m0->m0 != 0))
            {
                goto L_c4;
            }
            value3 = apArg1->m0->m0;
            if (DAT_1438cce00 != 2)
            {
                value = apArg1->m0->m0;
                result = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                value3 = value;
            }
            result2 = MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
            if (apArg1->m0->m8 != 0)
            {
                value5 = apArg1->m0->m8;
                value6 = apArg1->m0;
                apArg1->m0->m8 = (Object3*)apArg1->m0->m8->m8;
                value6->m0 = value5->m0;
                value7 = value5->m0;
                value5->m8 = 0;
                result3 = BSSimpleList_dtor(value5);
                if (DAT_1438cce00 != 2)
                {
                    result4 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                result5 = MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                continue;
            }
            value11 = apArg1->m0->m8;
            value12 = apArg1->m0;
            apArg1->m0->m0 = 0;
        } while (1);
        L_c4: ;
        value17 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            value13 = apArg1->m0;
            result6 = BSSimpleList_dtor(apArg1->m0);
            if (DAT_1438cce00 != 2)
            {
                result7 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            result8 = MemoryManager_Deallocate(DAT_1438cc980, value13, 0);
            value17 = value13;
        }
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_141b4f5b0

// @f4 0x141b4f6d0
// FileFinder::Exist   filefinder.cpp:270
namespace f4m_141b4f6e0 {
int FileFinder_LookForFile(void* context, const char* path, uint32_t flags, uint32_t limit);

int FileFinder_Exist(void* context, const char* path, char* resolved, uint32_t flags, uint32_t limit)
{
    if (!path || !*path)
        return 0;

    if (limit == 0xFFFFFFFF)
        limit = 0xFFFF;

    const char* start = path;
    if (path[1] == ':') {
        flags |= 5;
    } else if (path[0] == '.' && path[1] == '\\') {
        flags |= 4;
        start = path + 2;
    }

    char buffer[260];
    if (*start == '\\')
        strcpy_s(buffer, sizeof(buffer), start + 1);
    else
        strcpy_s(buffer, sizeof(buffer), start);

    int result = FileFinder_LookForFile(context, buffer, flags, limit);
    if (result == 0) {
        if (resolved)
            *resolved = '\0';
    } else if (resolved) {
        strcpy_s(resolved, 260, buffer);
    }
    return result;
}
}   // namespace f4m_141b4f6e0

// @f4 0x141b4f920
// FileFinder::GetFileTime   filefinder.cpp:709
namespace f4m_141b4f930 {
struct Target_141b4f930;
// A handle written by the query.
struct Handle_141b4f930
{
    void* value;
};

void FileFinder_PlatformGetFileTime(Target_141b4f930* target, Handle_141b4f930* out);

struct Entry_141b4f930
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object_141b4f930;
Entry_141b4f930* ArchiveManager_GetArchiveForFile(Object_141b4f930* object, int key);

struct Object_141b4f930
{
    void FileFinder_GetFileTime(Handle_141b4f930* out);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the default entry (0xffff) target (or this object's own) for it.
void Object_141b4f930::FileFinder_GetFileTime(Handle_141b4f930* out)
{
    *out = Handle_141b4f930();
    Entry_141b4f930* entry = ArchiveManager_GetArchiveForFile(this, 0xffff);
    Target_141b4f930* target = entry ? (Target_141b4f930*)entry->target : (Target_141b4f930*)this->target;
    FileFinder_PlatformGetFileTime(target, out);
}
}   // namespace f4m_141b4f930

// @f4 0x141b4f970
// FileFinder::GetFileTime   filefinder.cpp:717
namespace f4m_141b4f980 {
struct Target_141b4f980;
// A handle written by the query.
struct Handle_141b4f980
{
    void* value;
};

void FileFinder_PlatformGetFileTime(Target_141b4f980* target, Handle_141b4f980* out);

struct Entry_141b4f980
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object_141b4f980;
Entry_141b4f980* ArchiveManager_GetArchiveForFile(Object_141b4f980* object, int key);

struct Object_141b4f980
{
    void FileFinder_GetFileTime_2(Handle_141b4f980* out, int key);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the entry's target (or this object's own) for it.
void Object_141b4f980::FileFinder_GetFileTime_2(Handle_141b4f980* out, int key)
{
    *out = Handle_141b4f980();
    Entry_141b4f980* entry = ArchiveManager_GetArchiveForFile(this, key);
    Target_141b4f980* target = entry ? (Target_141b4f980*)entry->target : (Target_141b4f980*)this->target;
    FileFinder_PlatformGetFileTime(target, out);
}
}   // namespace f4m_141b4f980

// @f4 0x141b4f9c0
// FileFinder::CombineFileNames   filefinder.cpp:730
namespace f4m_141b4f9d0 {
class FileFinder {
public:
    static void CombineFileNames(char* apBase, char* apAddition, char* apOutput);
};

// src: PC_PDB_2019 0x141b4f9d0
void FileFinder::CombineFileNames(char* apBase, char* apAddition, char* apOutput)
{
    char pdirectory[260];
    *apOutput = 0;
    _splitpath_s(apBase, 0, 0, pdirectory, 260, 0, 0, 0, 0);
    size_t len = strlen(pdirectory);
    if (pdirectory[len - 1] == '\\')
        pdirectory[len - 1] = 0;
    if (strncmp(apAddition, "..\\", 3) == 0) {
        do {
            char* p = pdirectory;
            for (size_t i = strlen(pdirectory) - 1; i != 0; i--) {
                if (pdirectory[i] == '\\') {
                    p = pdirectory + i;
                    break;
                }
            }
            if (p) {
                *p = 0;
                apAddition += 3;
            } else {
                pdirectory[0] = 0;
            }
        } while (strncmp(apAddition, "..\\", 3) == 0);
        strcat_s(apOutput, 260, pdirectory);
        strcat_s(apOutput, 260, "\\");
        strcat_s(apOutput, 260, apAddition);
    } else {
        strcpy_s(apOutput, 260, apAddition);
    }
}
}   // namespace f4m_141b4f9d0

// @f4 0x141b4fb40
// FileFinder::LookForFile   filefinder.cpp:458
namespace f4m_141b4fb50 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

enum ARCHIVE_TYPE
{
};

class ArchiveManager
{
public:
    static bool FindFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern bool ArchiveManager_bUseArchives;   // unnamed global flag (meaning unknown)
extern bool ArchiveManager_bInvalidateOlderFiles;   // unnamed global flag (meaning unknown)

class FileFinder
{
public:
    enum FILE_LOCATION
    {
        kNotFound = 0,      // guess
        kOnDisk = 1,        // guess
        kInArchive = 2      // guess
    };

protected:
    FILE_LOCATION LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    bool SearchCWD(int aiFlags, int aiArchiveType);
    bool SearchAlternateSubdirectories(int aiFlags, int aiArchiveType);

    BSTArray<const char*, BSTArrayHeapAllocator> PathA;
};

// src: PC_PDB_2019 0x141b4fb50
FileFinder::FILE_LOCATION FileFinder::LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType)
{
    if (!(aiFlags & 1) && ArchiveManager::FindFile(apFilePath, (ARCHIVE_TYPE)aiArchiveType))
        return kInArchive;

    if (!ArchiveManager_bUseArchives || ArchiveManager_bInvalidateOlderFiles)
        aiFlags = 0;

    if (SearchCWD(aiFlags, aiArchiveType) && _access(apFilePath, 0) != -1)
        return kOnDisk;

    if (SearchAlternateSubdirectories(aiFlags, aiArchiveType))
    {
        unsigned int count = PathA.size;
        for (unsigned int i = 0; i < count; ++i)
        {
            const char* pname = static_cast<const char**>(PathA.data)[i];
            if (pname && _strnicmp(apFilePath, pname, strlen(pname)))
            {
                char fullPath[260];   // a real path buffer (MAX_PATH)
                strcpy_s(fullPath, sizeof(fullPath), pname);
                strcat_s(fullPath, sizeof(fullPath), apFilePath);
                if (_access(fullPath, 0) != -1)
                {
                    strcpy_s(apFilePath, sizeof(fullPath), fullPath);
                    return kOnDisk;
                }
            }
        }
    }
    return kNotFound;
}
}   // namespace f4m_141b4fb50

// @f4 0x141b4fca0
// BSTArray<char const *,BSTArrayHeapAllocator>::Add<char *>   bstarray.inl:629
namespace f4m_141b4fcb0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141b4fcb0

// @f4 0x141b4fd00
// AllocateSufficient<BSFixedString,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_141b4fd10 {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFixedStringArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 8  /* sizeof(BSFixedString) */);
    }
}
}   // namespace f4m_141b4fd10

// @f4 0x141b4fd70
// BSTArray<char const *,BSTArrayHeapAllocator>::BSTArray<char const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b4fd80 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141b4fd80

// @f4 0x141b4fd90
// BSSimpleList<char const *>::~BSSimpleList<char const *>   bssimplelist.inl:40
namespace f4m_141b4fda0 {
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
}   // namespace f4m_141b4fda0

// @f4 0x141b4fe30
// BSTArray<char const *,BSTArrayHeapAllocator>::~BSTArray<char const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b4fe40 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b4fe40

// @f4 0x141b4fe80
// BSSimpleList<char const *>::`scalar deleting destructor'
namespace f4m_141b4fe90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSimpleList_dtor(void*, int);

void* BSSimpleList_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSimpleList_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b4fe90

// @f4 0x141b4fee0
// BSTArray<char const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b4fef0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArray::BSTArray_AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace f4m_141b4fef0

// @f4 0x141b4ff30
// BSTArray<char const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b4ff40 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointerEntries : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear(BSTArrayOfPointerEntries* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141b4ff40

// @f4 0x141b4ff90
// BSTArray<char const *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b4ffa0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141b4ffa0

// @f4 0x141b4fff0
// BSSimpleList<char const *>::RemoveAll   bssimplelist.inl:19
namespace f4m_141b50000 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_141b50000

// @f4 0x141b50080
// BSTArray<char const *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b50090 {
// Removes count items from index on in an array of pointers without keeping the order: the gap is filled from
// the end of the array.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void ItemArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t after = items.size - index - count;
    uint32_t moved = after < count ? after : count;
    items.MoveItems(allocator.data, index, items.size - moved, moved, sizeof(Item*));
    items.size -= count;
}
}   // namespace f4m_141b50090

// @f4 0x141b500e0
// BSSimpleList<char const *>::RemoveHead   bssimplelist.inl:190
namespace f4m_141b500f0 {
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void BSSimpleList_RemoveHead(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_141b500f0

// @f4 0x141b50160
// FileFinder::_RemovePath   filefinder.h:183
namespace f4m_141b50170 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct PointerArray_141b50170
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    void FileFinder_RemovePath(uint32_t index);
};

// Frees the element's memory and removes it from the array, keeping the order.
void PointerArray_141b50170::FileFinder_RemovePath(uint32_t index)
{
    void* memory = data[index];
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    uint32_t size = base.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;
    base.MoveItems(data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace f4m_141b50170
