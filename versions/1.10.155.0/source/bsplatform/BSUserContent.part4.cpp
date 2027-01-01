#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"
#include <intrin.h>
#include <stdlib.h>
#include <cassert>
#include <type_traits>
#include <vector>
#include "Setting.h"

// @f4 0x14256cc40
// BSPlatform::BSUserContent::ReleaseNote::SetReleaseNote   bsusercontent.cpp:683
namespace f4m_14256cc50 {
// BSPlatform::BSUserContent::ReleaseNote::SetReleaseNote  // src: PDB 1.10.155

// A string in the platform's release-note record: dynamic storage is described
// by the first/end pointers, and short content lives in the inline buffer.
struct UgcString  // src: PDB 1.10.155
{
    char* m_first;        // dynamicBuffer._Myfirst
    char* m_last;         // dynamicBuffer end of used storage
    char* m_end;          // dynamicBuffer._Myend
    char* m_capacity;     // dynamicBuffer end of allocated storage
    char m_buffer[0x10];  // inline buffer
};

struct UgcReleaseNote  // src: PDB 1.10.155
{
    UgcString m_id;           // 0x000
    int m_version;            // 0x030
    char m_pad034[4];         // 0x034
    UgcString m_versionName;  // 0x038
    char m_pad068[0x10];      // 0x068
    UgcString m_description;  // 0x078
    char m_pad0a8[0x1f8];     // 0x0a8
    UgcString m_published;    // 0x2a0
    char m_pad2d0[0x18];      // 0x2d0
    UgcString m_updated;      // 0x2e8
};

struct ReleaseNoteString
{
    char* m_data;
    char m_inline[8];
};

struct ReleaseNote  // src: PDB 1.10.155
{
    ReleaseNoteString sDescription;  // 0x00
    ReleaseNoteString sVersionName;  // 0x10
    ReleaseNoteString sPublished;    // 0x20
    ReleaseNoteString sUpdated;      // 0x30
    ReleaseNoteString sId;           // 0x40
    int iVersion;                    // 0x50
};

void BSStringT_Set(void* destination, const char* source, int count);
void BSUserContent_ReleaseNote_Clear(ReleaseNote* note);

void BSUserContent_ReleaseNote_SetReleaseNote(ReleaseNote* note, const UgcReleaseNote* releaseNote)
{
    BSUserContent_ReleaseNote_Clear(note);

    const char* text = releaseNote->m_description.m_first;
    if (releaseNote->m_description.m_end == text)
        text = releaseNote->m_description.m_buffer;
    BSStringT_Set(&note->sDescription, text, 0);

    text = releaseNote->m_versionName.m_first;
    if (releaseNote->m_versionName.m_end == text)
        text = releaseNote->m_versionName.m_buffer;
    BSStringT_Set(&note->sVersionName, text, 0);

    text = releaseNote->m_published.m_first;
    if (releaseNote->m_published.m_end == text)
        text = releaseNote->m_published.m_buffer;
    BSStringT_Set(&note->sPublished, text, 0);

    text = releaseNote->m_updated.m_first;
    if (releaseNote->m_updated.m_end == text)
        text = releaseNote->m_updated.m_buffer;
    BSStringT_Set(&note->sUpdated, text, 0);

    text = releaseNote->m_id.m_first;
    if (releaseNote->m_id.m_end == text)
        text = releaseNote->m_id.m_buffer;
    BSStringT_Set(&note->sId, text, 0);

    note->iVersion = releaseNote->m_version;
}
}   // namespace f4m_14256cc50

