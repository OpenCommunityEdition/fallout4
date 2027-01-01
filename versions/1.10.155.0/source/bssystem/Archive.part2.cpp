#include "f4_common.h"
#include "MemoryManager.h"
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <new>

// @f4 0x141b5a360
// ArchiveManager::OpenMasterArchives   archive.cpp:398
namespace f4m_141b5a370 {
// src: PC_PDB_2019 0x141b5a370

// src: strings in the executable ("%sPlugins.txt", ".bsa", "Data\").
// Sorts the archive extension list, then opens the archive that goes with
// every plugin named in Plugins.txt and hands it to the archive slots its
// flags ask for.

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

class ArchiveRefCount
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;               // +0x08
};

struct ArchiveName
{
    char text[8];
};

class Archive
{
public:
    uint64_t unk000[2];
    uint64_t dataSize;           // +0x10
    uint64_t unk018[51];
    ArchiveRefCount refs;        // +0x1b0

    void IncRefCount() { _InterlockedIncrement(&refs.refCount); }
    uint32_t DecRefCount()
    {
        ArchiveRefCount* prefs = &refs;
        uint32_t count = _InterlockedDecrement(&prefs->refCount);
        if (count == 0)
            prefs->DeleteThis();
        return count;
    }
    uint64_t unk1c0[4];
    uint16_t slotFlags;          // +0x1e0
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject;
};

bool     BSFile_ChangeBufferSize(Archive* archive, uint64_t size);

static inline void ReserveArchive(Archive* archive, uint32_t size)
{
    if (size > archive->dataSize)
        BSFile_ChangeBufferSize(archive, size);
}

extern bool ArchiveManager_bUseArchives;
extern ArchiveName ArchiveManager_ArchiveTypeExtensionsMap[29];
extern uint32_t MasterArchiveBufferSize[9];
extern NiPointer<Archive> ArchiveManager_spMasterArchives[9];
extern const char* ArchiveManager_sArchiveInvalidationFile;
extern const char* ArchiveManager_sMasterArchiveList;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c4bf28[];
extern "C" const char DAT_142ca0300[];
extern "C" const char DAT_142c5aa80[];

void     MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
int      FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class ArchiveManager
{
public:
    static bool OpenMasterArchives();
    static Archive* OpenArchive(const char* apName, uint16_t auiFlags, bool abLoadNow);
    static void LoadInvalidationFile(const char* apFileName);
};

bool ArchiveManager::OpenMasterArchives()
{
    bool bResult = true;
    if (ArchiveManager_bUseArchives) {
        LoadInvalidationFile(ArchiveManager_sArchiveInvalidationFile);
        for (uint32_t i = 0; i < 28; ++i) {
            uint32_t best = i;
            for (uint32_t j = i + 1; j < 29; ++j) {
                if (_stricmp(ArchiveManager_ArchiveTypeExtensionsMap[j].text, ArchiveManager_ArchiveTypeExtensionsMap[best].text) < 0)
                    best = j;
            }
            if (i != best) {
                ArchiveName name = ArchiveManager_ArchiveTypeExtensionsMap[i];
                ArchiveManager_ArchiveTypeExtensionsMap[i] = ArchiveManager_ArchiveTypeExtensionsMap[best];
                ArchiveManager_ArchiveTypeExtensionsMap[best] = name;
            }
        }
        GetTickCount64();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        char* list = (char*)DAT_1438cc980.Allocate(0x8000, 0, false);
        strcpy_s(list, 0x8000, ArchiveManager_sMasterArchiveList);
        char pPluginsTxtPath[0x104];
        FormatTextBuffer(pPluginsTxtPath, 0x104, "%sPlugins.txt", DAT_142c4bb83);
        FILE* pPlugins = 0;
        fopen_s(&pPlugins, pPluginsTxtPath, DAT_142c4bf28);
        if (pPlugins && !feof(pPlugins)) {
            do {
                char pPlugName[0x104];
                fgets(pPlugName, 0x104, pPlugins);
                char first = pPlugName[0];
                if (first != 0 && first != '\n' && first != '#') {
                    char* ext = strstr(pPlugName, ".esp");
                    if (!ext)
                        ext = strstr(pPlugName, ".esl");
                    if (!ext)
                        ext = strstr(pPlugName, ".esm");
                    if (ext) {
                        strcpy_s(ext, pPlugName + sizeof(pPlugName) - ext, ".bsa");
                        char pPlugArchivePath[0x104];
                        strcpy_s(pPlugArchivePath, 0x104, "Data\\");
                        strcat_s(pPlugArchivePath, 0x104, pPlugName);
                        if (_access(pPlugArchivePath, 0) != -1) {
                            if (list[strlen(list) - 2] == '\n')
                                list[strlen(list) - 2] = 0;
                            strcat_s(list, 0x104, DAT_142ca0300);
                            strcat_s(list, 0x104, pPlugName);
                        }
                    }
                }
            } while (!feof(pPlugins));
        }
        char* start = list;
        char* pstring = list;
        strtok_s(list, DAT_142c5aa80, &list);
        while (*pstring) {
            while (*pstring == ' ' || (uint8_t)(*pstring - 9) <= 1)
                ++pstring;
            NiPointer<Archive> sparchive = OpenArchive(pstring, 0, false);
            if (sparchive) {
                for (uint32_t i = 0; i < 9; ++i) {
                    if (sparchive->slotFlags & (uint16_t)(1 << i)) {
                        if (!ArchiveManager_spMasterArchives[i]) {
                            ArchiveManager_spMasterArchives[i] = sparchive;
                            ReserveArchive(sparchive, MasterArchiveBufferSize[i]);
                        }
                    }
                }
            } else {
                bResult = false;
            }
            pstring = list;
            strtok_s(list, DAT_142c5aa80, &list);
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(start, false);
        GetTickCount64();
    }
    return bResult;
}
}   // namespace f4m_141b5a370

