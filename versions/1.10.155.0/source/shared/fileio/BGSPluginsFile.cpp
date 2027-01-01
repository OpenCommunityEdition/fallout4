#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1400462d0
// PluginsFile::GetPluginsFileAndPath   bgspluginsfile.cpp:36
namespace f4m_1400462d0 {
// A fixed string buffer with inline storage: the data pointer refers to the
// inline array once the buffer has been grown.  src: FormatFixedString260
struct FixedStringBuffer260 {
    char m_szInline[0x108];     // 0x000
    const char* m_pData;        // 0x108
    uint16_t m_uiLength;        // 0x110
    uint16_t m_uiCapacity;      // 0x112

    FixedStringBuffer260() : m_pData(0), m_uiLength(0), m_uiCapacity(0) {}
};

// The plugin list name prefix and the fallback text.  src: reasoned name
extern "C" char BSUtilities_pLocalAppDataPath[];
extern "C" char DAT_142c4bb83[];

// Formats a string into a fixed buffer; the BSFixedString constructor.
// src: symbol table
extern "C" int BSStringT_SPrintF(FixedStringBuffer260* buffer, const char* format, ...);
extern "C" void BSFixedString_ctor(void* self, const char* text);

// Names the string that holds the plugin list.  src: reasoned name
void* PluginsFile_GetPluginsFileAndPath(void* self)
{
    FixedStringBuffer260 buffer;
    BSStringT_SPrintF(&buffer, "%sPlugins.txt", BSUtilities_pLocalAppDataPath);
    const char* text = buffer.m_pData ? buffer.m_pData : DAT_142c4bb83;
    BSFixedString_ctor(self, text);
    return self;
}
}   // namespace f4m_1400462d0

// @f4 0x140046330
// PluginsFile::WriteOut   bgspluginsfile.cpp:50
namespace f4m_140046330 {
// FixedLengthMemoryManagementPol<char, LEN>  // src: PDB 1.10.155
template <int LEN>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[LEN];
};

// BSStringT<char, LEN, Policy>: an optional heap pointer in front of the policy's inline storage.
// src: PDB 1.10.155
template <class T, int LEN, class Policy>
struct __declspec(align(8)) BSStringT : Policy
{
    T* pString;         // 0x108
    uint16_t sLen;      // 0x110
    uint16_t sMaxLen;   // 0x112
};

// BSStaticStringT<LEN>: the string that keeps its characters inside itself.
// src: PDB 1.10.155
template <int LEN>
struct BSStaticStringT : BSStringT<char, LEN, FixedLengthMemoryManagementPol<LEN> >
{
};

// BSTArray<T, Allocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { const T* p = 0; if (size) p = (const T*)data; return p; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};


// BSSystemFile  // src: PDB 1.10.155
struct BSSystemFile
{
    void SetErrorState(unsigned int auiError) { uiFlags = (uiFlags & 0x80000000) | auiError; }
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

// TESFile  // src: PDB 1.10.155
struct TESFile
{
    unsigned char pad000[0x70];                 // 0x000
    char m_Filename[260];                       // 0x070
    unsigned char pad174[0x358 - 0x174];        // 0x174
    unsigned int iMasterCount;                  // 0x358
};

// BSUtilities::pLocalAppDataPath  // src: PDB 1.10.155
extern const char BSUtilities_pLocalAppDataPath[];
// The header line every Plugins.txt starts with, kept by pointer.
extern const char* DAT_1436cded8;

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* apFileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* apFileName, unsigned long auiAttributes);

// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF  // src: PDB 1.10.155
int BSStringT_SPrintF(BSStringT<char, 260, FixedLengthMemoryManagementPol<260> >* apString, const char* apFormat, ...);

// TESFile::GetChecked  // src: PDB 1.10.155
bool TESFile_GetChecked(TESFile* apFile);

// BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* apThis, const char* apString);
// BSFixedString::~BSFixedString()  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);
// BSFixedString::QString()  // src: PDB 1.10.155
const char* BSFixedString_QString(BSFixedString* apThis);

// BSSystemFile::BSSystemFile(const char*, AccessMode, OpenMode, bool, unsigned __int64, bool)
// src: PDB 1.10.155
void BSSystemFile_ctor(BSSystemFile* apThis, const char* apFileName, unsigned int aeAccessMode,
                   unsigned int aeOpenMode, bool abAsync, unsigned __int64 auiReserved, bool abUnused);