// @f4 0x14256cd10
// BSPlatform::BSUserContent::ReleaseNote::Clear   bsusercontent.cpp:699
namespace f4m_14256cd20 {
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t BSUserContent_ReleaseNote_Clear(uint64_t arg1)
{
    BSStringT_Set(arg1, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    BSStringT_Set(arg1 + 0x10, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    BSStringT_Set(arg1 + 0x20, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    BSStringT_Set(arg1 + 0x30, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t callResult5 = BSStringT_Set(arg1 + 0x40, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    return callResult5;
}
}   // namespace f4m_14256cd20

// @f4 0x14256cd90
// BSPlatform::BSUserContent::BSUserContent   bsusercontent.cpp:54
namespace f4m_14256cda0 {
extern const char DAT_142c4bb83[];
class DynamicMemoryManagementPol;
template<class T,int N,class P> class BSStringT {
    T* data; unsigned short size,capacity;
public:
    bool Set(const T*,size_t);
    BSStringT(const T* initial=DAT_142c4bb83):data(0),size(0),capacity(0){ Set(initial,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct ArrayStorage : BSTArrayHeapAllocator {
    ArrayStorage(){ BSTArrayHeapAllocator_ctor(this); } ~ArrayStorage(){ BSTArrayHeapAllocator_dtor(this); }
};
struct ArrayCount : BSTArrayBase {
    ArrayCount(){ BSTArrayBase_ctor(this); } ~ArrayCount(){ BSTArrayBase_dtor(this); }
};
template<class T> class BSTArray : ArrayStorage, ArrayCount { public: ~BSTArray(); };
namespace BSPlatform {
struct BNetImage { BSString url; union { unsigned long long dims; struct { unsigned width, height; }; }; BNetImage():url(DAT_142c4bb83), dims(0) {} };
enum BNetPlatform : int;
class BSUserContent {
    bool bIsBrief;
    BSString sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId; bool bIsPublished,bIsPublic,bIsWIP;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion; uint64_t uiFileSize; float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    enum DLC : int; struct ReleaseNote;
    BSTArray<BNetImage> DetailedImages; BSTArray<BNetPlatform> Platforms;
    BSTArray<BSString> Categories,RequiredMods; BSTArray<DLC> RequiredDLC; BSTArray<ReleaseNote> ReleaseNotes;
public: BSUserContent();
};
// src: PC_PDB_2019 0x14256cda0
BSUserContent::BSUserContent():bIsBrief(false),iContentId(0),iEntitlementId(0),bIsPublished(false),bIsPublic(false),bIsWIP(false),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),fRating(0),iRatingCount(0),iViewCount(0),iLikeCount(0),iFollowerCount(0),iTotalDownloadCount(0),iWeekDownloadCount(0),PreviewImage(),sTitle(DAT_142c4bb83),sDescription(DAT_142c4bb83),sAuthorName(DAT_142c4bb83),sAuthorId(DAT_142c4bb83),sContentId(DAT_142c4bb83),sLastUpdated(DAT_142c4bb83) {}
}
}   // namespace f4m_14256cda0

// @f4 0x14256cf90
// BSPlatform::BSUserContent::BSUserContent   bsusercontent.cpp:85
namespace f4m_14256cfa0 {
struct Content;
struct BSPlatform_BSUserContent_ctor;

extern const char DAT_142c4bb83[];

bool BSStringT_Set(void*, const char*, uint64_t);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSPlatform_BSUserContent_SetContent(BSPlatform_BSUserContent_ctor*, const Content&);

struct Text
{
    char* data;
    uint32_t sizeInfo;

    Text() : data(0), sizeInfo(0)
    {
        BSStringT_Set(this, DAT_142c4bb83, 0);
    }

    ~Text();
};

struct Detail
{
    char* data;
    uint32_t sizeInfo;
    uint8_t padc[0x4];
    void* value;

    Detail() : data(0), sizeInfo(0)
    {
        BSStringT_Set(this, DAT_142c4bb83, 0);
        value = 0;
    }

    ~Detail();
};

struct ContentStorage
{
    void* data;
    uint32_t capacity;

    ContentStorage()
    {
        BSTArrayHeapAllocator_ctor(this);
    }

    ~ContentStorage();
};

struct ContentCount
{
    uint32_t size;

    ContentCount()
    {
        BSTArrayBase_ctor(this);
    }
};

template <int kPart>
struct ContentList
{
    ContentStorage storage;
    ContentCount count;

    ContentList() : storage(), count()
    {
    }

    ~ContentList();
};

struct BSPlatform_BSUserContent_ctor
{
    bool ready;
    Text name;
    Text title;
    Text description;
    Text author;
    Text category;
    uint64_t flags;
    uint16_t version;
    uint8_t status;
    Text tag;
    int64_t identifier;
    int32_t index;
    void* first;
    void* second;
    void* third;
    void* fourth;
    uint32_t count;
    Detail detail;
    ContentList<0> files;
    ContentList<1> images;
    ContentList<2> links;
    ContentList<3> requirements;
    ContentList<4> entries;
    ContentList<5> records;

    BSPlatform_BSUserContent_ctor(const Content& content);
};

BSPlatform_BSUserContent_ctor::BSPlatform_BSUserContent_ctor(const Content& content)
    : ready(false),
      name(),
      title(),
      description(),
      author(),
      category(),
      flags(0),
      version(0),
      status(0),
      tag(),
      identifier(-1),
      index(-1),
      first(0),
      second(0),
      third(0),
      fourth(0),
      count(0),
      detail(),
      files(),
      images(),
      links(),
      requirements(),
      entries(),
      records()
{
    BSPlatform_BSUserContent_SetContent(this, content);
}
}   // namespace f4m_14256cfa0

// @f4 0x14256d1a0
// BSPlatform::BSUserContent::IsDownloadable   bsusercontent.cpp:94
namespace f4m_14256d1b0 {
// A user-content record: two identifiers and the size of the file behind it.
struct ContentInfo
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    int32_t projectId;   // 0x78
    int32_t branchId;    // 0x7c
    uint64_t unk080;     // 0x80
    uint64_t fileSize;   // 0x88
};

// True when both identifiers are set and the content has a file behind it.
bool BSPlatform_BSUserContent_IsDownloadable(ContentInfo* info)
{
    bool valid = false;
    if (info->projectId != -1 && info->branchId != -1)
    {
        if (info->fileSize > 0)
            valid = true;
    }
    return valid;
}
}   // namespace f4m_14256d1b0

// @f4 0x14256d1d0
// BSPlatform::BSUserContent::SetContentIdString   bsusercontent.cpp:110
namespace f4m_14256d1e0 {
extern "C" void BSStringT_Set(void* self, const char* str, uint32_t flags);
extern "C" void* imp_strtoi64;
extern "C" char DAT_142c4bb83;

struct Cls_14256d1e0 {
    uint8_t unk00[0x48];
    uint8_t unk48[0x10];
    uint32_t unk58;
};

extern "C" void BSPlatform_BSUserContent_SetContentIdString(Cls_14256d1e0* self, const char* str)
{
    if (str != nullptr && *str != 0) {
        BSStringT_Set(&self->unk48, str, 0);
        typedef long long (__cdecl *StrToI64Fn)(const char*, char**, int);
        self->unk58 = static_cast<uint32_t>(
            reinterpret_cast<StrToI64Fn>(imp_strtoi64)(str, nullptr, 10));
        return;
    }
    BSStringT_Set(&self->unk48, &DAT_142c4bb83, 0);
    self->unk58 = 0;
}
}   // namespace f4m_14256d1e0

// @f4 0x14256d240
// BSPlatform::BSUserContent::AddPlatform   bsusercontent.cpp:230
namespace f4m_14256d250 {
// Platform values used by the content system.  src: PDB 1.10.155
enum BNetPlatform_ap : int;

struct BSTArrayAllocatorFunctor_ap {
    void* vftable;
    void* allocator;
};

struct BSTArrayBase_ap {
    uint32_t size;
};

struct PlatformArray_ap {
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t pad[4];
};

struct Iterator_ap {
    BNetPlatform_ap* pCurrent;
};

extern "C" {
extern const unsigned char DAT_142c4a948[];
Iterator_ap* BSTArray_begin(PlatformArray_ap* array, Iterator_ap* result);
Iterator_ap* BSTArray_end(PlatformArray_ap* array, Iterator_ap* result);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase_ap* base, BSTArrayAllocatorFunctor_ap* functor, uint32_t capacity, uint32_t itemSize);
}

struct BSUserContent_ap {
    uint8_t pad[0xE0];
    PlatformArray_ap Platforms;
};

// src: PC_PDB_2019 0x14256d250
void BSPlatform_BSUserContent_AddPlatform(BSUserContent_ap* self, BNetPlatform_ap aPlatform)
{
    try {
        PlatformArray_ap* platforms = &self->Platforms;

        Iterator_ap it;
        Iterator_ap result;
        BSTArray_begin(platforms, &it);
        Iterator_ap* endIt = BSTArray_end(platforms, &result);

        BNetPlatform_ap* current = it.pCurrent;
        bool hasElements = (current != endIt->pCurrent);
        if (hasElements) {
            for (;;) {
                if (*current == aPlatform)
                    return;
                ++current;
                endIt = BSTArray_end(platforms, &result);
                bool stillHas = (current != endIt->pCurrent);
                if (!stillHas)
                    break;
            }
        }

        BSTArrayAllocatorFunctor_ap functor;
        functor.vftable = (void*)DAT_142c4a948;
        functor.allocator = platforms;
        uint32_t index = BSTArrayBase_AddUninitialized((BSTArrayBase_ap*)((char*)platforms + 0x10), &functor,
                                       platforms->capacity, 4);
        __nop();
        if (index != (uint32_t)-1) {
            uint32_t* where = (uint32_t*)platforms->data + index;
            if (where != nullptr)
                *where = aPlatform;
        }
    } catch (...) {
    }
}
}   // namespace f4m_14256d250

// @f4 0x14256d310
// BSPlatform::BSUserContent::RemovePlatform   bsusercontent.cpp:253
namespace f4m_14256d320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

void BSTArray_RemoveAt(void*, void*, void*);
void BSTArray_begin(void*, void*);
Object2* BSTArray_end(void*, void*);

void BSPlatform_BSUserContent_RemovePlatform(Object* apArg1, int apArg2)
{
    void* tmp;
    __int64 tmp2;
    void* value3;
    void* value;
    Object3* cur;
    BSTArray_begin(&apArg1->me0, &tmp);
    value3 = tmp;
    if ((void*)tmp != (void*)((BSTArray_end(&apArg1->me0, &tmp2))->m0))
    {
        value = tmp;
        cur = (Object3*)value;
        do
        {
            if (cur->m0 == apArg2)
            {
                goto L_6a;
            }
            cur = (Object3*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)((BSTArray_end(&apArg1->me0, &tmp2))->m0));
        return;
        L_6a: ;
        tmp = cur;
        BSTArray_RemoveAt(&apArg1->me0, &tmp2, &tmp);
        value3 = cur;
    }
}
}   // namespace f4m_14256d320

// @f4 0x14256d3a0
// BSPlatform::BSUserContent::GetPlatforms   bsusercontent.cpp:269
namespace f4m_14256d3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void BSTArray_CopyTo(void*);

void BSPlatform_BSUserContent_GetPlatforms(Object* apArg1)
{
    BSTArray_CopyTo(&apArg1->me0);
}
}   // namespace f4m_14256d3b0

// @f4 0x14256d3c0
// BSPlatform::BSUserContent::ClearPlatforms   bsusercontent.cpp:277
namespace f4m_14256d3d0 {
struct Array_14256d3d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0xE0 and empties it, when it has a block.
void BSPlatform_BSUserContent_ClearPlatforms(char* object)
{
    Array_14256d3d0* array = reinterpret_cast<Array_14256d3d0*>(object + 0xE0);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_14256d3d0

// @f4 0x14256d3f0
// BSPlatform::BSUserContent::AddCategory   bsusercontent.cpp:286
namespace f4m_14256d400 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256d400
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256d400
{
    char unknown[1];
};

void BSTArray_begin_2(List_14256d400* list, Entry_14256d400** begin);
Entry_14256d400** BSTArray_end_2(List_14256d400* list, Entry_14256d400** end);
void BSTArray_Add(List_14256d400* list, const char* name);

class Registry_14256d400
{
public:
    void BSPlatform_BSUserContent_AddCategory(const char* name);

    char pad00[0xf8];
    List_14256d400 names;               // 0xf8
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256d400::BSPlatform_BSUserContent_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry_14256d400* first;
        Entry_14256d400* end;
        BSTArray_begin_2(&names, &first);
        Entry_14256d400** last = BSTArray_end_2(&names, &end);
        Entry_14256d400* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_2(&names, &end);
        }
        BSTArray_Add(&names, name);
    }
}
}   // namespace f4m_14256d400

// @f4 0x14256d4a0
// BSPlatform::BSUserContent::RemoveCategory   bsusercontent.cpp:312
namespace f4m_14256d4b0 {
// src: PC_PDB_2019 0x14256d4b0

// One engine string: the character block and the allocator that owns it.
class BSString
{
public:
    char const* c_str() const { return pData ? pData : ""; }

    char* pData;        // 0x00
    char* pAllocator;   // 0x08
};

// Walks a BSTArray element by element.
template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;        // 0x00
};

// A dynamic array of the engine: the heap block, the element count and the operations the game binds to it.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    BSTArrayIterator<T> BSTArray_begin_2();
    BSTArrayIterator<T> BSTArray_end_2();
    BSTArrayIterator<T> BSTArray_RemoveAt_2(BSTArrayIterator<T> const& arWhere);

    Allocator allocator;
};

class BNetImage
{
public:
    void* pData;
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipCount;
};

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        void RemoveCategory(char const* apCategory);