// @f4 0x141b5a960
// ArchiveManager::GetArchive   archive.cpp:591
namespace f4m_141b5a970 {
// src: PC_PDB_2019 (sizes); only the file name is read here
struct BSCriticalSection
{
    uint8_t data[40];
};

class BSFile {
public:
    virtual ~BSFile();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    char cFileName[260];
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class Archive : public BSFile, public NiRefObject {
public:
    uint64_t ArchiveFileTime;
    uint64_t uiFileNameArrayOffset;
    uint64_t uiLastDirectoryIndex;
    uint64_t uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    uint64_t* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    uint64_t** pFileNameStringOffsets;
};
// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

extern BSTArray<NiPointer<Archive> >* ArchiveManager_pArchiveList;   // the loaded archives

class ArchiveManager {
public:
    static Archive* GetArchive(const char* apArchiveName);
};

// src: PC_PDB_2019 0x141b5a970
Archive* ArchiveManager::GetArchive(const char* apArchiveName)
{
    Archive* pResult = 0;
    if (ArchiveManager_pArchiveList)
    {
        for (BSTArray<NiPointer<Archive> >::iterator it = ArchiveManager_pArchiveList->begin(), itEnd = ArchiveManager_pArchiveList->end(); it != itEnd; ++it)
        {
            NiPointer<Archive> spArchive = *it;
            if (spArchive && !_stricmp(spArchive->cFileName, apArchiveName))
            {
                pResult = spArchive;
                break;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_141b5a970

// @f4 0x141b5ae90
// ArchiveManager::GetFile   archive.cpp:814
namespace f4m_141b5aea0 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
class ArchiveFile;
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *ArchiveManager_TrimFileName(char const *apFileName);
extern ARCHIVE_TYPE ArchiveManager_GetArchiveTypeFromFileExtension(char const *apExtension);
extern void BSHash_MakeDirAndFile(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool Archive_FindFileInDirectory(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
extern ArchiveFile *Archive_GetFile(Archive *self,
                                  unsigned __int64 auiDirectoryIndex,
                                  unsigned __int64 auiFileIndex,
                                  unsigned __int64 auiBufferSize,
                                  char const *apFileName);

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.references);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    if (!size)
      return ArchiveIterator(0);
    return ArchiveIterator(static_cast<Archive **>(data));
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static ArchiveFile *GetFile(const char *apFileName, unsigned aiBufferSize,
                              ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5aea0
ArchiveFile *ArchiveManager::GetFile(const char *apFileName,
                                     unsigned aiBufferSize,
                                     ARCHIVE_TYPE aeArchiveType) {
  ArchiveFile *file = 0;
  unsigned __int64 uidirectoryIndex = 0;
  unsigned __int64 uifileIndex = 0;
  apFileName = ArchiveManager_TrimFileName(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    aeArchiveType = ArchiveManager_GetArchiveTypeFromFileExtension(apFileName + strlen(apFileName) - 3);
  BSHash directoryHash, filenameHash;
  BSHash_MakeDirAndFile(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = ArchiveManager_spLastArchive.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.references);
  unsigned __int64 dirIndex;
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      Archive_FindDirectory(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      (dirIndex = uidirectoryIndex,
       Archive_FindFileInDirectory(cachedArchive, dirIndex, filenameHash, uifileIndex,
                     apFileName, false))) {
    file = Archive_GetFile(cachedArchive, dirIndex, uifileIndex, aiBufferSize,
                         apFileName);
  } else if (ArchiveManager_pArchiveList) {
    ArchiveArray *list = ArchiveManager_pArchiveList;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          Archive_FindDirectory(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          Archive_FindFileInDirectory(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        ArchiveManager_spLastArchive = archive.ptr;
        file = Archive_GetFile(archive.ptr, uidirectoryIndex, uifileIndex,
                             aiBufferSize, apFileName);
        if (file)
          break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  return file;
}
}   // namespace f4m_141b5aea0

// @f4 0x141b5b120
// ArchiveManager::GetArchiveForFile   archive.cpp:865
namespace f4m_141b5b130 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *ArchiveManager_TrimFileName(char const *apFileName);
extern ARCHIVE_TYPE ArchiveManager_GetArchiveTypeFromFileExtension(char const *apExtension);
extern void BSHash_MakeDirAndFile(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool Archive_FindFileInDirectory(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.references);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static Archive *GetArchiveForFile(const char *apFileName,
                                    ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5b130
Archive *ArchiveManager::GetArchiveForFile(const char *apFileName,
                                           ARCHIVE_TYPE aeArchiveType) {
  Archive *result = 0;
  if (ArchiveManager_pArchiveList) {
  unsigned __int64 uidirectoryIndex;
  unsigned __int64 uifileIndex;
  apFileName = ArchiveManager_TrimFileName(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    {
      const char *ext = apFileName + strlen(apFileName) - 3;
      aeArchiveType = ArchiveManager_GetArchiveTypeFromFileExtension(ext);
    }
  BSHash directoryHash, filenameHash;
  BSHash_MakeDirAndFile(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = ArchiveManager_spLastArchive.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.references);
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      Archive_FindDirectory(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      Archive_FindFileInDirectory(cachedArchive, uidirectoryIndex, filenameHash, uifileIndex,
                     apFileName, false)) {
    result = cachedArchive;
  } else {
    ArchiveArray *list = ArchiveManager_pArchiveList;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          Archive_FindDirectory(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          Archive_FindFileInDirectory(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        ArchiveManager_spLastArchive = archive.ptr;
        result = archive.ptr;
        break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  }
  return result;
}
}   // namespace f4m_141b5b130

// @f4 0x141b5b690
// ArchiveManager::AddToFileList   archive.cpp:1025
namespace f4m_141b5b6a0 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
  static void MakeDirAndFile(char const *apString, BSHash &arDirHash,
                             BSHash &arFileHash);
};
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    long count = _InterlockedDecrement(&references);
    if (count == 0)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(const ArchivePtr &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  Archive *operator->() const { return ptr; }
  operator Archive *() const { return ptr; }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static void AddToFileList(BSSimpleList<char const *> *apFileNameList,
                            char const *apSearchName,
                            char const *apBaseFilename,
                            ARCHIVE_TYPE aeArchiveType);
  static char const *TrimFileName(char const *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(char const *apExtension);
  static BSHash **AddArchiveToFileList(Archive *apArchive, unsigned aiNumFiles,
                                       BSHash **apHashArray,
                                       BSHash &arDirectoryHash,
                                       BSHash &arSearchHash,
                                       BSSimpleList<char const *> *apFileNameList,
                                       char const *apBaseFilename);
};

static inline void Free(void *p) {
  MemoryManager::Instance().Deallocate(p, false);
}

// src: PC_PDB_2019 0x141b5b6a0
void ArchiveManager::AddToFileList(BSSimpleList<char const *> *apFileNameList,
                                   char const *apSearchName,
                                   char const *apBaseFilename,
                                   ARCHIVE_TYPE aeArchiveType) {
  if (ArchiveManager_pArchiveList) {
    char const *pbaseFileName = TrimFileName(apSearchName);
    char path[260];
    strcpy_s(path, 260, apBaseFilename);
    char *slash = strrchr(path, '\\');
    if (slash)
      slash[1] = 0;
    if (aeArchiveType == ARCHIVE_ALL)
      aeArchiveType = GetArchiveTypeFromFileExtension(
          pbaseFileName + strlen(pbaseFileName) - 3);
    BSHash **hashArray = 0;
    BSHash directoryHash, searchHash;
    BSHash::MakeDirAndFile(pbaseFileName, directoryHash, searchHash);
    unsigned count = 0;
    for (BSSimpleList<char const *> *n = apFileNameList; n; n = n->m_pkNext)
      if (n->m_item)
        ++count;
    for (ArchivePtr archive : *ArchiveManager_pArchiveList) {
      if (archive &&
          (archive->types & static_cast<unsigned short>(aeArchiveType))) {
        hashArray =
            AddArchiveToFileList(archive, count, hashArray, directoryHash,
                                 searchHash, apFileNameList, path);
        if (hashArray)
          break;
      }
    }
    if (hashArray) {
      for (unsigned i = 0; i < count; ++i)
        Free(hashArray[i]);
      Free(hashArray);
    }
  }
}
}   // namespace f4m_141b5b6a0

// @f4 0x141b5b8c0
// ArchiveManager::AddArchiveToFileList   archive.cpp:1133
namespace f4m_141b5b8d0 {
extern __declspec(thread) uint32_t etMemContextS;

struct CRITICAL_SECTION {
    uint8_t ucData[0x28];
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
}

struct AutoMemContext {
    uint32_t uiOldContext;
    AutoMemContext(uint32_t auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

inline void* operator new(size_t, void* apPtr) { return apPtr; }
void* operator new[](size_t aSize);

class BSHash {
public:
    enum HASHPROCESS {
        HASH_DEFAULT = 0
    };
    BSHash(const char* apString, HASHPROCESS aeProcess = HASH_DEFAULT);
    int32_t WildCardCompare(BSHash& arOther);
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    uint64_t uiHash;
};

void QuickSortHashArray(BSHash** appArray, int32_t aiLow, int32_t aiHigh);

struct ArchiveFileEntry {
    BSHash kHash;
    uint32_t uiOffset;
    uint32_t uiSizeAndFlags;
};

struct ArchiveDirEntry {
    BSHash kHash;
    uint32_t uiFileCount;
    uint32_t pad0c;
    ArchiveFileEntry* pFiles;
};

class Archive {
public:
    uint8_t pad00[0x1e8];
    ArchiveDirEntry* pDirectories;
    uint8_t pad1f0[0x20];
    CRITICAL_SECTION csLock;
    uint8_t ucFlags;

    __declspec(noalias) bool FindDirectory(BSHash& arDirHash, uint64_t& aruiDirIndex, const char* apDebugName); // Q14: same TU (BSArchive.cpp); MSVC C2 intramodule escape analysis sees &uiDirIndex does not escape
    char* GetFileString(uint64_t auiDirIndex, uint64_t auiFileIndex);
};

__forceinline void* AllocMemory(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class ArchiveManager {
public:
    static BSHash** AddArchiveToFileList(
        Archive* apArchive,
        uint32_t auiNumHashes,
        BSHash** appHashArray,
        BSHash& arDirHash,
        BSHash& arFileHash,
        BSSimpleList<const char*>* apFileList,
        const char* apPathPrefix);
};

// src: PC_PDB_2019 0x141b5b8d0
BSHash** ArchiveManager::AddArchiveToFileList(
    Archive* apArchive,
    uint32_t auiNumHashes,
    BSHash** appHashArray,
    BSHash& arDirHash,
    BSHash& arFileHash,
    BSSimpleList<const char*>* apFileList,
    const char* apPathPrefix)
{
    AutoMemContext kMemCtx(9);
    EnterCriticalSection(&apArchive->csLock);

    uint64_t uiDirIndex;
    if (apArchive->FindDirectory(arDirHash, uiDirIndex, 0)) {
        if (!appHashArray && auiNumHashes) {
            appHashArray = new BSHash*[auiNumHashes];
            BSSimpleList<const char*>* pCur = apFileList;
            for (uint32_t i = 0; i < auiNumHashes; ++i) {
                const char* pItem = pCur->m_item;
                appHashArray[i] = new BSHash(pItem, BSHash::HASH_DEFAULT);
                pCur = pCur->m_pkNext;
            }
            QuickSortHashArray(appHashArray, 0, static_cast<int32_t>(auiNumHashes - 1));
        }

        ArchiveDirEntry* pDir = &apArchive->pDirectories[uiDirIndex];
        for (uint64_t i = 0; i < pDir->uiFileCount; ++i) {
            ArchiveFileEntry* pFile = &pDir->pFiles[i];
            bool bA = ((apArchive->ucFlags >> 3) & 1) != 0;
            bool bF = (pFile->uiSizeAndFlags >> 31) != 0;
            if (bA != bF) {
                continue;
            }
            if ((pFile->uiSizeAndFlags & 0x7fffffff) == 0) {
                continue;
            }

            int32_t iCmp = arFileHash.WildCardCompare(pFile->kHash);
            if (iCmp == 0) {
                if (auiNumHashes) {
                    bool bFound = false;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = auiNumHashes;
                    uint32_t uiHalf;
                    do {
                        uiHalf = (uiHigh - uiLow) >> 1;
                        uint32_t uiMid = uiLow + uiHalf;
                        if (pFile->kHash.uiHash >= appHashArray[uiMid]->uiHash) {
                            if (pFile->kHash.uiHash > appHashArray[uiMid]->uiHash) {
                                uiLow = uiMid;
                            } else {
                                bFound = true;
                                break;
                            }
                        } else {
                            uiHigh = uiMid;
                        }
                    } while (uiHalf);
                    if (bFound) {
                        continue;
                    }
                }

                char* pFileName = apArchive->GetFileString(uiDirIndex, i);
                size_t ulFileLen = strlen(pFileName);
                size_t ulPrefixLen = strlen(apPathPrefix);
                size_t ulTotalLen = ulPrefixLen + 1 + ulFileLen;
                char* pFullPath = static_cast<char*>(MemoryManager::Instance().Allocate(ulTotalLen, 0, false));
                strcpy_s(pFullPath, ulTotalLen, apPathPrefix);
                strcat_s(pFullPath, ulTotalLen, pFileName);
                if (pFullPath) {
                    if (apFileList->m_item) {
                        BSSimpleList<const char*>* pRaw = static_cast<BSSimpleList<const char*>*>(
                            AllocMemory(sizeof(BSSimpleList<const char*>)));
                        BSSimpleList<const char*>* pNode;
                        if (pRaw) {
                            const char* pOldItem = apFileList->m_item;
                            pRaw->m_pkNext = 0;
                            pRaw->m_item = pOldItem;
                            pNode = pRaw;
                        } else {
                            pNode = 0;
                        }
                        pNode->m_pkNext = apFileList->m_pkNext;
                        apFileList->m_pkNext = pNode;
                        apFileList->m_item = pFullPath;
                    } else {
                        apFileList->m_item = pFullPath;
                    }
                }
            } else if (iCmp < 0) {
                break;
            }
        }
    }

    LeaveCriticalSection(&apArchive->csLock);
    return appHashArray;
}
}   // namespace f4m_141b5b8d0

// @f4 0x141b5bc40
// ArchiveManager::GetRandomFileNameForDirectory   archive.cpp:1239
namespace f4m_141b5bc50 {
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread, *lockSemaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);

enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  enum HASHPROCESS { DIRECTORY = 1 };
  BSHash(const char*, HASHPROCESS);
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};

class BSFileEntry;
class BSDirectoryEntry : public BSHash {
public:
  unsigned uiFiles;
  BSFileEntry *pFiles;
};
class BSArchiveHeader {
public:
  unsigned uiTag, uiVersion, uiHeaderSize, oFlags;
  unsigned uiDirectories, uiFiles, uiDirectoryNamesLength, uiFileNamesLength;
  unsigned short usArchiveType;
};
class BSArchive : public BSArchiveHeader {
public:
  BSDirectoryEntry *pDirectories;
};

// The file base precedes the reference-counted subobject at offset 0x1b0.
class BSFile {
public:
  virtual ~BSFile();
  char streamState[0x1a8];
};
class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
  __int64 ArchiveFileTime;
  size_t uiFileNameArrayOffset, uiLastDirectoryIndex, uiLastFileIndex;
  CRITICAL_SECTION ArchiveCriticalSection;
  unsigned char cArchiveFlags;
  bool FindDirectory(BSHash &, size_t &, const char *);
  char *GetFileString(size_t, size_t);
};

template <class T> class NiPointer;
template <> class NiPointer<Archive> {
public:
  Archive *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(Archive *p) {
    if (m_pObject != p) {
      Archive *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  Archive *operator->() const { return m_pObject; }
  operator Archive *() const { return m_pObject; }
};

typedef NiPointer<Archive> ArchivePtr;
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArray<ArchivePtr, BSTArrayHeapAllocator> {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;
namespace BSRandom { unsigned UnsignedInt(unsigned aMax); }
class ArchiveManager {
public:
  static const char *TrimFileName(const char *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char *apExtension);
  static bool GetRandomFileNameForDirectory(const char *apDirectory, char *apFileName,
                                            ARCHIVE_TYPE aeArchiveType);
};
// src: PC_PDB_2019 0x141b5bc50
bool ArchiveManager::GetRandomFileNameForDirectory(
    const char *apDirectory, char *apFileName, ARCHIVE_TYPE aeArchiveType) {
  bool result = false;
  BSDirectoryEntry *directory = 0;
  size_t uidirectoryIndex = 0;
  apDirectory = TrimFileName(apDirectory);
  if (aeArchiveType == ARCHIVE_ALL && apDirectory[strlen(apDirectory) - 1] != '\\')
    aeArchiveType = GetArchiveTypeFromFileExtension(apDirectory + strlen(apDirectory) - 3);

  BSHash directoryHash(apDirectory, BSHash::DIRECTORY);
  ArchivePtr found;
  Archive *cached = ArchiveManager_spLastArchive;
  if (cached)
    cached->IncRefCount();
  if (cached && (cached->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
      cached->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
    found = cached;
    directory = &found->pDirectories[uidirectoryIndex];
  }

  if (!found) {
    for (const ArchivePtr &entry : *ArchiveManager_pArchiveList) {
      Archive *archive = entry;
      if (!archive)
        continue;
      archive->IncRefCount();
      if (archive != cached &&
          (archive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
          archive->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
        ArchiveManager_spLastArchive = archive;
        found = archive;
        directory = &found->pDirectories[uidirectoryIndex];
        if (directory) {
          archive->DecRefCount();
          break;
        }
      }
      archive->DecRefCount();
    }
  }

  if (found && directory && directory->uiFiles) {
    bool useCriticalSection = true;
    if (found->cArchiveFlags & 0x20)
      useCriticalSection = false;
    if (useCriticalSection)
      EnterCriticalSection(&found->ArchiveCriticalSection);
    unsigned index = BSRandom::UnsignedInt(directory->uiFiles);
    const char *name = found->GetFileString(uidirectoryIndex, index);
    strcpy_s(apFileName, 260, apDirectory);
    char *slash = strrchr(apFileName, '\\');
    // The missing separator path skips both the copy and the unlock.
    if (slash) {
      strcpy_s(slash + 1, 259 - (slash - apFileName), name);
      if (useCriticalSection)
        LeaveCriticalSection(&found->ArchiveCriticalSection);
      result = true;
    }
  }

  if (cached)
    cached->DecRefCount();
  return result;
}
}   // namespace f4m_141b5bc50

// @f4 0x141b5bf90
// ArchiveManager::GetFileNameForSmallestFileInDirectory   archive.cpp:1317
namespace f4m_141b5bfa0 {
// ArchiveManager::GetFileNameForSmallestFileInDirectory
// src: PC_PDB_2019 0x141b5bfa0

class Archive;
class BSDirectoryEntry;

// src: PC_PDB_2019 (member layout)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the current element)
template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PC_PDB_2019 (the array over the shared BSTArray.h base types: begin, end)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

enum ARCHIVE_TYPE
{
};

// src: PC_PDB_2019 (member layout)
class BSHash
{
public:
    enum HASHPROCESS
    {
    };

    BSHash(const char* apString, HASHPROCESS aeProcess);

    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

// src: PC_PDB_2019 (the archive and file classes): only the members this function reads, at the offsets the
// class layouts give.
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry : public BSHash
{
public:
    unsigned int iFiles;
    unsigned int unknown00c;
    BSFileEntry* pFiles;
};

class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unknown008[0x1a8];
};

class BSCriticalSection
{
public:
    CRITICAL_SECTION CriticalSection;
};

class BSArchiveHeader
{
public:
    unsigned char unknown000[0x20];
    unsigned short usArchiveType;
    unsigned char unknown022[6];
};

class BSArchive : public BSArchiveHeader
{
public:
    BSDirectoryEntry* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& auiDirectoryIndex, const char* apDirectoryName);
    char* GetFileString(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex);

    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    unsigned char unknown239[7];
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
};

class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
    static bool GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList (src: PC_PDB_2019)
extern NiPointer<Archive> ArchiveManager_spLastArchive;   // ArchiveManager::spLastArchive (src: PC_PDB_2019)

// src: PC_PDB_2019 0x141b5bfa0
bool ArchiveManager::GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    unsigned __int64 uidirectoryIndex = 0;
    bool bResult = false;
    const char* pDirectoryName = TrimFileName(apDirectory);
    if (aeArchiveType == 0xffff && pDirectoryName[strlen(pDirectoryName) - 1] != '\\')
        aeArchiveType = GetArchiveTypeFromFileExtension(pDirectoryName + strlen(pDirectoryName) - 3);

    BSHash directoryHash(pDirectoryName, static_cast<BSHash::HASHPROCESS>(1));
    BSDirectoryEntry* pDirectory = 0;   // Q14: declared before spArchive (the game zeroes it first; the other order swaps the two stores)
    NiPointer<Archive> spArchive;
    NiPointer<Archive> spLastArchive = ArchiveManager_spLastArchive;
    if (spLastArchive && (spLastArchive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spLastArchive->FindDirectory(directoryHash, uidirectoryIndex, 0))
    {
        spArchive = spLastArchive;
        pDirectory = &spArchive->pDirectories[uidirectoryIndex];
    }
    if (!spArchive)
    {
        for (NiPointer<Archive> spCurrent : *ArchiveManager_pArchiveList)
        {
            if (spCurrent && spCurrent != spLastArchive && (spCurrent->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spCurrent->FindDirectory(directoryHash, uidirectoryIndex, 0))
            {
                ArchiveManager_spLastArchive = spCurrent;
                spArchive = spCurrent;
                pDirectory = &spArchive->pDirectories[uidirectoryIndex];
                if (pDirectory)
                    break;
            }
        }
    }

    if (spArchive && pDirectory && pDirectory->iFiles)
    {
        bool bLocked = true;
        if (spArchive->cArchiveFlags & 0x20)
            bLocked = false;
        else
            EnterCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);

        unsigned int uiSmallestSize = 0xffffffff;
        unsigned int uiSmallestIndex = 0;
        for (unsigned int i = 0; i < pDirectory->iFiles; ++i)
        {
            unsigned int uiSize = pDirectory->pFiles[i].iSize & 0x3fffffff;
            if (uiSize < uiSmallestSize)
            {
                uiSmallestSize = uiSize;
                uiSmallestIndex = i;
            }
        }

        char* pFileString = spArchive->GetFileString(uidirectoryIndex, uiSmallestIndex);
        strcpy_s(apFileName, 260, pDirectoryName);
        char* pSlash = strrchr(apFileName, '\\');
        if (pSlash)
        {
            strcpy_s(pSlash + 1, 260 - (pSlash + 1 - apFileName), pFileString);
            if (bLocked)
                LeaveCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141b5bfa0

// @f4 0x141b5c300
// ArchiveManager::InvalidateFileInArchives   archive.cpp:1406
namespace f4m_141b5c310 {
typedef unsigned __int64 ArchiveIndex;

class BSHash {
public:
  unsigned __int64 value;
  int compare(const BSHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};

struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};

struct FileRecord {
  BSHash name;
  unsigned int size;
  unsigned int uiSizeAndFlags;               // +0x0c
  bool alternate() const { return (uiSizeAndFlags >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (uiSizeAndFlags & 0x7fffffff) != 0;
  }
};

struct DirectoryRecord {
  BSHash name;
  unsigned int count;
  FileRecord *pFiles;                        // +0x10
};

extern bool ArchiveManager_bCheckRuntimeCollisions;

class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;                            // +0x1b0
  char archiveHead[0xc];                     // +0x1c0..+0x1cc
  unsigned int archiveFlags;                 // +0x1cc
  char folderIndex[0x10];                    // +0x1d0..+0x1e0
  unsigned short usArchiveTypes;             // +0x1e0
  DirectoryRecord *pDirectories;             // +0x1e8
  char lookupState[0x18];                    // +0x1f0..+0x208
  ArchiveIndex lastFile;                     // +0x208
  char directoryState[0x28];                 // +0x210..+0x238
  unsigned char flags;                       // +0x238

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool Archive_CheckInvalidateFile(const FileRecord *, const char *) const;
  const char *Archive_GetFileString(ArchiveIndex, ArchiveIndex) const;
};

extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash, unsigned __int64 &aruiDirectoryIndex, char const *apFileName);

// Same-TU Archive::FindFileInDirectory body (free-function C signature for @f4-second-body) provides
// non-escaping points-at summary for uiFileIndex so Schedule issues pDirectories load before [rsp+0x40].
// @f4-second-body 0x141b5d8a0
bool Archive_FindFileInDirectory(Archive *archive, ArchiveIndex folderIndex,
                   BSHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  DirectoryRecord &folder = archive->pDirectories[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.count) {
    const FileRecord &file = folder.pFiles[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        // Cache-hit path at 0x141b5d8a0+0x00c3 jumps directly to the shared return block at +0x0200.
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.count;
    if (folder.count) {
      const FileRecord *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.pFiles[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const FileRecord &file = *entry;
      if (!order && file.available(archive->flags, includeBoth) &&
          !archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        archive->lastFile = index;
        if (path && ArchiveManager_bCheckRuntimeCollisions && archive->hasNames()) {
          char baseName[_MAX_PATH];
          _splitpath_s(path, 0, 0, 0, 0, baseName, sizeof(baseName), 0, 0);
          if (_stricmp(archive->Archive_GetFileString(folderIndex, index), baseName))
            found = false;
        }
      }
    }
  }
done:
  return found;
}

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
};

class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};

struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};

struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};

extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static void InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes);
};

// src: PC_PDB_2019 0x141b5c310
void ArchiveManager::InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes) {
  ArchiveArray *list = ArchiveManager_pArchiveList;
  ArchiveIterator it = list->begin();
  Archive **end = list->end();
  for (; it != end; ++it) {
    ArchivePtr archive(*it);
    if (archive.ptr->usArchiveTypes & static_cast<unsigned short>(aiArchiveTypes)) {
      unsigned __int64 uiDirectoryIndex;
      unsigned __int64 uiFileIndex;
      if (Archive_FindDirectory(archive.ptr, arDirectoryHash, uiDirectoryIndex, 0)) {
        unsigned __int64 uiDirectory = uiDirectoryIndex;
        if (Archive_FindFileInDirectory(archive.ptr, uiDirectory, arFileHash, uiFileIndex, 0, false)) {
          FileRecord *pFile = archive.ptr->pDirectories[uiDirectory].pFiles + uiFileIndex;
          pFile->uiSizeAndFlags &= 0x80000000;
        }
      }
    }
  }
}
}   // namespace f4m_141b5c310

// @f4 0x141b5c770
// ArchiveManager::InvalidateFile   archive.cpp:789
namespace f4m_141b5c780 {
class Archive;

// src: PDB 1.10.155 (BSHash, 8 bytes)
class BSHash
{
public:
    const unsigned __int64& Hash() const { return *reinterpret_cast<const unsigned __int64*>(this); }

    int Compare(BSHash& arHash)
    {
        if (Hash() < arHash.Hash())
            return -1;
        if (Hash() > arHash.Hash())
            return 1;
        return 0;
    }

    static void MakeDirAndFile(const char* apFileName, BSHash& arDirectoryHash, BSHash& arFileNameHash);

    unsigned char cLast;   // 0x00
    unsigned char cLast2;  // 0x01
    unsigned char cLength; // 0x02
    unsigned char cFirst;  // 0x03
    unsigned int iCRC;     // 0x04
};

// src: PDB 1.10.155 (BSFileEntry, 0x10 bytes)
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;   // 0x08
    unsigned int iOffset; // 0x0c
};

// src: PDB 1.10.155 (BSDirectoryEntry, 0x18 bytes)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles; // 0x08
    unsigned int unk00c;  // 0x0c
    BSFileEntry* pFiles;  // 0x10
};

// src: PDB 1.10.155 (BSArchiveHeader, 0x24 bytes)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag; // 0x00
    };

    unsigned int uiTag;                  // 0x00
    unsigned int uiVersion;              // 0x04
    unsigned int uiHeaderSize;           // 0x08
    ArchiveFlag oFlags;                  // 0x0c
    unsigned int uiDirectories;          // 0x10
    unsigned int uiFiles;                // 0x14
    unsigned int uiDirectoryNamesLength; // 0x18
    unsigned int uiFileNamesLength;      // 0x1c
    unsigned short usArchiveType;        // 0x20
    unsigned short unk022;               // 0x22
};

// src: PDB 1.10.155 (BSArchive, 0x30 bytes)
class BSArchive : public BSArchiveHeader
{
public:
    unsigned int unk024;            // 0x24
    BSDirectoryEntry* pDirectories; // 0x28
};

// src: PDB 1.10.155 (BSFile, 0x1b0 bytes)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unk008[0x1a8]; // 0x008
};

// src: PDB 1.10.155 (BSCriticalSection, 0x28 bytes)
class BSCriticalSection
{
public:
    unsigned char unk000[0x28]; // 0x00
};

// src: PDB 1.10.155 (Archive, 0x260 bytes)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    inline bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    // Q14: noalias models same-unit /GL+/LTCG knowledge that FindFileInDirectory does not modify pDirectories
    __declspec(noalias) bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash,
                                                 unsigned __int64& aruiFileIndex, const char* apFileName,
                                                 bool abSkipSecondaryArchiveCheck);
    inline bool InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
    inline bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName);
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);

    __int64 ArchiveFileTime;                   // 0x1f0
    unsigned __int64 uiFileNameArrayOffset;    // 0x1f8
    unsigned __int64 uiLastDirectoryIndex;     // 0x200
    unsigned __int64 uiLastFileIndex;          // 0x208
    BSCriticalSection ArchiveCriticalSection;  // 0x210
    unsigned char cArchiveFlags;               // 0x238
    char* pDirectoryStringArray;               // 0x240
    unsigned __int64* pDirectoryStringOffsets; // 0x248
    char* pFileNameStringArray;                // 0x250
    unsigned __int64** pFileNameStringOffsets; // 0x258
};

// src: PDB 1.10.155 (NiPointer, 8 bytes)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject; // 0x00
};

// src: PDB 1.10.155 (BSTArrayConstIterator, 8 bytes)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent; // 0x00
};

// src: PDB 1.10.155 (BSTArrayIterator, 8 bytes)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (BSTArray, 0x18 bytes)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ArchiveManager)
class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static bool InvalidateFile(const char* apFileName);
};

extern bool ArchiveManager_bCheckRuntimeCollisions;                                                   // ArchiveManager::bCheckRuntimeCollisions
extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList

// src: PC_PDB_2019 0x141b5d700
inline bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName)
{
    if (cArchiveFlags & 1)
        return false;

    bool bfound = false;
    unsigned __int64 itempLastDirectoryIndex = uiLastDirectoryIndex;
    if (itempLastDirectoryIndex < uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex]) == 0)
    {
        aruiDirectoryIndex = itempLastDirectoryIndex;
        bfound = true;
    }
    else
    {
        uiLastFileIndex = (unsigned __int64)-1;
        if (uiDirectories)
        {
            unsigned __int64 ilowerBound = 0;
            unsigned __int64 iupperBound = uiDirectories;
            unsigned __int64 icurrent = 0;
            unsigned __int64 ioffset = 1;
            int icompare = 0;
            while (ioffset)
            {
                ioffset = (iupperBound - ilowerBound) >> 1;
                icurrent = ilowerBound + ioffset;
                icompare = arDirectoryHash.Compare(pDirectories[icurrent]);
                if (icompare < 0)
                    iupperBound = icurrent;
                else if (icompare > 0)
                    ilowerBound = icurrent;
                else
                    break;
            }
            if (icompare == 0)
            {
                aruiDirectoryIndex = icurrent;
                bfound = true;
                uiLastDirectoryIndex = icurrent;
                if (apFileName && ArchiveManager_bCheckRuntimeCollisions && (oFlags.uiFlag & 1))
                {
                    char pdirectoryName[260];
                    _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, 0, 0, 0, 0);
                    if (_stricmp(GetDirectoryString(icurrent), pdirectoryName))
                        bfound = false;
                }
            }
        }
    }
    return bfound;
}

// src: PC_PDB_2019 0x141b5de40
inline bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false))
    {
        BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[uifileIndex];
        pFileEntry->iOffset &= 0x80000000;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141b5deb0
inline bool Archive::InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uidirectoryIndex;
    if (FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        return InvalidateFile(uidirectoryIndex, arFileNameHash, 0);
    return false;
}

// src: PC_PDB_2019 0x141b5c780
bool ArchiveManager::InvalidateFile(const char* apFileName)
{
    bool bRet = false;
    if (ArchiveManager_pArchiveList)
    {
        BSHash directoryHash;
        BSHash filenameHash;
        BSHash::MakeDirAndFile(TrimFileName(apFileName), directoryHash, filenameHash);
        for (auto& rspArchive : *ArchiveManager_pArchiveList)
        {
            // Q14: explicit pointer + refcount keeps archive in rdi, directory index in rbx, and releases before bRet
            Archive* pArchive = rspArchive;
            if (pArchive)
                pArchive->IncRefCount();
            if (pArchive->InvalidateFile(directoryHash, filenameHash, 0))
            {
                pArchive->DecRefCount();
                bRet = true;
                break;
            }
            pArchive->DecRefCount();
        }
    }
    return bRet;
}
}   // namespace f4m_141b5c780

