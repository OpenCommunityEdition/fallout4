#pragma once
#include <windows.h>
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class FileFinder;
template <class T> class BSSimpleList;

class FileFinder {
public:
    enum FILE_LOCATION {
        NOTFOUND,
        HARDDRIVE,
        ARCHIVE,
        CACHE,
    };
    enum LOOKIN_FLAGS {
        SKIP_NONE,
        SKIP_ARCHIVE,
        SKIP_CWD,
        SKIP_PATHS = 4,
    };
    FileFinder(const char * apBasePath, int aiFileLogging, bool abUseDDXTextures);
    ~FileFinder();
    static FileFinder & Finder();
    static FileFinder::FILE_LOCATION Locate(const char * apName, char * apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    static void AddPath(const char * apPath);
    static const char * GetPath(unsigned int);
    static unsigned int GetNumPaths();
    static void RemovePath(unsigned int);
    static void Close();
    static bool AccessFile(const char * apName, NiFile::OpenMode aeMode);
    static NiFile * GetFile(const char * apName, NiFile::OpenMode aeMode, unsigned int aiSize, unsigned int aiArchiveType);
    static NiFile * GetFile(const char * apName, NiFile::OpenMode aeMode, unsigned int aiSize);
    static bool BuildFileArray(const char * apSearchFilename, BSTArray<BSFixedString, BSTArrayHeapAllocator> & arFiles);
    static BSSimpleList<const char *> * BuildFileList(const char * apSearchName, const char * apBaseFilename, unsigned int aiArchiveType, BSSimpleList<const char *> * apFileList);
    static BSSimpleList<const char *> * BuildFileList(const char * apSearchName, const char * apBaseFilename);
    static BSSimpleList<const char *> * BuildSingleFileList(const char * apSearchName, const char * apBaseFilename, unsigned int aiArchiveType, BSSimpleList<const char *> * apFileList);
    static BSSimpleList<const char *> * BuildSingleFileList(const char * apSearchName, const char * apBaseFilename, BSSimpleList<const char *> * apFileList);
    static void DeleteFileNameList(BSSimpleList<const char *> *& apFilenameList);
    const char * Path(unsigned int aiIndex);
    unsigned int NumPaths();
    void _RemovePath(unsigned int aiIndex);
    FileFinder::FILE_LOCATION Exist(const char * apName, char * apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    void _AddPath(const char * apPath);
    static bool GetFileTime(const char * apFileName, _FILETIME & arFileTime, unsigned int aiArchiveType);
    static bool GetFileTime(const char * apFileName, _FILETIME & arFileTime);
    static void CombineFileNames(char * apBase, char * apAddition, char * apOutput);
protected:
    FileFinder::FILE_LOCATION LookForFile(char * apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    FileFinder::FILE_LOCATION LookForFile(char * apFilePath, unsigned int aiFlags);
    bool SearchCWD(int, int);
    bool SearchAlternateSubdirectories(int, int);
    static unsigned int PlatformBuildFileList(const char * apSearchName, const char * apBaseFilename, BSSimpleList<const char *> * apFileList);
    static bool PlatformFindSingleFile(const char * apSearchName);
    static bool PlatformGetFileTime(const char * apFileName, _FILETIME & arFileTime);
    static FileFinder * pFinder;
    static bool bUseDDXTextures;
    BSTArray<const char *, BSTArrayHeapAllocator> PathA;  // 0x0
};