        bool bIsBrief;                                              // 0x000
        BSString sTitle;                                            // 0x008
        BSString sDescription;                                      // 0x018
        BSString sAuthorName;                                       // 0x028
        BSString sAuthorId;                                         // 0x038
        BSString sContentId;                                        // 0x048
        int iContentId;                                             // 0x058
        int iEntitlementId;                                         // 0x05c
        bool bIsPublished;                                          // 0x060
        bool bIsPublic;                                             // 0x061
        bool bIsWIP;                                                // 0x062
        BSString sLastUpdated;                                      // 0x068
        int iProjectId;                                             // 0x078
        int iBranchId;                                              // 0x07c
        int iVersion;                                               // 0x080
        unsigned __int64 uiFileSize;                                // 0x088
        float fRating;                                              // 0x090
        int iRatingCount;                                           // 0x094
        int iViewCount;                                             // 0x098
        int iLikeCount;                                             // 0x09c
        int iFollowerCount;                                         // 0x0a0
        int iTotalDownloadCount;                                    // 0x0a4
        int iWeekDownloadCount;                                     // 0x0a8
        BNetImage PreviewImage;                                     // 0x0b0
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;   // 0x0c8
        BSTArray<int, BSTArrayHeapAllocator> Platforms;              // 0x0e0
        BSTArray<BSString, BSTArrayHeapAllocator> Categories;        // 0x0f8
        BSTArray<BSString, BSTArrayHeapAllocator> RequiredMods;      // 0x110
        BSTArray<int, BSTArrayHeapAllocator> RequiredDLC;            // 0x128
        BSTArray<BNetImage, BSTArrayHeapAllocator> ReleaseNotes;     // 0x140
    };
}

void BSPlatform::BSUserContent::RemoveCategory(char const* apCategory)
{
    if (!apCategory || !*apCategory)
        return;

    BSTArrayIterator<BSString> it = Categories.BSTArray_begin_2();
    if (it.pCurrent != Categories.BSTArray_end_2().pCurrent)
    {
        BSString* pCategory = it.pCurrent;
        for (;;)
        {
            if (_stricmp(pCategory->c_str(), apCategory) == 0)
            {
                it.pCurrent = pCategory;
                Categories.BSTArray_RemoveAt_2(it);
                return;
            }
            ++pCategory;
            if (pCategory == Categories.BSTArray_end_2().pCurrent)
                break;
        }
    }
}
}   // namespace f4m_14256d4b0

// @f4 0x14256d560
// BSPlatform::BSUserContent::GetCategories   bsusercontent.cpp:331
namespace f4m_14256d570 {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};

void BSTArray_CopyTo_2(void*);

void BSPlatform_BSUserContent_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_2(&apArg1->mf8);
}
}   // namespace f4m_14256d570

// @f4 0x14256d580
// BSPlatform::BSUserContent::ClearCategories   bsusercontent.cpp:339
namespace f4m_14256d590 {
void op_delete_array(void* object);

struct Entry_14256d590
{
    ~Entry_14256d590()
    {
        if (object)
        {
            op_delete_array(object);
            object = 0;
        }
    }

    void* object;       // 0x00
    void* extra;        // 0x08
};

class PointerArray_14256d590 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10
};

class Owner_14256d590
{
public:
    void BSPlatform_BSUserContent_ClearCategories();

    char pad000[0xf8];
    PointerArray_14256d590 entries;     // 0xf8
};

void Owner_14256d590::BSPlatform_BSUserContent_ClearCategories()
{
    PointerArray_14256d590* arr = &entries;
    Entry_14256d590* element = (Entry_14256d590*)arr->data;
    if (element)
    {
        uint32_t count = arr->base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Entry_14256d590();
        arr->Deallocate();
        arr->base.size = 0;
    }
}
}   // namespace f4m_14256d590

// @f4 0x14256d5f0
// BSPlatform::BSUserContent::AddRequiredMod   bsusercontent.cpp:348
namespace f4m_14256d600 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* first, const char* second);

// One named entry of the name table.  src: reasoned name
struct NameEntry
{
    const char* m_pName;  // 0x00
    uint64_t m_uField08;  // 0x08
};

// An iterator over the name table.  src: reasoned name
struct NameIterator
{
    NameEntry* m_pEntry;

    NameIterator& operator++()
    {
        ++m_pEntry;
        return *this;
    }
};

// The name table at +0x110 of the owner.  src: reasoned name
struct NameTable
{
    NameEntry* m_pData;     // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uField0c;    // 0x0c
    uint32_t m_uSize;       // 0x10

    NameIterator* BSTArray_begin_2(NameIterator* out);
    NameIterator* BSTArray_end_2(NameIterator* out);
};

// The owner of the name table.  src: reasoned name
struct NameTableOwner
{
    uint8_t m_auGap00[0x110];
    NameTable m_kTable;  // 0x110
};

extern "C" void BSTArray_Add(NameTable* table, const char* name);

// src: reasoned name — registers a name unless the table already holds it.
void BSPlatform_BSUserContent_AddRequiredMod(NameTableOwner* self, const char* name)
{
    if (!name || !*name)
        return;

    NameTable* table = &self->m_kTable;
    NameIterator temp;
    table->BSTArray_begin_2(&temp);

    NameIterator end;
    NameIterator* stop = table->BSTArray_end_2(&end);
    NameIterator it = temp;
    while (it.m_pEntry != stop->m_pEntry)
    {
        const char* key = it.m_pEntry->m_pName;
        if (_stricmp(key ? key : "", name) == 0)
            return;
        ++it;
        stop = table->BSTArray_end_2(&end);
    }

    BSTArray_Add(table, name);
}
}   // namespace f4m_14256d600

// @f4 0x14256d6a0
// BSPlatform::BSUserContent::RemoveRequiredMod   bsusercontent.cpp:374
namespace f4m_14256d6b0 {
struct NameEntry {
    const char* name;
    uint64_t unk08;
};

struct NameIter {
    NameEntry* entry;
};

struct NameList {
    uint8_t state[0x10];
};

struct NameOwner {
    uint8_t pad[0x110];
    NameList names;         // +0x110
};

void BSTArray_begin_2(NameList* list, NameIter* out);
NameIter* BSTArray_end_2(NameList* list, NameIter* out);
void BSTArray_RemoveAt_2(NameList* list, NameIter* out, NameIter* position);

void BSPlatform_BSUserContent_RemoveRequiredMod(NameOwner* self, const char* name)
{
    if (!name || !*name)
        return;
    NameList* list = &self->names;
    NameIter pos;
    NameIter endTemp;
    BSTArray_begin_2(list, &pos);
    NameIter* last = BSTArray_end_2(list, &endTemp);
    NameEntry* cur = pos.entry;
    if (cur == last->entry)
        return;
    do {
        const char* text = cur->name;
        if (!text)
            text = "";
        if (_stricmp(text, name) == 0) {
            pos.entry = cur;
            BSTArray_RemoveAt_2(list, &endTemp, &pos);
            return;
        }
        ++cur;
    } while (cur != BSTArray_end_2(list, &endTemp)->entry);
}
}   // namespace f4m_14256d6b0

// @f4 0x14256d760
// BSPlatform::BSUserContent::GetRequiredMods   bsusercontent.cpp:393
namespace f4m_14256d770 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void BSTArray_CopyTo_2(void*);

void BSPlatform_BSUserContent_GetRequiredMods(Object* apArg1)
{
    BSTArray_CopyTo_2(&apArg1->m110);
}
}   // namespace f4m_14256d770

// @f4 0x14256d780
// BSPlatform::BSUserContent::ClearRequiredMods   bsusercontent.cpp:401
namespace f4m_14256d790 {
extern "C" void op_delete_array(void* ptr);

struct Element_14256d790 {
    void* ptr;
    uint64_t unk08;
};

struct Array_14256d790 {
    Element_14256d790* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSPlatform_BSUserContent_ClearRequiredMods(char* self)
{
    Array_14256d790* arr = reinterpret_cast<Array_14256d790*>(self + 0x110);
    Element_14256d790* data = arr->data;
    if (data != nullptr) {
        uint32_t size = arr->size;
        if (size != 0) {
            Element_14256d790* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    op_delete_array(obj);
                    p->ptr = nullptr;
                }
                ++p;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(arr)->Deallocate();
        arr->size = 0;
    }
}
}   // namespace f4m_14256d790

// @f4 0x14256d8c0
// BSPlatform::BSUserContent::RemoveRequiredDLC   bsusercontent.cpp:436
namespace f4m_14256d8d0 {
// An iterator over a list of 32-bit ids.
struct IdIterator14256d8d0 {
    uint32_t* item;
};

struct IdList14256d8d0;
// begin(), end() and erase(where) of the id list (out-of-line in the game).
IdIterator14256d8d0* BSTArray_begin_3(IdList14256d8d0* list, IdIterator14256d8d0* result);
IdIterator14256d8d0* BSTArray_end_3(IdList14256d8d0* list, IdIterator14256d8d0* result);
IdIterator14256d8d0* BSTArray_RemoveAt_3(IdList14256d8d0* list, IdIterator14256d8d0* result, IdIterator14256d8d0* where);

struct Owner14256d8d0 {
    char pad000[0x128];
    char ids[0x18];  // 128