// @f4 0x141b5cbd0
// Archive::Archive   archive.cpp:1619
namespace f4m_141b5cbe0 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}
inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}
void* op_new_array(size_t size);
inline void* operator new[](size_t size) { return op_new_array(size); }

struct CriticalSectionData { void* debugInfo; long lockCount; long recursionCount; void* owningThread; void* lockSemaphore; uint64_t spinCount; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CriticalSectionData* section);
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

extern long NiRefObject_ms_uiObjects;
extern uint8_t ArchiveManager_bInvalidateOlderFiles;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

enum BSFileMode_FUN_141b54c50 { BSFILE_READ = 0 };
// src: RTTI (BSFile)
class BSFile {
public:
    BSFile(const char* name, BSFileMode_FUN_141b54c50 mode, size_t bufferSize, bool text);
    virtual ~BSFile();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t DoRead(void* buffer, size_t bytes);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual size_t GetSize();
    void BSFile_Open(bool a, bool b);
    void BSFile_ChangeBufferSize(uint32_t size);
    void RefreshSize() { GetSize(); }
    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }
    uint64_t position;
    char unk10[0x3c];
    bool good;
    char unk4d[0x13];
    int32_t bufferPosition;
    char unk64[8];
    char fileName[0x114];
    uint64_t truePosition;
    char unk188[0x28];
};