// BSSystemFile::~BSSystemFile()  // src: PDB 1.10.155
void BSSystemFile_dtor(BSSystemFile* apThis);
// BSSystemFile::DeleteFileA(const char*)  // src: PDB 1.10.155
unsigned int BSSystemFile_DeleteFileA(const char* apFileName);
// BSSystemFile::DoWrite(const void*, unsigned int, unsigned __int64*)  // src: PDB 1.10.155
unsigned int BSSystemFile_DoWrite(BSSystemFile* apThis, const void* apvData, unsigned int auiSize,
                           unsigned __int64* apuiWritten);
// BSSystemFile::DoFlush()  // src: PDB 1.10.155
unsigned int BSSystemFile_DoFlush(BSSystemFile* apThis);

// BSGameDataSystemUtility::IsDLCMasterOrCCFile(const char*)  // src: PDB 1.10.155
bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const char* apFileName);

namespace PluginsFile
{
    // src: PC_PDB_2019 0x140046330
    bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& aFileList)
    {
        bool bOk = true;

        BSStaticStringT<260> strpluginName;
        strpluginName.pString = nullptr;
        strpluginName.sLen = 0;
        strpluginName.sMaxLen = 0;
        BSStringT_SPrintF(&strpluginName, "%sPlugins.txt", BSUtilities_pLocalAppDataPath);

        BSFixedString strdataFilename;
        BSFixedString_ctor(&strdataFilename, strpluginName.pString ? strpluginName.pString : "");

        unsigned long uiAttributes = GetFileAttributesA(BSFixedString_QString(&strdataFilename));
        if (uiAttributes != 0xFFFFFFFF)
        {
            SetFileAttributesA(BSFixedString_QString(&strdataFilename), uiAttributes & 0xFFFFFFFE);
            if (BSSystemFile_DeleteFileA(BSFixedString_QString(&strdataFilename)) != 0)
                bOk = false;
        }

        if (aFileList.size != 0 && bOk)
        {
            BSSystemFile pluginFile;
            BSSystemFile_ctor(&pluginFile, BSFixedString_QString(&strdataFilename), 2, 2, false, 0, false);

            if ((pluginFile.uiFlags & 0x3FFFFFFF) == 0)
            {
                unsigned __int64 written = 0;
                const char* pHeader = DAT_1436cded8;
                pluginFile.SetErrorState(BSSystemFile_DoWrite(&pluginFile, pHeader, (unsigned int)strlen(pHeader), &written));

                for (BSTArray<TESFile*, BSTArrayHeapAllocator>::const_iterator pIter = aFileList.begin(), pEnd = aFileList.end(); pIter != pEnd; ++pIter)
                {
                    TESFile* pPlugin = *pIter;
                    if (pPlugin != nullptr
                        && pPlugin->iMasterCount != 0
                        && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(pPlugin->m_Filename))
                    {
                        strpluginName.pString = nullptr;
                        strpluginName.sLen = 0;
                        strpluginName.sMaxLen = 0;

                        bool bChecked = TESFile_GetChecked(pPlugin);
                        BSStringT_SPrintF(&strpluginName, "%s%s\n", bChecked ? "*" : "", pPlugin->m_Filename);

                        unsigned int uiLength = strpluginName.sLen == 0xFFFF
                                                    ? (unsigned int)strlen(strpluginName.pString)
                                                    : (unsigned int)strpluginName.sLen;
                        pluginFile.SetErrorState(BSSystemFile_DoWrite(&pluginFile, strpluginName.pString ? strpluginName.pString : "", uiLength, &written));
                    }
                }
            }
            else
            {
                bOk = false;
            }

            pluginFile.SetErrorState(BSSystemFile_DoFlush(&pluginFile));
            BSSystemFile_dtor(&pluginFile);
        }

        BSFixedString_dtor(&strdataFilename);
        return bOk;
    }
}
}   // namespace f4m_140046330

// @f4 0x1400467d0
// AddUnique<BSFixedString,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1400467d0 {
struct SearchContext {
    void** items;         // +0x00
    uint8_t pad_08[0x08]; // +0x08
    uint32_t count;       // +0x10

    int32_t Find(void** key) const
    {
        uint32_t n = count;
        int32_t result = -1;
        for (uint32_t index = 0; index < n && result == -1; ++index) {
            if (items[index] == *key)
                result = (int32_t)index;
        }
        return result;
    }
};

int32_t BSTArray_Add(SearchContext* context, void** key);
int32_t AddUnique_f(SearchContext* context, void** key)
{
    int32_t result = context->Find(key);
    if (result == -1)
        result = BSTArray_Add(context, key);
    return result;
}
}   // namespace f4m_1400467d0