    void BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t id);
};

// Remove the first occurrence of `id` from the id list (nothing for id 0).
void Owner14256d8d0::BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t id)
{
    if (id == 0)
    {
        return;
    }
    IdList14256d8d0* list = reinterpret_cast<IdList14256d8d0*>(ids);
    IdIterator14256d8d0 begin;
    BSTArray_begin_3(list, &begin);
    IdIterator14256d8d0 end;
    IdIterator14256d8d0* last = BSTArray_end_3(list, &end);
    uint32_t* item = begin.item;
    if (item == last->item)
    {
        return;
    }
    do
    {
        if (*item == id)
        {
            begin.item = item;
            BSTArray_RemoveAt_3(list, &end, &begin);
            return;
        }
        ++item;
    } while (item != BSTArray_end_3(list, &end)->item);
}
}   // namespace f4m_14256d8d0

// @f4 0x14256d960
// BSPlatform::BSUserContent::GetRequiredDLC   bsusercontent.cpp:455
namespace f4m_14256d970 {
struct Object;

struct Object
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
};

void BSTArray_CopyTo_3(void*);

void BSPlatform_BSUserContent_GetRequiredDLC(Object* apArg1)
{
    BSTArray_CopyTo_3(&apArg1->m128);
}
}   // namespace f4m_14256d970

// @f4 0x14256d980
// BSPlatform::BSUserContent::ClearRequiredDLC   bsusercontent.cpp:463
namespace f4m_14256d990 {
struct Array_14256d990 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0x128 and sets its size to 0, when it has a block.
void BSPlatform_BSUserContent_ClearRequiredDLC(char* object)
{
    Array_14256d990* array = reinterpret_cast<Array_14256d990*>(object + 0x128);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_14256d990

// @f4 0x14256d9b0
// BSPlatform::BSUserContent::GetDetailedImageURL   bsusercontent.cpp:129
namespace f4m_14256d9c0 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256d9c0 {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0xC8; the empty string for a missing name or an
// index past the count at +0xD8.
const char* BSPlatform_BSUserContent_GetDetailedImageURL(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        const char* entry = (*reinterpret_cast<Entry_14256d9c0**>(object + 0xC8))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256d9c0

// @f4 0x14256d9e0
// BSPlatform::BSUserContent::GetDetailedImageSize   bsusercontent.cpp:146
namespace f4m_14256d9f0 {
struct Entry_14256d9f0 {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0xC8, or null past the count at +0xD8.
void* BSPlatform_BSUserContent_GetDetailedImageSize(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        return (*reinterpret_cast<Entry_14256d9f0**>(object + 0xC8))[index].value;
    }
    return 0;
}
}   // namespace f4m_14256d9f0

// @f4 0x14256da10
// BSPlatform::BSUserContent::GetReleaseNoteDescription   bsusercontent.cpp:163
namespace f4m_14256da20 {
// A 0x58-byte table entry; only its name is read here.
struct NamedEntry {
    const char* name;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

struct NamedTable {

    const char* BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const;

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    NamedEntry* entries;
    void* unk148;
    uint32_t count;
};

// Returns the name of the entry at the index, or an empty string.
const char* NamedTable::BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const
{
    const char* result = "";
    if (index < count) {
        const NamedEntry& entry = entries[index];
        if (entry.name)
            result = entry.name;
    }
    return result;
}
}   // namespace f4m_14256da20

// @f4 0x14256da50
// BSPlatform::BSUserContent::GetReleaseNoteVersion   bsusercontent.cpp:180
namespace f4m_14256da60 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256da60 {
    void* key;
    void* data;
    const char* name;
    char rest[0x40];
};

// Returns the name (+0x10) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// name or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteVersion(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256da60**>(object + 0x140))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256da60

// @f4 0x14256da80
// BSPlatform::BSUserContent::GetReleaseNotePublishedDate   bsusercontent.cpp:197
namespace f4m_14256da90 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256da90 {
    void* key;
    void* data;
    void* value;
    void* extra;
    const char* label;
    char rest[0x30];
};

// Returns the label (+0x20) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// label or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNotePublishedDate(char* object, uint32_t index)
{
    const char* label = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256da90**>(object + 0x140))[index].label;
        if (entry) {
            label = entry;
        }
    }
    return label;
}
}   // namespace f4m_14256da90

// @f4 0x14256dab0
// BSPlatform::BSUserContent::GetReleaseNoteUpdatedDate   bsusercontent.cpp:214
namespace f4m_14256dac0 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256dac0 {
    void* key;
    void* data;
    void* value;
    void* extra;
    void* other;
    void* more;
    const char* text;
    char rest[0x20];
};

// Returns the text (+0x30) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for missing text
// or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate(char* object, uint32_t index)
{
    const char* text = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256dac0**>(object + 0x140))[index].text;
        if (entry) {
            text = entry;
        }
    }
    return text;
}
}   // namespace f4m_14256dac0