struct ArchiveFile {
    uint64_t hash;
    uint32_t size;
    uint32_t offset;
    ArchiveFile() : size(0), offset(0) {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveFolder {
    uint64_t hash;
    uint32_t fileCount;
    ArchiveFile* files;
    ArchiveFolder() : fileCount(0), files(0) {}
};
struct NameOffset {
    uint64_t value;
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveHeader_FUN_141b69a30 {
    ArchiveHeader_FUN_141b69a30();
    uint32_t magic;
    uint32_t version;
    uint32_t headerSize;
    uint32_t archiveFlags;
    uint32_t folderCount;
    uint32_t fileCount;
    uint32_t folderNameLength;
    uint32_t fileNameLength;
    uint16_t fileFlags;
    uint16_t pad;
};
struct ArchiveData {
    ArchiveHeader_FUN_141b69a30 header;
    ArchiveFolder* folders;
    ArchiveData() : folders(0) {}
};

void ArchiveManager_InvalidateFileInArchives(ArchiveFolder* folder, ArchiveFile* file, uint32_t flags);

// src: RTTI (Archive, its BSFile and NiRefObject vtables)
class Archive : public ArchiveData, public BSFile, public NiRefObject {
public:
    Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();
    virtual size_t DoRead(void* buffer, size_t bytes);
    void ReadFiles(ArchiveFile* files, uint32_t count) { Read(files, (size_t)count * sizeof(ArchiveFile)); }
    bool Archive_QLoadStrings();
    void Archive_FindNewerAndInvalidate();
    int64_t fileTime;
    int64_t namesOffset;
    int64_t cacheIndex;
    int64_t cacheOffset;
    CriticalSectionData lock;
    uint8_t status;
    char* folderNames;
    uint64_t* folderNameOffsets;
    char* fileNames;
    NameOffset** fileNameOffsets;
};

// src: PC_PDB_2019 0x141b5cbe0
Archive::Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives)
    : BSFile(apArchiveName, BSFILE_READ, auiBufferSize, false)
{
    InitializeCriticalSection(&lock);
    cacheIndex = -1;
    cacheOffset = -1;
    folders = 0;
    folderNames = 0;
    folderNameOffsets = 0;
    fileNames = 0;
    fileNameOffsets = 0;
    status = 0;
    namesOffset = 0;
    BSFile_Open(false, false);
    if (!good) return;
    if (abSecondaryArchive) status |= 8;
    Read(&header, 0x24);
    if (header.magic != 0x415342 || header.version > 0x68) {
        status |= 1;
        return;
    }
    if (header.version < 0x68) header.archiveFlags &= ~0x100;
    if (!(status & 8)) {
        GetTickCount64();
        uint64_t* diskFolders = new uint64_t[header.folderCount];
        folders = new ArchiveFolder[header.folderCount];
        Read(diskFolders, (size_t)header.folderCount * 8);
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(diskFolders, false);
        if ((header.archiveFlags & 1) && Archive_QLoadStrings()) {
            status |= 0x10;
            folderNames = new char[header.folderNameLength];
            folderNameOffsets = new uint64_t[header.folderCount];
        }
        if ((bool)((header.archiveFlags >> 1) & 1) && Archive_QLoadStrings()) {
            status |= 0x20;
            fileNames = new char[header.fileNameLength];
            fileNameOffsets = new NameOffset*[header.folderCount];
        }
        uint32_t folderNameOffset = 0;
        for (uint32_t i = 0; i < header.folderCount; ++i) {
            if (header.archiveFlags & 1) {
                uint8_t clength;
                Read(&clength, 1);
                if (Archive_QLoadStrings()) {
                    Read(folderNames + folderNameOffset, clength);
                    folderNameOffsets[i] = folderNameOffset;
                    folderNameOffset += clength;
                } else {
                    char tempBuffer[256];
                    Read(tempBuffer, clength);
                }
            }
            ArchiveFile* files = new ArchiveFile[folders[i].fileCount];
            ReadFiles(files, folders[i].fileCount);
            folders[i].files = files;
        }
        uint64_t fileNameOffset = 0;
        if ((bool)((header.archiveFlags >> 1) & 1)) {
            namesOffset = bufferPosition != -1 ? bufferPosition : truePosition;
            if (Archive_QLoadStrings()) {
                Read(fileNames, header.fileNameLength);
                for (uint64_t i = 0; i < header.folderCount; ++i) {
                    fileNameOffsets[i] = new NameOffset[folders[i].fileCount];
                    for (uint64_t j = 0; j < folders[i].fileCount; ++j) {
                        fileNameOffsets[i][j].value = fileNameOffset;
                        fileNameOffset += (uint32_t)strlen(fileNames + fileNameOffset) + 1;
                    }
                }
            }
        }
        GetTickCount64();
    }
    struct _stat64i32 stats;
    _stat64i32(fileName, &stats);
    fileTime = stats.st_mtime;
    if (!(status & 8)) {
        if (ArchiveManager_bInvalidateOlderFiles) {
            GetTickCount64();
            Archive_FindNewerAndInvalidate();
            GetTickCount64();
        }
        if (abInvalidateOtherArchives) {
            for (uint32_t i = 0; i < header.folderCount; ++i) {
                uint32_t folder = i;
                for (uint32_t j = 0; j < folders[folder].fileCount; ++j)
                    ArchiveManager_InvalidateFileInArchives(&folders[folder], &folders[folder].files[j], header.fileFlags);
            }
        }
    }
    BSFile_ChangeBufferSize(0x2800);
    RefreshSize();
}
}   // namespace f4m_141b5cbe0

// @f4 0x141b5dac0
// Archive::GetFile   archive.cpp:2329
namespace f4m_141b5dad0 {
class Archive;
class BSFileEntry;
class BSSystemFile;
template <class TChar, int ICapacity, template <class, class> class TPolicy> class BSStringT;
template <class TUnit, class TAllocatorRoot> class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class, members and method names)
class BSHash
{
public:
    BSHash();

    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

// src: PDB 1.10.155 (class, base, members and method names)
class BSFileEntry : public BSHash
{
public:
    BSFileEntry();
    bool GetCheckedFileFlag() const { return (iOffset >> 31) & 1; }
    bool GetCompressionFlag() const { return (iSize >> 30) & 1; }

    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry;

// src: PDB 1.10.155 (class, base and members)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles;
    unsigned int unknown00c;
    BSFileEntry* pFiles;
};

// src: PDB 1.10.155 (class, nested member, members and method names)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag;
    };

