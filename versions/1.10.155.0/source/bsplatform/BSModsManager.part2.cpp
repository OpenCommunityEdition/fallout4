#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593c40
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142593c50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593c50

// @f4 0x142593c90
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan
namespace f4m_142593ca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b9b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14303b9b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593ca0

// @f4 0x142593ce0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray
namespace f4m_142593cf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b978[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_14303b978;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593cf0

// @f4 0x142593d30
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl
namespace f4m_142593d40 {
struct UserContentCallback
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_14303b938[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

UserContentCallback* std_Func_impl_scalar_deleting_destructor_3(UserContentCallback* callback, uint32_t deletionFlags)
{
    callback->vtable = DAT_14303b938;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_142593d40

// @f4 0x142593d80
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142593d90 {
#define _VARIADIC_MAX 10

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

namespace BSPlatform
{
    enum BNetResult
    {
    };
}

// The stored callable of a std::function<void(BSPlatform::BNetResult, uint64_t)> that lives on the game heap.
class NetResultCallback : public std::_Func_base<void, BSPlatform::BNetResult, uint64_t>
{
public:
    NetResultCallback* std_Func_impl_scalar_deleting_destructor_4(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
NetResultCallback* NetResultCallback::std_Func_impl_scalar_deleting_destructor_4(uint32_t flags)
{
    this->std::_Func_base<void, BSPlatform::BNetResult, uint64_t>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_142593d90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142593dd0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)
namespace f4m_142593de0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593de0

// @f4 0x142593e20
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,
namespace f4m_142593e30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593e30

// @f4 0x142593ef0
// BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_142593f00 {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
    ~BSStringT();
};
template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapAllocatorFunctorABI {
    HeapAllocatorFunctorABI(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~HeapAllocatorFunctorABI() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
namespace BSPlatform {
class BNetImage { public: BSStringT<char,-1,DynamicMemoryManagementPol> sImageURL; unsigned __int64 uiImageSize; };
enum BNetPlatform { UNKNOWN_PLATFORM };
class BSUserContent {
public:
    enum DLC { UNKNOWN_DLC };
    struct ReleaseNote;
    bool bIsBrief;
    BSStringT<char,-1,DynamicMemoryManagementPol> sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId;
    bool bIsPublished,bIsPublic,bIsWIP;
    BSStringT<char,-1,DynamicMemoryManagementPol> sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    unsigned __int64 uiFileSize;
    float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BSTArray<BNetPlatform> Platforms;
    BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol> > Categories,RequiredMods;
    BSTArray<DLC> RequiredDLC;
    BSTArray<ReleaseNote> ReleaseNotes;
    BSUserContent(const BSUserContent& other);
    ~BSUserContent();
};
}
// src: PC_PDB_2019 0x142593f00
template<>
unsigned int BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Add(BSPlatform::BSUserContent&& amValue) {
    unsigned int index;
    {
        HeapAllocatorFunctorABI allocator(this);
        index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSUserContent));
    }
    BSPlatform::BSUserContent* ploc=static_cast<BSPlatform::BSUserContent*>(data)+index;
    new(ploc) BSPlatform::BSUserContent(static_cast<BSPlatform::BSUserContent&&>(amValue));
    return index;
}

}   // namespace f4m_142593f00

// @f4 0x142593f80
// bnet::UgcCreationInfo::AddCategory   ugccreationinfo.h:88
namespace f4m_142593f90 {
// src: reasoned names for the logging controls and string length routine
extern "C"
{
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern void (*DAT_1465a34c0)(void*);
size_t impl_StringUtil_CodePointLength(const char* text);
}

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
// src: PC_PDB_2019 0x142577820
class BdkMemoryLogT;
enum LoggerSeverity
{
    kWarning = 4 // src: reasoned name for the null-string diagnostic severity
};

class Logger
{
public:
    template <class Sink>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: PC_PDB_2019 0x142593f90
template <class T>
class StdAllocator;

namespace _detail
{
// src: PC_PDB_2019 0x142594c00
template <class Char, size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString
{
public:
    explicit FixedString(const Char* text) : m_length(0)
    {
        m_buffer[0] = Char();
        m_block.Clear();
        Append(text);
    }

    ~FixedString() {}

private:
    void Append(const Char* text)
    {
        if (!text)
        {
            if (LogNull && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
        {
            Append(text, impl_StringUtil_CodePointLength(text));
        }
    }

    void Append(const Char* text, size_t length);

    // src: reasoned names for the string bounds, overflow state and inline buffer
    CharBlock_FUN_142591640 m_block;
    size_t m_length;
    Char m_buffer[Capacity];
};
}

template <size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator>
{
    typedef _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator> Base;

public:
    explicit FixedString(const char* text) : Base(text) {}
};

// src: PC_PDB_2019 0x14259a530
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    void push_back(T&& value);

private:
    // src: reasoned names for the vector bounds, overflow state and inline storage
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
    void* m_allocation;
    typename ::std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_buffer;
};
}

enum Platform : int; // src: PC_PDB_2019 0x142593f90

template <class T, bool>
class Optional
{
    // src: reasoned names for the presence flag and value
    bool m_hasValue;
    T m_value;
};

// src: PC_PDB_2019 0x142593f90
class UgcCreationInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> CategoryString;
    typedef _impl::FixedString<10, true, true, CharAllocator> ModString;
    typedef _impl::FixedString<32, true, true, CharAllocator> DlcString;

    _impl::FixedString<128, true, true, CharAllocator> m_title;
    _impl::FixedString<512, true, false, CharAllocator> m_description;
    bool m_notesSet;
    _impl::FixedString<256, true, true, CharAllocator> m_notes;
    _impl::FixedVector<CategoryString, 40, true, _impl::StdAllocator<CategoryString>> m_categories;
    bool m_langSet;
    _impl::FixedString<50, true, true, CharAllocator> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128, true, true, CharAllocator> m_productName;
    _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform>> m_platforms;
    _impl::FixedVector<ModString, 16, true, _impl::StdAllocator<ModString>> m_requiredMods;
    _impl::FixedVector<DlcString, 16, true, _impl::StdAllocator<DlcString>> m_requiredDlcs;
    Optional<bool, true> m_wip;
    Optional<bool, true> m_cc_isCreationClubContent;
    Optional<bool, true> m_isBundle;
    _impl::FixedString<96, true, true, CharAllocator> m_cc_authorEmail;
};

// src: PC_PDB_2019 0x142593f90
void UgcCreationInfo::AddCategory(const char* category)
{
    m_categories.push_back(CategoryString(category));
}
}
}   // namespace f4m_142593f90
