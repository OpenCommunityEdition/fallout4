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