    unsigned int uiTag;
    unsigned int uiVersion;
    unsigned int uiHeaderSize;
    BSArchiveHeader::ArchiveFlag oFlags;
    unsigned int uiDirectories;
    unsigned int uiFiles;
    unsigned int uiDirectoryNamesLength;
    unsigned int uiFileNamesLength;
    unsigned short usArchiveType;
};

// src: PDB 1.10.155 (class, base, member at its offset, the size 0x30 and method name with its parameter)
class BSArchive : public BSArchiveHeader
{
public:
    bool IsFileEntryInArchive(BSFileEntry* apFileEntry) const;
    bool QCompressed() const { return (oFlags.uiFlag >> 2) & 1; }

    unsigned char unknown024[4];
    BSDirectoryEntry* pDirectories;
};

// src: PDB 1.10.155 (class template, member and method names with their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pObject = m_pObject;
            m_pObject = apObject;
            if (pObject)
                pObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            if (arPtr.m_pObject)
                arPtr.m_pObject->IncRefCount();
            T* pObject = m_pObject;
            m_pObject = arPtr.m_pObject;
            if (pObject)
                pObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and GetIndex with
// aWhere); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class, virtual slots 0 to 6, the size 0x10, gaps named by their offset)
class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiOffset) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes) = 0;

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (enum OpenMode, class, base, virtual slots 7 to 8, members at their offsets, the size 0x50)
class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    virtual ~NiFile();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes);
    virtual operator bool() const;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);

    bool Flush();

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned char unknown038[0x10];
    NiFile::OpenMode m_eMode;
    bool m_bGood;
};