// @f4 0x14256e310
// BSPlatform::BSUserContent::Clear   bsusercontent.cpp:579
namespace f4m_14256e320 {
extern bool BSStringT_Set(void *, const char *, size_t);
extern void op_delete_array(void *) throw();
extern void BSPlatform_BSUserContent_ClearCategories(void *);
extern void BSPlatform_BSUserContent_ClearRequiredMods(void *);
extern const char DAT_142c4bb83[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_Set(this, DAT_142c4bb83, 0); }
  ~BSStringT() {
    if (pString) {
      op_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSUserContent {
public:
  struct ReleaseNote {
    ContentString text1, text2, text3, text4, text5;
    unsigned __int64 releaseData;
  };
  bool bIsBrief;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorId;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BSPlatform::BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<int> Platforms;
  BSTArray<ContentString> Categories;
  BSTArray<ContentString> RequiredMods;
  BSTArray<int> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
  void Clear();
};

// src: PC_PDB_2019 0x14256e320
void BSUserContent::Clear() {
  bIsBrief = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorId.clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  bIsPublished = false;
  bIsPublic = false;
  bIsWIP = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  fRating = 0;
  iRatingCount = 0;
  iViewCount = 0;
  iLikeCount = 0;
  iFollowerCount = 0;
  iTotalDownloadCount = 0;
  iWeekDownloadCount = 0;
  PreviewImage.clear();
  {
    BSTArray<BNetImage> &array = DetailedImages;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        BNetImage *item = static_cast<BNetImage *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~BNetImage();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
  Platforms.Clear();
  BSPlatform_BSUserContent_ClearCategories(this);
  BSPlatform_BSUserContent_ClearRequiredMods(this);
  RequiredDLC.Clear();
  {
    BSTArray<ReleaseNote> &array = ReleaseNotes;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        ReleaseNote *item = static_cast<ReleaseNote *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~ReleaseNote();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
}
} // namespace BSPlatform
}   // namespace f4m_14256e320

// @f4 0x14256e540
// BSPlatform::BSUserContent::operator=   bsusercontent.cpp:629
namespace f4m_14256e550 {
extern unsigned char DAT_142c4bb83[];
void BSStringT_Set(void*, const void*, uint64_t);
bool BSTArray_CopyTo_4(const void*, void*);
bool BSTArray_CopyTo(const void*, void*);
bool BSTArray_CopyTo_2(const void*, void*);
bool BSTArray_CopyTo_3(const void*, void*);
bool BSTArray_CopyTo_5(const void*, void*);

struct BSString
{
    const char* data;
    uint32_t len;
    uint32_t cap;

    const char* c_str() const
    {
        return data ? data : (const char*)DAT_142c4bb83;
    }

    BSString& operator=(const BSString& rhs)
    {
        BSStringT_Set(this, rhs.c_str(), 0);
        return *this;
    }
};

struct BNetImage
{
    BSString sUrl;
    uint64_t unk10;
};

struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSUserContent
{
    bool bIsBrief;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorId;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    bool bIsPublished;
    bool bIsPublic;
    bool bIsWIP;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount;
    int iViewCount;
    int iLikeCount;
    int iFollowerCount;
    int iTotalDownloadCount;
    int iWeekDownloadCount;
    BNetImage PreviewImage;
    Arr DetailedImages;
    Arr Platforms;
    Arr Categories;
    Arr RequiredMods;
    Arr RequiredDLC;
    Arr ReleaseNotes;

    BSUserContent& BSPlatform_BSUserContent_op_assign(const BSUserContent& rhs);
};

BSUserContent& BSUserContent::BSPlatform_BSUserContent_op_assign(const BSUserContent& rhs)
{
    if (this != &rhs)
    {
        bIsBrief = rhs.bIsBrief;
        sTitle = rhs.sTitle;
        sDescription = rhs.sDescription;
        sAuthorName = rhs.sAuthorName;
        sAuthorId = rhs.sAuthorId;
        sContentId = rhs.sContentId;
        iContentId = rhs.iContentId;
        iEntitlementId = rhs.iEntitlementId;
        bIsPublished = rhs.bIsPublished;
        bIsPublic = rhs.bIsPublic;
        bIsWIP = rhs.bIsWIP;
        sLastUpdated = rhs.sLastUpdated;
        iProjectId = rhs.iProjectId;
        iBranchId = rhs.iBranchId;
        iVersion = rhs.iVersion;
        uiFileSize = rhs.uiFileSize;
        fRating = rhs.fRating;
        iRatingCount = rhs.iRatingCount;
        iViewCount = rhs.iViewCount;
        iLikeCount = rhs.iLikeCount;
        iFollowerCount = rhs.iFollowerCount;
        iTotalDownloadCount = rhs.iTotalDownloadCount;
        iWeekDownloadCount = rhs.iWeekDownloadCount;
        PreviewImage = rhs.PreviewImage;
        BSTArray_CopyTo_4(&rhs.DetailedImages, &DetailedImages);
        BSTArray_CopyTo(&rhs.Platforms, &Platforms);
        BSTArray_CopyTo_2(&rhs.Categories, &Categories);
        BSTArray_CopyTo_2(&rhs.RequiredMods, &RequiredMods);
        BSTArray_CopyTo_3(&rhs.RequiredDLC, &RequiredDLC);
        BSTArray_CopyTo_5(&rhs.ReleaseNotes, &ReleaseNotes);
    }
    return *this;
}
}   // namespace f4m_14256e550

// @f4 0x14256e780
// BSPlatform::BSUserContent::ConvertDLC   bsusercontent.cpp:715
namespace f4m_14256e790 {
__declspec(dllimport) int __cdecl _stricmp(const char *s1, const char *s2);

extern const char DAT_1430371a8[];  // "automatron"
extern const char DAT_1430371b8[];  // "wasteland_workshop"
extern const char DAT_1430371d0[];  // "far_harbor"
extern const char DAT_1430371e0[];  // "contraptions"
extern const char DAT_1430371f0[];  // "vault-tec"
extern const char DAT_143037200[];  // "nuka-world"

struct BSUserContent;  // src: PDB 1.10.155

unsigned int __fastcall BSPlatform_BSUserContent_ConvertDLC(BSUserContent *restrict /*this*/, const char *apDLC)  // src: PDB 1.10.155 (BSPlatform::BSUserContent::ConvertDLC)
{
    unsigned int result = 0;
    if (apDLC != nullptr && *apDLC != 0)
    {
        if (_stricmp(apDLC, DAT_1430371a8) == 0)
            return 1;
        if (_stricmp(apDLC, DAT_1430371b8) == 0)
            return 2;
        if (_stricmp(apDLC, DAT_1430371d0) == 0)
            return 3;
        if (_stricmp(apDLC, DAT_1430371e0) == 0)
            return 4;
        if (_stricmp(apDLC, DAT_1430371f0) == 0)
            return 5;
        if (_stricmp(apDLC, DAT_143037200) == 0)
            result = 6;
    }
    return result;
}
}   // namespace f4m_14256e790

// @f4 0x14256e880
// BSPlatform::BSCreation::BSCreation   bsusercontent.cpp:776
namespace f4m_14256e890 {
class DynamicMemoryManagementPol;
template<class C,int Limit,class Policy> class BSStringT {
    C* data;
    unsigned short size,capacity;
public:
    bool Set(const C*,size_t);
    BSStringT(const C* text) : data(0),size(0),capacity(0) { Set(text,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase&);
template<class T> class ArrayStorage : public BSTArrayHeapAllocator {
public:
    ArrayStorage() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayStorage();
};
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public ArrayStorage<T> {
    BSTArrayBase entries;
public:
    BSTArray() { BSTArrayBase_ctor(entries); }
    ~BSTArray();
};
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetCurrentPlatform();
struct BNetImage {
    BSString url;
    unsigned width,height;
    BNetImage() : url(""), width(0),height(0) {}
};
class BSCreation {
    bool bIsBrief,bIsOwned,bIsBundle;
    BSString sTitle,sDescription,sAuthorName,sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString> Categories;
    BSString sContentId;
    int iContentId,iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished,bIsPublic;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    uint64_t uiFileSize;
    bool bOnSale;
    unsigned uiPriceId;
    uint64_t uiOriginalPrice,uiCurrentPrice;
public:
    BSCreation();
};
// src: PC_PDB_2019 0x14256e890
BSCreation::BSCreation() : bIsBrief(false),bIsOwned(false),bIsBundle(false),
    sTitle(""),sDescription(""),sAuthorName(""),sAuthorEmail(""),Platform(GetCurrentPlatform()),
    sContentId(""),iContentId(0),iEntitlementId(0),sCatalogItemId(""),bIsPublished(),
    bIsPublic(),sLastUpdated(""),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),
    bOnSale(),uiPriceId(0),uiOriginalPrice(0),uiCurrentPrice(0) {}
}
}   // namespace f4m_14256e890

// @f4 0x14256ea30
// BSPlatform::BSCreation::BSCreation   bsusercontent.cpp:807
namespace f4m_14256ea40 {
class DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) { Set("", 0); }
    ~BSStringT() { Set("", 0); }

    bool Set(const T* apString, unsigned __int64 auiMaxLength);

    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayBase::~BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// Stand-ins for the allocator and count base classes with their out-of-line constructors and destructors.
struct BSTArrayHeapAllocatorBase : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayCountBase : BSTArrayBase {
    BSTArrayCountBase() { BSTArrayBase_ctor(this); }
    ~BSTArrayCountBase() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorBase, public BSTArrayCountBase {
public:
    BSTArray() {}
};

namespace bnet {
class UgcContent;
}

namespace BSPlatform {

enum BNetPlatform {};
BNetPlatform GetCurrentPlatform();

struct BNetImage {
    BNetImage() : uiSize(0) {}
    BSString sUrl;
    unsigned __int64 uiSize;
};

class BSCreation {
public:
    BSCreation(const bnet::UgcContent& arContent);
    void SetCreation(const bnet::UgcContent& arContent);

    bool bIsBrief;
    bool bIsOwned;
    bool bIsBundle;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished;
    bool bIsPublic;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    unsigned __int64 uiFileSize;
    bool bOnSale;
    unsigned int uiPriceId;
    unsigned __int64 uiOriginalPrice;
    unsigned __int64 uiCurrentPrice;
};

// src: PC_PDB_2019 0x14256ea40
BSCreation::BSCreation(const bnet::UgcContent& arContent)
    : bIsBrief(false), bIsOwned(false), bIsBundle(false),
      Platform(GetCurrentPlatform()),
      iContentId(0), iEntitlementId(0),
      bIsPublished(false), bIsPublic(false),
      iProjectId(-1), iBranchId(-1), iVersion(-1),
      uiFileSize(0), bOnSale(false), uiPriceId(0),
      uiOriginalPrice(0), uiCurrentPrice(0) {
    SetCreation(arContent);
}

}  // namespace BSPlatform
}   // namespace f4m_14256ea40

// @f4 0x14256ebf0
// BSPlatform::BSCreation::GetDetailedImageURL   bsusercontent.cpp:817
namespace f4m_14256ec00 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256ec00 {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0x60; the empty string for a missing name or an
// index past the count at +0x70.
const char* BSPlatform_BSCreation_GetDetailedImageURL(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        const char* entry = (*reinterpret_cast<Entry_14256ec00**>(object + 0x60))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256ec00

// @f4 0x14256ec20
// BSPlatform::BSCreation::GetDetailedImageSize   bsusercontent.cpp:834
namespace f4m_14256ec30 {
struct Entry_14256ec30 {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0x60, or null past the count at +0x70.
void* BSPlatform_BSCreation_GetDetailedImageSize(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        return (*reinterpret_cast<Entry_14256ec30**>(object + 0x60))[index].value;
    }
    return 0;
}
}   // namespace f4m_14256ec30

// @f4 0x14256ec40
// BSPlatform::BSCreation::AddCategory   bsusercontent.cpp:850
namespace f4m_14256ec50 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256ec50
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256ec50
{
    char unknown[1];
};

void BSTArray_begin_2(List_14256ec50* list, Entry_14256ec50** begin);
Entry_14256ec50** BSTArray_end_2(List_14256ec50* list, Entry_14256ec50** end);
void BSTArray_Add(List_14256ec50* list, const char* name);

class Registry_14256ec50
{
public:
    void BSPlatform_BSCreation_AddCategory(const char* name);

    char pad00[0x80];
    List_14256ec50 names;               // 0x80
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256ec50::BSPlatform_BSCreation_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry_14256ec50* first;
        Entry_14256ec50* end;
        BSTArray_begin_2(&names, &first);
        Entry_14256ec50** last = BSTArray_end_2(&names, &end);
        Entry_14256ec50* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_2(&names, &end);
        }
        BSTArray_Add(&names, name);
    }
}
}   // namespace f4m_14256ec50

// @f4 0x14256ecf0
// BSPlatform::BSCreation::RemoveCategory   bsusercontent.cpp:876
namespace f4m_14256ed00 {
struct CategoryString_14256ed00 {
    char* text;        
    uint16_t length;   
    uint16_t capacity; 
    uint32_t unk0c;    
};

struct CategoriesArray_14256ed00 {
    uint64_t unk00; 
    uint64_t unk08; 
};

struct Creation_14256ed00 {
    uint64_t unk00; 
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
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    CategoriesArray_14256ed00 categories; 
};

void BSTArray_begin_2(CategoriesArray_14256ed00* array, CategoryString_14256ed00** beginOut);
CategoryString_14256ed00** BSTArray_end_2(CategoriesArray_14256ed00* array, CategoryString_14256ed00** endOut);
void BSTArray_RemoveAt_2(CategoriesArray_14256ed00* array, CategoryString_14256ed00** end, CategoryString_14256ed00** iter);

// src: PC_PDB_2019 0x14256ed00
void BSPlatform_BSCreation_RemoveCategory(Creation_14256ed00* creation, const char* category)
{
    if (!category || !*category)
        return;

    CategoriesArray_14256ed00* categories = &creation->categories;
    CategoryString_14256ed00* iterator;
    CategoryString_14256ed00* end;
    BSTArray_begin_2(categories, &iterator);
    CategoryString_14256ed00** endPtr = BSTArray_end_2(categories, &end);

    CategoryString_14256ed00* current = iterator;
    while (current != *endPtr) {
        char* text = current->text;
        if (_stricmp(text ? text : "", category) == 0) {
            iterator = current;
            BSTArray_RemoveAt_2(categories, &end, &iterator);
            return;
        }
        ++current;
        endPtr = BSTArray_end_2(categories, &end);
    }
}
}   // namespace f4m_14256ed00

// @f4 0x14256edb0
// BSPlatform::BSCreation::GetCategories   bsusercontent.cpp:895
namespace f4m_14256edc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTArray_CopyTo_2(void*);

void BSPlatform_BSCreation_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_2(&apArg1->m80);
}
}   // namespace f4m_14256edc0

