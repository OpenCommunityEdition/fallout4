#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292ca30
// BSGameDataSystemUtility::QInstance   bsgamedatasystemutility_win32.cpp:109
namespace f4m_14292ca40 {
extern int DAT_146734300;
extern unsigned char DAT_1430a1fb8[];
extern void* stGameDataSystemUtility_f;
void BSGameDataSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stGameDataSystemUtility();

void* BSGameDataSystemUtility_QInstance()
{
    if ((DAT_146734300 & 1) == 0)
    {
        DAT_146734300 = DAT_146734300 | 1;
        BSGameDataSystemUtility_ctor(&stGameDataSystemUtility_f);
        stGameDataSystemUtility_f = DAT_1430a1fb8;
        atexit_f(QInstance_2_destroy_stGameDataSystemUtility);
    }
    return &stGameDataSystemUtility_f;
}
}   // namespace f4m_14292ca40

// @f4 0x14292ca90
// BSWin32GameDataSystemUtility::BSWin32GameDataSystemUtility   bsgamedatasystemutility_win32.cpp:40
namespace f4m_14292caa0 {
struct DispatchObject14292caa0 { const void* dispatch; };
extern const char DAT_1430a1fb8[];
void BSGameDataSystemUtility_ctor(DispatchObject14292caa0* self);

DispatchObject14292caa0* BSWin32GameDataSystemUtility_ctor(DispatchObject14292caa0* self)
{
    BSGameDataSystemUtility_ctor(self);
    self->dispatch = DAT_1430a1fb8;
    return self;
}
}   // namespace f4m_14292caa0

// @f4 0x14292cae0
// BSWin32GameDataSystemUtility::FindAndRegisterDLC   bsgamedatasystemutility_win32.cpp:53
namespace f4m_14292caf0 {
class Object_14292caf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Release(bool flag);  // slot 3
};

// When asked to, calls slot 3 with false.
void BSWin32GameDataSystemUtility_FindAndRegisterDLC(Object_14292caf0* object, bool release)
{
    if (release) {
        object->Release(false);
    }
}
}   // namespace f4m_14292caf0

// @f4 0x14292ccb0
// <lambda_c2bc34709639fb47a42d508d7cb786f6>::operator()   bsgamedatasystemutility_win32.cpp:81
namespace f4m_14292ccc0 {
// Strings in the game image.
extern const char DAT_142db6390[];   // "Data\\%s"
extern const char DAT_1430a2000[];   // "%s*.ba2"
extern const char DAT_142c4bb83[];   // empty default

extern "C" {
char* BSFixedString_QString(const void* fixedString);   // BSFixedString::QString
void FilePathUtilities_SplitExt(const char* path, void* rootName, void* extension);  // FilePathUtilities::SplitExt
void BSsprintf_f(char* dest, unsigned int destLen, const char* format, const char* text);  // BSsprintf
void* BSFixedString_ctor(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void BSFixedString_dtor(void* fixedString);                     // BSFixedString::~BSFixedString
void BSTArray_Add(void* array, const void* item);         // BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add
char BSGameDataSystemUtility_ShouldRegisterArchive(const char* fileName);                  // BSGameDataSystemUtility::ShouldRegisterArchive
__declspec(dllimport) void* FindFirstFileA(const char* fileName, void* findData);
__declspec(dllimport) int FindNextFileA(void* handle, void* findData);
__declspec(dllimport) int FindClose(void* handle);
}

// A fixed-capacity path string (BSStringT<char,260> shape).
struct BSStaticString {
    char text[260];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

// The parts of WIN32_FIND_DATAA the archive search uses.
struct BSFindData {
    uint32_t dwFileAttributes;
    uint32_t ftCreationTime[2];
    uint32_t ftLastAccessTime[2];
    uint32_t ftLastWriteTime[2];
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// The dynamic array of registered archive names.  // src: RTTI (BSTArray layout)
class BSFixedStringArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The utility object that owns the archive list.  // src: PDB 1.10.155 (BSWin32GameDataSystemUtility)
struct BSWin32GameDataSystemUtility {
    char unknown_000[0x6b0];
    BSFixedStringArray registeredArchives;  // 0x6b0
};

// What the archive search captures.
struct ArchiveSearchContext {
    char* searchPath;                 // 0x00, buffer for "%s*.ba2"
    BSFindData* findData;             // 0x08, receives the first match
    char* archivePath;                // 0x10, buffer for "Data\%s"
    BSWin32GameDataSystemUtility* utility;  // 0x18
};

// Adds every archive in the game data folder to the utility's registered list.
// <lambda_c2bc34709639fb47a42d508d7cb786f6>::operator()  // src: PC_PDB_2019 0x14292ccc0
int lambda_c2bc3470_op_call(ArchiveSearchContext* context, const BSFixedString* arRegisteredESM)
{
    BSStaticString rootName;
    BSStaticString extension;
    rootName.pString = nullptr;
    rootName.sLen = 0;
    extension.pString = nullptr;
    extension.sLen = 0;
    FilePathUtilities_SplitExt(BSFixedString_QString(arRegisteredESM), &rootName, &extension);

    const char* root = rootName.pString != nullptr ? rootName.pString : DAT_142c4bb83;
    BSsprintf_f(context->searchPath, 0x104, DAT_1430a2000, root);

    void* handle = FindFirstFileA(context->searchPath, context->findData);
    if (handle != (void*)-1) {
        do {
            if (BSGameDataSystemUtility_ShouldRegisterArchive(context->findData->cFileName)) {
                BSsprintf_f(context->archivePath, 0x104, DAT_142db6390, context->findData->cFileName);

                BSFixedString archiveName;
                const BSFixedString* pArchiveName = (const BSFixedString*)BSFixedString_ctor(&archiveName, context->archivePath);

                BSFixedStringArray* archives = &context->utility->registeredArchives;
                int found = -1;
                for (unsigned int i = 0; i < archives->size && found == -1; ++i) {
                    if (static_cast<BSFixedString*>(archives->data)[i].pData == pArchiveName->pData)
                        found = i;
                }
                if (found == -1)
                    BSTArray_Add(archives, pArchiveName);
                BSFixedString_dtor(&archiveName);
            }
        } while (FindNextFileA(handle, context->findData));
    }
    FindClose(handle);
    return 1;
}
}   // namespace f4m_14292ccc0

// @f4 0x14292ce30
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_c2bc34709639fb47a42d508d7cb786f6> >   bstarray.h:700
namespace f4m_14292ce40 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_c2bc3470_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_c2bc3470_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14292ce40

// @f4 0x14292cea0
// BSWin32GameDataSystemUtility::`scalar deleting destructor'
namespace f4m_14292ceb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSGameDataSystemUtility_dtor(void* object);

// src: RTTI (BSWin32GameDataSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSWin32GameDataSystemUtility
{
public:
	virtual ~BSWin32GameDataSystemUtility() { BSGameDataSystemUtility_dtor(this); }

	void* BSWin32GameDataSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSWin32GameDataSystemUtility::BSWin32GameDataSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSWin32GameDataSystemUtility::~BSWin32GameDataSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292ceb0

// @f4 0x142c0bd90
// `BSGameDataSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stGameDataSystemUtility''
namespace f4m_142c0bda0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_1430a1fb8[];
extern void* stGameDataSystemUtility_f;
void BSGameDataSystemUtility_dtor(void*);

void QInstance_2_destroy_stGameDataSystemUtility()
{
    stGameDataSystemUtility_f = DAT_1430a1fb8;
    BSGameDataSystemUtility_dtor(&stGameDataSystemUtility_f);
}
}   // namespace f4m_142c0bda0