// src: PDB 1.10.155 (class, base, virtual slots 9 to 17 with overload groups in descending slot order,
// members at their offsets, the size 0x1b0)
class BSFile : public NiFile
{
public:
    virtual ~BSFile();
    virtual bool Open(bool abOpen, bool abTextMode);
    virtual bool OpenByFilePointer(BSSystemFile* apFile);
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 GetLine(char* pBuffer, unsigned __int64 uiMaxBytes, wchar_t cMark);
    virtual unsigned __int64 WriteString(const BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, bool abBinary);
    virtual unsigned __int64 WriteString(const BSStringT<char, -1, DynamicMemoryManagementPol>& arString, bool abBinary);
    virtual bool Exist();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes);
    virtual operator bool() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);

    bool bUseAuxBuffer;
    unsigned char unknown051[7];
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    unsigned char unknown191[7];
    unsigned char unknown198[0x18];
};

// src: PDB 1.10.155 (class, member and the size 0x28)
class BSCriticalSection
{
public:
    unsigned char unknown000[0x28];
};

// src: PDB 1.10.155 (class, bases, the destructor, the constructor, members at their offsets, the size 0x260 and
// method names with their parameters)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    Archive(char* apArchiveName, unsigned __int64 auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();

    bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    bool FindFileInDirectory(unsigned __int64 aiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& aruiFileIndex, const char* apFileName, bool abSkipSecondaryArchiveCheck);
    class ArchiveFile* GetFile(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex, unsigned __int64 auiBufferSize, const char* apFileName);

    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    unsigned char unknown239[7];
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
};