// @f4 0x14256edc0
// BSPlatform::BSCreation::ClearCategories   bsusercontent.cpp:903
namespace f4m_14256edd0 {
void op_delete_array(void* block) throw();

struct BSStringT
{
    ~BSStringT() throw() { Free(); }
    void Free() throw() { if (pString) { op_delete_array(pString); pString = 0; } }
    char* pString;
    uint16_t sLen;
};

template <class T>
struct BSTArrayOf : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear() throw()
    {
        if (data)
        {
            T* items = (T*)data;
            for (uint32_t i = 0; i < size; i++)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
class BSCreation
{
public:
    void ClearCategories();
    char pad[0x80];
    BSTArrayOf<BSStringT> Categories;
};

// src: PC_PDB_2019 0x14256edd0
void BSCreation::ClearCategories()
{
    BSTArrayOf<BSStringT>* array = &Categories;
    BSStringT* items = (BSStringT*)array->data;
    if (items)
    {
        uint32_t n = array->size;
        if (n != 0)
        {
            size_t count = n;
            for (BSStringT* it = items; count != 0; --count, ++it)
                it->~BSStringT();
        }
        array->Deallocate();
        array->size = 0;
    }
}
}
}   // namespace f4m_14256edd0

// @f4 0x14256ee30
// BSPlatform::BSCreation::SetContentIdString   bsusercontent.cpp:912
namespace f4m_14256ee40 {
struct BSFixedString;
void BSStringT_Set(BSFixedString* string, const char* text, bool caseSensitive);

struct IntSetting {
    void BSPlatform_BSCreation_SetContentIdString(const char* text);

    uint8_t unk00[0x98];
    uint8_t name[0x10];
    int32_t value;
};

// Stores the text and its integer value.
void IntSetting::BSPlatform_BSCreation_SetContentIdString(const char* text) {
    if (text && *text) {
        BSStringT_Set(reinterpret_cast<BSFixedString*>(name), text, false);
        value = static_cast<int32_t>(_strtoi64(text, 0, 10));
    } else {
        BSStringT_Set(reinterpret_cast<BSFixedString*>(name), "", false);
        value = 0;
    }
}
}   // namespace f4m_14256ee40

// @f4 0x14256eeb0
// BSPlatform::BSCreation::IsDownloadable   bsusercontent.cpp:930
namespace f4m_14256eec0 {
struct Unknown
{
    uint8_t unknown000[0xd8];
    uint32_t unknown0d8;
    uint32_t unknown0dc;
    uint8_t unknown0e0[8];
    uint64_t unknown0e8;
};

bool BSPlatform_BSCreation_IsDownloadable(Unknown* object)
{
    bool result = false;
    if (object->unknown0d8 != -1 && object->unknown0dc != -1 && object->unknown0e8 > 0)
        result = true;
    return result;
}
}   // namespace f4m_14256eec0

// @f4 0x14256f2d0
// BSPlatform::BSCreation::Clear   bsusercontent.cpp:1036
namespace f4m_14256f2e0 {
extern bool BSStringT_Set(void *, const char *, size_t);
extern void op_delete_array(void *) throw();
extern const char DAT_142c4bb83[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_Set(this, DAT_142c4bb83, 0); }
  ~BSStringT() {
    if (pString) {
      op_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (unsigned i = 0; i < count; ++i)
          item[i].~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
enum BNetPlatform {
  BNET_PLATFORM_INVALID = -1
};
BNetPlatform GetCurrentPlatform();
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSCreation {
public:
  bool bIsBrief;
  bool bIsOwned;
  bool bIsBundle;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BNetPlatform Platform;
  BSTArray<ContentString> Categories;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  ContentString sCatalogItemId;
  bool bIsPublished;
  bool bIsPublic;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned int uiPriceId;
  unsigned __int64 uiOriginalPrice;
  unsigned __int64 uiCurrentPrice;
  void Clear();
};

// src: PC_PDB_2019 0x14256f2e0
void BSCreation::Clear() {
  bIsBrief = false;
  bIsOwned = false;
  bIsBundle = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorEmail.clear();
  PreviewImage.clear();
  DetailedImages.Clear();
  Platform = GetCurrentPlatform();
  Categories.Clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  sCatalogItemId.clear();
  bIsPublished = false;
  bIsPublic = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  bOnSale = false;
  uiPriceId = 0;
  uiOriginalPrice = 0;
  uiCurrentPrice = 0;
}
} // namespace BSPlatform
}   // namespace f4m_14256f2e0

// @f4 0x14256f490
// BSPlatform::BSCreation::operator=   bsusercontent.cpp:1080
namespace f4m_14256f4a0 {
// src: PDB 1.10.155 (function name; members, the string's and the array's members, the enum, parameter names)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    template <class DestItem, class DestHeapAllocator>
    bool CopyTo(BSTArray<DestItem, DestHeapAllocator>& arDest) const;

    const BSTArray& operator=(const BSTArray& arArray)
    {
        arArray.CopyTo(*this);
        return *this;
    }
};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation& operator=(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // Copies every field of another creation (a user-content entry of the Bethesda.net catalog) into this one.
    BSCreation& BSCreation::operator=(const BSCreation& rhs)
    {
        if (this != &rhs)
        {
            bIsBrief = rhs.bIsBrief;
            bIsOwned = rhs.bIsOwned;
            bIsBundle = rhs.bIsBundle;
            sTitle = rhs.sTitle;
            sDescription = rhs.sDescription;
            sAuthorName = rhs.sAuthorName;
            sAuthorEmail = rhs.sAuthorEmail;
            PreviewImage = rhs.PreviewImage;
            DetailedImages = rhs.DetailedImages;
            Platform = rhs.Platform;
            Categories = rhs.Categories;
            sContentId = rhs.sContentId;
            iContentId = rhs.iContentId;
            iEntitlementId = rhs.iEntitlementId;
            sCatalogItemId = rhs.sCatalogItemId;
            bIsPublished = rhs.bIsPublished;
            bIsPublic = rhs.bIsPublic;
            sLastUpdated = rhs.sLastUpdated;
            iProjectId = rhs.iProjectId;
            iBranchId = rhs.iBranchId;
            iVersion = rhs.iVersion;
            uiFileSize = rhs.uiFileSize;
            bOnSale = rhs.bOnSale;
            uiPriceId = rhs.uiPriceId;
            uiOriginalPrice = rhs.uiOriginalPrice;
            uiCurrentPrice = rhs.uiCurrentPrice;
        }
        return *this;
    }
}
}   // namespace f4m_14256f4a0

// @f4 0x14256f6b0
// BSPlatform::BSSearchParams::AddCategory   bsusercontent.cpp:1128
namespace f4m_14256f6c0 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256f6c0
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256f6c0
{
    char unknown[1];
};

void BSTArray_begin_2(List_14256f6c0* list, Entry_14256f6c0** begin);
Entry_14256f6c0** BSTArray_end_2(List_14256f6c0* list, Entry_14256f6c0** end);
void BSTArray_Add(List_14256f6c0* list, const char* name);

class Registry_14256f6c0
{
public:
    void BSPlatform_BSSearchParams_AddCategory(const char* name);

    char pad00[0x30];
    List_14256f6c0 names;               // 0x30
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256f6c0::BSPlatform_BSSearchParams_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry_14256f6c0* first;
        Entry_14256f6c0* end;
        BSTArray_begin_2(&names, &first);
        Entry_14256f6c0** last = BSTArray_end_2(&names, &end);
        Entry_14256f6c0* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_2(&names, &end);
        }
        BSTArray_Add(&names, name);
    }
}
}   // namespace f4m_14256f6c0