// @f4 0x140046830
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140046830 {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void BSTArray_ConstructItems(FixedStringArray* array, uint32_t index, uint32_t count, const BSFixedString& value)
{
    BSFixedString* slot = array->data + index;
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(value);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_140046830

// @f4 0x140046880
// Find<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_140046880 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_f(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::Find_f(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140046880

// @f4 0x1400468d0
// Find<BSFixedString,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:220
namespace f4m_1400468d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400468d0

// @f4 0x140046930
// SettingT<INISettingCollection>::SettingT<INISettingCollection>   setting.h:992
namespace f4m_140046930 {
extern "C" {
    extern void* DAT_142c4a930[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _140046930_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140046930_Coll* SettingT_pCollection;

struct _140046930_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140046930_Setting(void* a2, void* a3);
};

_140046930_Setting::_140046930_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a930)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_140046930

// @f4 0x140046a20
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140046a20 {
struct SharedString
{
    const void* entry;
    SharedString* BSFixedString_ctor_2(const SharedString& source);
};

struct StringArrayStorage
{
    SharedString* entries;
    uint32_t capacity;
};

struct StringArray : StringArrayStorage
{
    uint32_t size;
};

struct AllocatorOperations;
struct ArrayAllocator
{
    const AllocatorOperations* operations;
    StringArray* array;
};

extern const AllocatorOperations DAT_142c4a948;
extern const AllocatorOperations DAT_142c496c8;

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ArrayAllocator* allocator,
                      uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add(StringArray* array, const SharedString& value)
{
    ArrayAllocator allocator = { &DAT_142c4a948, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(SharedString));
    allocator.operations = &DAT_142c496c8;

    if (index != uint32_t(-1))
    {
        SharedString* slot = array->entries + index;
        if (slot)
            slot->BSFixedString_ctor_2(value);
    }
    return index;
}
}   // namespace f4m_140046a20

// @f4 0x140046aa0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140046aa0 {
struct BSFixedString;  // BSFixedString

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_140046aa0

// @f4 0x140046b00
// BSSystemFile::Flush   bssystemfile.h:141
namespace f4m_140046b00 {
extern "C" uint32_t BSSystemFile_DoFlush();

void BSSystemFile_Flush(uint32_t* self)
{
    uint32_t v = BSSystemFile_DoFlush();
    *self = (*self & 0x80000000u) | v;
}
}   // namespace f4m_140046b00

// @f4 0x140046b70
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140046b70 {
class FixedStringBuffer260;
int BSStringT_VSPrintF(FixedStringBuffer260* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 260-byte inline buffer.
int FormatFixedString260(FixedStringBuffer260* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = BSStringT_VSPrintF(output, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_140046b70

// @f4 0x140046bc0
// BSStringT<char,260,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140046bc0 {
struct _140046bc0_BSString {
    uint8_t inlineBuf[0x108];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140046bc0(char* fmt, va_list args);
};

int _140046bc0_BSString::Format_140046bc0(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x104;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140046bc0

// @f4 0x140046cf0
// BSSystemFile::Write   bssystemfile.h:129
namespace f4m_140046cf0 {
extern "C" uint32_t BSSystemFile_DoWrite();

struct S { uint32_t v; };

void BSSystemFile_Write(S* self)
{
    uint32_t r = BSSystemFile_DoWrite();
    self->v &= 0x80000000;
    self->v |= r;
}
}   // namespace f4m_140046cf0

// @f4 0x1429a2780
// `anonymous namespace'::`dynamic initializer for 'strPluginsFileHeader''   bgspluginsfile.cpp:28
namespace f4m_1429a2790 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436cded0;   // INISetting "strPluginsFileHeader:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_strPluginsFileHeader();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "strPluginsFileHeader:General": registers it with the INISettingCollection.
// src: STRING "strPluginsFileHeader:General" (the key of the setting at DAT_1436cded0)
void InitINISetting_strPluginsFileHeader_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436cded0);
    etMemContextS = uiSaved;
    atexit_f(destroy_strPluginsFileHeader);
}
}   // namespace f4m_1429a2790

// @f4 0x142b52760
// `anonymous namespace'::`dynamic atexit destructor for 'strPluginsFileHeader''
namespace f4m_142b52770 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "strPluginsFileHeader:General".
extern SettingT<INISettingCollection> DAT_1436cded0;

// Exit-time destructor of the INI setting "strPluginsFileHeader:General".  src: STRING "strPluginsFileHeader:General" (the setting's key)
void DestroyINISetting_strPluginsFileHeader_General()
{
    DAT_1436cded0.~SettingT();
}
}   // namespace f4m_142b52770