// src: PDB 1.10.155 (class, base, members, the constructor with its parameters and ReadFromArchive with its parameters)
class ArchiveFile : public BSFile
{
    friend class Archive;
protected:
    ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
public:
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset);

    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PDB 1.10.155 (class, base, members and the constructor with its parameters)
class CompressedArchiveFile : public ArchiveFile
{
    friend class Archive;
protected:
    CompressedArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
public:
    unsigned __int64 StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount);

    void* pZStream;
    char* pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

// src: PDB 1.10.155 (class, members, the static member and their parameters)
class ArchiveManager
{
public:
    static void InvalidateFileInArchives(BSHash& arDirectoryHash, BSHash& arFileHash, unsigned int aiArchiveTypes);
    static class Archive* GetArchiveForFileEntry(class BSFileEntry* apFileEntry);

    static BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* pArchiveList;
    static NiPointer<Archive> spLastArchive;
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList
extern NiPointer<Archive> ArchiveManager_spLastArchive;                                     // ArchiveManager::spLastArchive

// forced inline: a plain inline measured 280 B against 355 B for the target (the operator stays out of line)
__forceinline void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }    // src: PC_PDB_2019 0x1400030d0
inline void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }          // src: PC_PDB_2019 0x140003110

// src: PC_PDB_2019 0x141b5dad0
ArchiveFile* Archive::GetFile(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex, unsigned __int64 auiBufferSize, const char* apFileName)
{
    ArchiveFile* pArchiveFile = 0;   // Q14: result file pointer, the single-result form, kept for the bytes (the PDB lists no such local); the early-return form measured 337 B against 355 B
    BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[auiFileIndex];    // the directory/file entry, read again after the allocation (written at each use it is 413 B against 355 B)
    if (pFileEntry && !(pFileEntry->GetCheckedFileFlag() ^ ((cArchiveFlags >> 3) & 1)))
    {
        unsigned int uiOffset = pFileEntry->iOffset & 0x7fffffff;    // the masked offset, used in the test and in both constructor calls (written at each use it is 372 B against 355 B)
        if (uiOffset)
        {
            if (pFileEntry->GetCompressionFlag() == QCompressed())
                pArchiveFile = new ArchiveFile(apFileName, this, uiOffset, pFileEntry->iSize & 0x3fffffff, auiBufferSize);
            else
                pArchiveFile = new CompressedArchiveFile(apFileName, this, uiOffset, pFileEntry->iSize & 0x3fffffff, auiBufferSize);
        }
    }
    return pArchiveFile;
}
}   // namespace f4m_141b5dad0