// @f4 0x14256f760
// BSPlatform::BSSearchParams::GetCategories   bsusercontent.cpp:1154
namespace f4m_14256f770 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSTArray_CopyTo_2(void*);

void BSPlatform_BSSearchParams_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_2(&apArg1->m30);
}
}   // namespace f4m_14256f770

// @f4 0x14256f770
// BSPlatform::BSSearchParams::ClearCategories   bsusercontent.cpp:1162
namespace f4m_14256f780 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void op_delete_array(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSPlatform_BSSearchParams_ClearCategories(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m30;
    Object2* value8 = (Object2*)&apArg1->m30;
    if (apArg1->m30 != 0)
    {
        Object2* sub = (Object2*)&apArg1->m30;
        Object3* value6 = (Object3*)apArg1->m30;
        if (sub->m10 != 0)
        {
            void* value2 = apArg1->m30;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    op_delete_array(cur->m0);
                    cur->m0 = 0;
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace f4m_14256f780

// @f4 0x14256f7e0
// BSPlatform::BSSearchParams::Clear   bsusercontent.cpp:1170
namespace f4m_14256f7f0 {
extern "C" void BSStringT_Set(void* self, const char* name, uint32_t flags);
extern "C" void BSPlatform_BSSearchParams_ClearCategories(void* self);
extern "C" const char DAT_142c4bb83;

extern "C" void BSPlatform_BSSearchParams_Clear(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    BSStringT_Set(p + 0x10, &DAT_142c4bb83, 0);
    BSStringT_Set(p + 0x20, &DAT_142c4bb83, 0);
    BSPlatform_BSSearchParams_ClearCategories(p);
}
}   // namespace f4m_14256f7f0

// @f4 0x142570280
// BSPlatform::BNetImage::BNetImage   bsusercontent.h:61
namespace f4m_142570290 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void BSStringT_Set(Object*, unsigned __int64, unsigned int);

Object* BSPlatform_BNetImage_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	BSStringT_Set(apThis, auiArg1, 0);
	apThis->u10 = auiArg2;
	return apThis;
}
}   // namespace f4m_142570290

// @f4 0x1425702c0
// BSPlatform::BNetImage::BNetImage   bsusercontent.h:55
namespace f4m_1425702d0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char DAT_142c4bb83[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { BSStringT_Set(DAT_142c4bb83, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSPlatform {
// An image downloaded from Bethesda.net.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BNetImage {
public:
    BNetImage();

    BSStringT url;
    void* texture;
};

// src: modding community (Buffout 4 PDB)
BNetImage::BNetImage() : texture(0)
{
}
}
}   // namespace f4m_1425702d0

// @f4 0x142570300
// BSPlatform::BSUserContent::ReleaseNote::ReleaseNote   bsusercontent.h:119
namespace f4m_142570310 {
namespace bnet {
class UgcReleaseNote {};
}

struct BSString {
    char* data;
    uint32_t sizeAndCapacity;

    BSString() : data(0), sizeAndCapacity(0) {}
    ~BSString();
};

namespace BSPlatform {
namespace BSUserContent {

struct ReleaseNote;
extern void BSUserContent_ReleaseNote_SetReleaseNote(ReleaseNote* self, const bnet::UgcReleaseNote& arReleaseNote);

struct ReleaseNote {
    BSString str0;
    BSString str1;
    BSString str2;
    BSString str3;
    BSString str4;

    ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote);
};

// src: PC_PDB_2019 0x142570310
ReleaseNote::ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote) {
    BSUserContent_ReleaseNote_SetReleaseNote(this, arReleaseNote);
}

}
}
}   // namespace f4m_142570310

// @f4 0x142570640
// BSPlatform::BNetImage::Clear   bsusercontent.h:71
namespace f4m_142570650 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142c4bb83[];
unsigned __int64 BSStringT_Set(Object*, void*, unsigned int);

void BSPlatform_BNetImage_Clear(Object* apThis)
{
	unsigned __int64 r0 = BSStringT_Set(apThis, DAT_142c4bb83, 0);
	unsigned __int64 v0 = r0;
	apThis->u10 = 0;
}
}   // namespace f4m_142570650

// @f4 0x1425706a0
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1425706b0 {
// src: PC_PDB_2019 0x1425706b0
#pragma pack(push, 4)
class DynamicMemoryManagementPol {};
template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString; unsigned short sLen; unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(char const* s, size_t n);
};
struct BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> name;
    char pad0c[4]; unsigned long long field10;
    BNetImage() : name() { name.Set("", 0); field10 = 0; }
};
#pragma pack(pop)
static unsigned int loadN(unsigned int n) { return n; }
void BSTArray_ConstructDefaultItems(void* ar, unsigned int aiStartIndex, unsigned int aiCount) {
    if (aiCount == 0) return;
    BNetImage* base = *(BNetImage**)ar;
    unsigned int idx = aiStartIndex;
    ar = (void*)(base + idx * 1);
    size_t n = loadN(aiCount);
    do { ::new (ar) BNetImage(); ar = (void*)((BNetImage*)ar + 1); } while (--n != 0);
}
}   // namespace f4m_1425706b0

// @f4 0x142570720
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142570730 {
// A pointer with a 32-bit count.
struct F4PtrCount {
    void*    ptr;
    uint32_t count;

    F4PtrCount() : ptr(0), count(0) {}
};

// A pointer with two 16-bit values.
struct F4PtrPair {
    void*    ptr;
    uint16_t lo;
    uint16_t hi;

    F4PtrPair() : ptr(0), lo(0), hi(0) {}
};

struct F4Slot58 {
    F4PtrCount entry00;
    F4PtrPair  entry10;
    F4PtrCount entry20;
    F4PtrCount entry30;
    F4PtrCount entry40;
    uint32_t   value50;
    uint32_t   value54;

    F4Slot58() : value50(0) {}
};

struct F4SlotHolder {
    F4Slot58* slots;
};

// Default-constructs count slots in place, starting at slot index.
void BSTArray_ConstructDefaultItems_2(F4SlotHolder* holder, uint32_t index, uint32_t count)
{
    F4Slot58* slot = holder->slots + index;
    for (uint32_t i = 0; i < count; ++i, ++slot)
        new (slot) F4Slot58;
}
}   // namespace f4m_142570730

// @f4 0x1425707a0
// bnet::VCCS::Price::GetAmount   vccstype.h:138
namespace f4m_1425707b0 {
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* VCCS_Price_GetAmount(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1425707b0

// @f4 0x1425707b0
// bnet::UgcContent::GetAuthorId   ugccontent.h:114
namespace f4m_1425707c0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2128];
    Item* first;
    char unknown2130[0x8];
    Item* other;
    char unknown2140[0x8];
    Item storage;

    Item* bnet_UgcContent_GetAuthorId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_UgcContent_GetAuthorId()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425707c0

// @f4 0x1425707d0
// bnet::UgcContent::GetBranchId   ugccontent.h:163
namespace f4m_1425707e0 {
struct Object_1425707e0
{
    uint32_t bnet_UgcContent_GetBranchId() const;

    uint8_t  unk0000[0x21D4];
    uint32_t value; // 0x21D4
};

// Returns the value at 0x21D4.
uint32_t Object_1425707e0::bnet_UgcContent_GetBranchId() const
{
    return value;
}
}   // namespace f4m_1425707e0

// @f4 0x1425707e0
// bnet::UgcContent::GetCategories   ugccontent.h:84
namespace f4m_1425707f0 {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetCategories(Obj* self) { return (Obj*)((char*)self + 0x420); }
}   // namespace f4m_1425707f0

// @f4 0x1425707f0
// bnet::UgcContent::GetContentId   ugccontent.h:54
namespace f4m_142570800 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_UgcContent_GetContentId(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142570800

// @f4 0x142570800
// bnet::UgcContent::GetCreationClubCatalogItemId   ugccontent.h:299
namespace f4m_142570810 {
struct Obj {
    char m_pad_0x0[0x8734];
    int m_value;
};

int bnet_UgcContent_GetCreationClubCatalogItemId(Obj* self) { return self->m_value; }
}   // namespace f4m_142570810

// @f4 0x142570810
// bnet::VCCS::Price::GetCurrencyInfo   vccstype.h:133
#pragma push_macro("BNET_ASSERT_MSG")
namespace f4m_142570820 {
// src: PC_PDB_2019 0x142570820
// bnet::VCCS::Price::GetCurrencyInfo, 137 bytes.
// A price only has currency information once the shop has filled it in: the accessor answers null until then,
// and the two Optional accessors it then goes through each re-check the flag through BNET_ASSERT (Optional.h
// lines 192 and 327). The assertion helper takes the stringised expression, the message, the header and the
// line, and breaks when it asks to.

extern "C"
{
    // bool bnet_impl_OnAssertFail(char const* expression, char const* message, char const* file, int line)
    bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aLine);
}

inline void BNetAssertFailed(const char* apExpression, const char* apMessage, const char* apFile, int aLine)
{
    if (bnet_impl_OnAssertFail(apExpression, apMessage, apFile, aLine))
        __debugbreak();
}

#define BNET_ASSERT_MSG(aExpression, aMessage) { bool const bExpressionOk = (aExpression); if (!bExpressionOk) { BNetAssertFailed(#aExpression, aMessage, "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h", __LINE__); } }

namespace bnet
{
    namespace VCCS
    {
        namespace Currency
        {
            class Info
            {
            public:
                char m_kFields[0xd8];  // +0x000 the currency and currency type strings, the id and the external id
            };
        }

        // bnet::Optional<T,1>: the value followed by its flag.
        template <class T, int N>
        class Optional
        {
        public:
            bool HasData() const { return m_bHasData; }

            T const& Get() const
            {
#line 192
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, check HasData()");
                return *operator->();
            }

            T const* operator->() const
            {
#line 327
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, fix the implementation!");
                return &m_data;
            }

            T m_data;        // +0x000
            bool m_bHasData;  // +0x0D8
        };

        class Price
        {
        public:
            Currency::Info const* GetCurrencyInfo() const;

            char m_kHead[0x630];                         // +0x000 the id, amount, tag, times and media
            Optional<Currency::Info, 1> m_currencyInfo;  // +0x630
        };
    }
}

bnet::VCCS::Currency::Info const* bnet::VCCS::Price::GetCurrencyInfo() const
{
    if (m_currencyInfo.HasData())
        return &m_currencyInfo.Get();

    return 0;
}
}   // namespace f4m_142570820
#pragma pop_macro("BNET_ASSERT_MSG")

// @f4 0x1425708a0
// bnet::detail::Optional<bnet::VCCS::Currency::Info>::GetData   optional.h:191
namespace f4m_1425708b0 {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037118;
extern "C" char DAT_143037160;

struct Cls_1425708b0 {
    uint8_t unk00[0xd8];
    uint8_t hasData;
};

extern "C" Cls_1425708b0* detail_Optional_GetData(Cls_1425708b0* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037118, &DAT_1430370d0, 0xc0)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_1425708b0

// @f4 0x142570a70
// bnet::UgcContent::GetPrice   ugccontent.h:316
namespace f4m_142570a80 {
extern "C" int impl_StringUtil_AsciiCaseCompare(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};

// src: PDB 1.10.155 (class template FixedVector: members, data, size, begin)
template <class T, int N>
class FixedVector
{
public:
    bool IsUsingDynamicBuffer() const { return !m_dynamicBuffer.empty(); }
    const T* data() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : reinterpret_cast<const T*>(m_buffer); }
    size_t size() const { return m_size; }
    const T* begin() const { return data(); }

    std::vector<T> m_dynamicBuffer;
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};
}

// src: PDB 1.10.155 (class UgcContent, member m_priceList)
class UgcContent
{
public:
    const VCCS::Price* GetPrice(const char* externalCurrencyId) const;

    unsigned char unknown000[0x8738];
    _impl::FixedVector<VCCS::Price, 8> m_priceList;
};

// src: PC_PDB_2019 0x142570a80
const VCCS::Price* UgcContent::GetPrice(const char* externalCurrencyId) const
{
    const size_t priceCount = m_priceList.size(); // Q14: count read before the element pointer
    const VCCS::Price* price = m_priceList.begin();
    const VCCS::Price* end = price + priceCount;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && impl_StringUtil_AsciiCaseCompare(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}   // namespace f4m_142570a80

// @f4 0x142570b30
// bnet::VCCS::GetPrice   vccstype.h:200
namespace f4m_142570b40 {
extern "C" int impl_StringUtil_AsciiCaseCompare(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

template <class T>
class ArrayView
{
public:
    const T* m_array;
    size_t m_size;
};

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};

const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId);

// src: PC_PDB_2019 0x142570b40
const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId)
{
    const Price* price = priceArray.m_array;
    const Price* end = price + priceArray.m_size;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && impl_StringUtil_AsciiCaseCompare(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}
}   // namespace f4m_142570b40

// @f4 0x142570c50
// bnet::detail::Optional<bnet::VCCS::Currency::Info>::GetRefData   optional.h:326
namespace f4m_142570c60 {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_142570c60 {
    uint8_t unk00[0xD8];
    uint8_t hasData;
};

extern "C" Cls_142570c60* detail_Optional_GetRefData(Cls_142570c60* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_142570c60

// @f4 0x142570e70
// bnet::UgcContent::IsCreationClubContent   ugccontent.h:294
namespace f4m_142570e80 {
uint32_t bnet_UgcContent_IsCreationClubContent(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x8730);
}
}   // namespace f4m_142570e80

// @f4 0x142570e80
// bnet::VCCS::Price::IsOnSale   vccstype.h:148
namespace f4m_142570e90 {
struct FlagByteView142570e90
{
    void *field00;
    void *field08;
    void *field10;
    uint8_t value;
};

uint8_t VCCS_Price_IsOnSale(const FlagByteView142570e90 *object)
{
    return object->value;
}
}   // namespace f4m_142570e90

// @f4 0x142570e90
// bnet::UgcContent::IsPublic   ugccontent.h:183
namespace f4m_142570ea0 {
uint32_t bnet_UgcContent_IsPublic(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2326);
}
}   // namespace f4m_142570ea0

// @f4 0x142570ea0
// bnet::UgcContent::IsPublished   ugccontent.h:173
namespace f4m_142570eb0 {
uint32_t bnet_UgcContent_IsPublished(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2324);
}
}   // namespace f4m_142570eb0

// @f4 0x142570eb0
// bnet::UgcContent::IsSubscribed   ugccontent.h:178
namespace f4m_142570ec0 {
uint32_t bnet_UgcContent_IsSubscribed(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2325);
}
}   // namespace f4m_142570ec0

// @f4 0x142570fb0
// bnet::UgcContent::IsWorkInProgress   ugccontent.h:198
namespace f4m_142570fc0 {
uint32_t bnet_UgcContent_IsWorkInProgress(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2370);
}
}   // namespace f4m_142570fc0

// @f4 0x142571120
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142571130 {
extern "C" void op_delete_array(void*);

struct Item_142571130 {
    void* ptr;
    uint64_t unk08;
};

struct Arr_142571130 {
    Item_142571130* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_Remove(Arr_142571130* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->data) {
            Item_142571130* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    if (it->ptr) {
                        op_delete_array(it->ptr);
                        it->ptr = 0;
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_142571130* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            if (it->ptr) {
                op_delete_array(it->ptr);
                it->ptr = 0;
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_142571130));
    arr->base.size -= count;
}
}   // namespace f4m_142571130

// @f4 0x142571600
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_142571610 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems(void* arr, uint32_t idx, uint32_t count);

struct BSStr_142571610 {
    BSStr_142571610() : data(0), len(0), maxLen(0) {}
    ~BSStr_142571610() {
        if (data) {
            op_delete_array(data);
            data = 0;
        }
    }
    char* data;
    uint16_t len;
    uint16_t maxLen;
};

struct Arr_142571610 : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        BSStr_142571610* p = static_cast<BSStr_142571610*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) BSStr_142571610();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571610
bool Arr_142571610::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            BSStr_142571610* p = static_cast<BSStr_142571610*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                p->~BSStr_142571610();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(BSStr_142571610));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(BSStr_142571610));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142571610

// @f4 0x142571730
// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_142571740 {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        ~BNetImage() { if (pixels) { delete[] pixels; pixels = 0; } }

        unsigned char* pixels;
        char pad08[0x10];
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                p->~T();
                ++p;
            } while (--i);
        }
    }
};

// src: PC_PDB_2019 0x142571740
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BNetImage));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BNetImage));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_142571740

// @f4 0x142571820
// BSTArray<BSPlatform::BSUserContent::ReleaseNote,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_142571830 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_2(void* arr, uint32_t idx, uint32_t count);
extern "C" void BSTArray_DestructItems_2(void* arr, uint32_t idx, uint32_t count);

struct BSStr_142571830 {
    char* data;
    uint16_t len;
    uint16_t maxLen;
    uint32_t unk0c;
};

struct ReleaseNote_142571830 {
    BSStr_142571830 s[5];
    uint64_t unk50;
};

struct Arr_142571830 : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571830
bool Arr_142571830::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            ReleaseNote_142571830* p = static_cast<ReleaseNote_142571830*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                if (p->s[4].data) { op_delete_array(p->s[4].data); p->s[4].data = 0; }
                if (p->s[3].data) { op_delete_array(p->s[3].data); p->s[3].data = 0; }
                if (p->s[2].data) { op_delete_array(p->s[2].data); p->s[2].data = 0; }
                if (p->s[1].data) { op_delete_array(p->s[1].data); p->s[1].data = 0; }
                if (p->s[0].data) { op_delete_array(p->s[0].data); p->s[0].data = 0; }
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ReleaseNote_142571830));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ReleaseNote_142571830));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_2(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_2(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_2(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142571830