// @f4 0x141b5f1f0
// CompressedArchiveFile::CompressedArchiveFile   archive.cpp:3565
namespace f4m_141b5f200 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// zlib's stream, as its public header declares it (zlib 1.2.7).  src: zlib.h
struct internal_state;
struct z_stream_s {
    const unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    const char* msg;
    internal_state* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};
// zlib's inflateInit_ and inflateEnd, called by placeholder (the shared symbol map does not bind them).
// src: modding community (Buffout 4 PDB names)
int inflateInit(z_stream_s* strm, const char* version, int stream_size);
int inflateEnd_f(z_stream_s* strm);

// A stream of bytes.  src: PC_PDB_2019 (class name); virtual order src: reasoned
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    // src: PC_PDB_2019 (bound name of the override)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
    // Reads bytes and moves the position on.  src: reasoned
    unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }
    unsigned __int64 uiAbsoluteCurrentPos;   // +08
};
class Archive;
// A file inside an archive.  src: PC_PDB_2019 (class name); layout src: reasoned
class ArchiveFile : public NiBinaryStream {
protected:
    // src: PC_PDB_2019 (bound name)
    ArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
    uint8_t pad10[0x1b0];
};
// The largest read buffer.  src: reasoned
extern unsigned __int64 ArchiveManager_uiArchiveFileBufferSizeS;
// A block from the game's heap.  src: reasoned
inline void* HeapAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
// A zlib stream with its inflate state in the same block.  src: reasoned
struct ArchiveInflateStream {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    z_stream_s kStream;
    uint8_t kState[0x1be8];
};

// A compressed file inside an archive.  src: PC_PDB_2019 (class name, field names and types)
class CompressedArchiveFile : public ArchiveFile {
protected:
    // src: PC_PDB_2019 (bound name)
    CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
private:
    // src: PC_PDB_2019 (bound name)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    void* pZStream;                              // +1C0
    char* pUncompressedBuffer;                   // +1C8
    unsigned __int64 uiUncompressedFileSize;     // +1D0
    unsigned __int64 uiUncompressedBufferSize;   // +1D8
    unsigned __int64 uiUncompressedBufferPos;    // +1E0
    unsigned __int64 uiUncompressedBufferReadSize;   // +1E8
};

// Reads the uncompressed size, starts an inflate stream and makes the read buffer; frees the stream when zlib
// refuses it.  src: PC_PDB_2019 0x141b5f200
CompressedArchiveFile::CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset,
    unsigned __int64 auiSize, unsigned __int64 auiFlags) : ArchiveFile(apName, apArchive, aiOffset, auiSize, auiFlags),
    pZStream(0), pUncompressedBuffer(0), uiUncompressedFileSize(0), uiUncompressedBufferSize(0),
    uiUncompressedBufferPos(0), uiUncompressedBufferReadSize(0)
{
    Read(&uiUncompressedFileSize, 8);
    ArchiveInflateStream* pBlock = new ArchiveInflateStream;
    pZStream = &pBlock->kStream;
    static_cast<z_stream_s*>(pZStream)->zalloc = 0;
    static_cast<z_stream_s*>(pZStream)->zfree = 0;
    static_cast<z_stream_s*>(pZStream)->opaque = 0;
    static_cast<z_stream_s*>(pZStream)->avail_in = 0;
    static_cast<z_stream_s*>(pZStream)->next_in = 0;
    static_cast<z_stream_s*>(pZStream)->state = reinterpret_cast<internal_state*>(pBlock->kState);
    if (inflateInit(static_cast<z_stream_s*>(pZStream), "1.2.7", sizeof(z_stream_s)) != 0) {
        inflateEnd_f(static_cast<z_stream_s*>(pZStream));
        delete static_cast<ArchiveInflateStream*>(pZStream);
        pZStream = 0;
    } else {
        unsigned __int64 uiSize = uiUncompressedFileSize;
        uiUncompressedBufferSize = uiSize < ArchiveManager_uiArchiveFileBufferSizeS ? uiSize : ArchiveManager_uiArchiveFileBufferSizeS;
        pUncompressedBuffer = static_cast<char*>(HeapAllocate(uiUncompressedBufferSize));
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
    }
}
}   // namespace f4m_141b5f200
