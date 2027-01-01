#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x141b3de00
// NiPath::IsUniqueAbsolute   nipath.cpp:20
namespace f4m_141b3de10 {
extern "C" bool NiPath_IsRelative(void* self);
extern "C" char* NiPath_StripAbsoluteBase(void* self);
extern "C" char* imp_strstr;
extern "C" char* imp_strcpy_s;
extern "C" char DAT_142d20040;

extern "C" bool NiPath_IsUniqueAbsolute(void* self)
{
    if (NiPath_IsRelative(self)) {
        return false;
    }
    char* s = NiPath_StripAbsoluteBase(self);
    if (strstr(s, &DAT_142d20040) != nullptr) {
        return false;
    }
    char buffer[0x110];
    strcpy_s(buffer, 0x104, s);
    return true;
}
}   // namespace f4m_141b3de10

// @f4 0x141b3de70
// NiPath::ConvertToRelative   nipath.cpp:42
namespace f4m_141b3de80 {
void NiPath_RemoveDotDots(char *path);
char *NiPath_StripAbsoluteBase(char *path);

// src: Windows path normalization and relative directory construction.
size_t NiPath_ConvertToRelative(char *relative, size_t capacity, const char *path,
                     const char *baseDirectory) {
  size_t length = strlen(path);
  if (capacity <= length)
    return 0;
  if (length >= 260)
    return 0;

  char target[260];
  char base[260];
  strcpy_s(target, sizeof(target), path);
  strcpy_s(base, sizeof(base), baseDirectory);
  if (base[strlen(base) - 1] != '\\')
    strcat_s(base, sizeof(base), "\\");
  NiPath_RemoveDotDots(target);
  NiPath_RemoveDotDots(base);
  char *targetTail = NiPath_StripAbsoluteBase(target);
  char *baseTail = NiPath_StripAbsoluteBase(base);
  size_t rootLength = targetTail - target;
  if (rootLength != size_t(baseTail - base))
    return 0;
  if (_strnicmp(target, base, rootLength))
    return 0;

  strcpy_s(relative, capacity, ".\\");
  char common[260];
  strcpy_s(common, sizeof(common), baseTail);
  length = strlen(common);
  if (length >= 1 && common[length - 1] == '\\')
    common[length - 1] = 0;

  char *separator;
  do {
    if (_strnicmp(targetTail, common, strlen(common)) == 0)
      break;
    strcat_s(relative, capacity, "..\\");
    separator = strrchr(common, '\\');
    if (separator)
      *separator = 0;
    else
      common[0] = 0;
  } while (separator);
  size_t prefix = strlen(common);
  if (targetTail[prefix] == '\\')
    ++prefix;
  strcat_s(relative, capacity, targetTail + prefix);
  return strlen(relative);
}
}   // namespace f4m_141b3de80

// @f4 0x141b3e0d0
// NiPath::ConvertToAbsolute   nipath.cpp:154
namespace f4m_141b3e0e0 {
extern char DAT_142c4bc50[];
void NiPath_RemoveDotDots(char *path);

// src: reasoned name - builds a normalized path from a directory and a name.
size_t NiPath_ConvertToAbsolute(char *dst, size_t dstSize, const char *path)
{
    size_t pathLen = strlen(path);
    bool addSep = path[pathLen - 1] != '\\';
    size_t nameLen = strlen(dst);
    size_t total = pathLen + nameLen + (addSep ? 1 : 0) + 1;

    char buf[0x20a];
    size_t bufLen;
    if (total > 0x20a) {
        buf[0] = 0;
        bufLen = 0;
    } else {
        strcpy_s(buf, 0x20a, path);
        if (addSep)
            strcat_s(buf, 0x20a, DAT_142c4bc50);
        strcat_s(buf, 0x20a, dst);
        NiPath_RemoveDotDots(buf);
        bufLen = strlen(buf);
    }

    if (bufLen < dstSize) {
        strcpy_s(dst, dstSize, buf);
        return bufLen;
    }
    dst[0] = 0;
    return 0;
}
}   // namespace f4m_141b3e0e0

// @f4 0x141b3e1e0
// NiPath::ConvertToAbsolute   nipath.cpp:175
namespace f4m_141b3e1f0 {
// Fills the buffer with the caller's request.  src: reasoned name
extern "C" bool NiPath_GetCurrentWorkingDirectory(char* aBuffer, unsigned int aSize);

// Feeds the buffer back through the parser.  src: reasoned name
extern "C" int NiPath_ConvertToAbsolute(void* aArg1, void* aArg2, const char* aBuffer);

// Parses the request through a stack buffer.  src: reasoned name
int NiPath_ConvertToAbsolute_2(void* aArg1, void* aArg2)
{
    char buffer[0x104];
    if (!NiPath_GetCurrentWorkingDirectory(buffer, 0x104))
        return 0;
    return NiPath_ConvertToAbsolute(aArg1, aArg2, buffer);
}
}   // namespace f4m_141b3e1f0

// @f4 0x141b3e240
// NiPath::ConvertToAbsolute   nipath.cpp:184
namespace f4m_141b3e250 {
// src: PC_PDB_2019 0x141b3e250
//
// NiPath::ConvertToAbsolute joins a relative path onto the directory it is relative to, folds
// away its dot-dot components and reports the length of the resulting absolute path, or zero
// when the caller's buffer cannot hold it.

class NiPath
{
public:
    static void RemoveDotDots(char* apcPath);
    static unsigned __int64 ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                              char const* pcRelativePath, char const* pcRelativeToHere);
};

unsigned __int64 NiPath::ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                           char const* pcRelativePath, char const* pcRelativeToHere)
{
    unsigned __int64 uiHereLength = strlen(pcRelativeToHere);
    bool bNeedSeparator = pcRelativeToHere[uiHereLength - 1] != '\\';
    unsigned __int64 uiRelativeLength = strlen(pcRelativePath);

    unsigned __int64 uiTotalLength = uiHereLength + uiRelativeLength + (bNeedSeparator ? 1 : 0) + 1;
    if (stAbsBytes < uiTotalLength)
    {
        if (stAbsBytes)
            pcAbsolutePath[0] = 0;
        return 0;
    }

    strcpy_s(pcAbsolutePath, stAbsBytes, pcRelativeToHere);
    if (bNeedSeparator)
        strcat_s(pcAbsolutePath, stAbsBytes, "\\");
    strcat_s(pcAbsolutePath, stAbsBytes, pcRelativePath);

    RemoveDotDots(pcAbsolutePath);

    return strlen(pcAbsolutePath);
}
}   // namespace f4m_141b3e250

// @f4 0x141b3e330
// NiPath::RemoveSlashDotSlash   nipath.cpp:229
namespace f4m_141b3e340 {
class NiPath
{
public:
    static void RemoveSlashDotSlash(char* pcPath);
};

// src: PC_PDB_2019 0x141b3e340
void NiPath::RemoveSlashDotSlash(char* pcPath)
{
    char acSlashDotSlash[4] = "\\.\\";
    char* pcFound = strstr(pcPath, acSlashDotSlash);
    while (pcFound)
    {
        strcpy_s(pcFound, strlen(pcFound), pcFound + 2);
        pcFound = strstr(pcPath, acSlashDotSlash);
    }
}
}   // namespace f4m_141b3e340

// @f4 0x141b3e3a0
// NiPath::RemoveDotDots   nipath.cpp:245
namespace f4m_141b3e3b0 {
extern "C" bool NiPath_IsRelative(char* path);   // NiPath::IsRelative
extern "C" char* NiPath_StripAbsoluteBase(char* path);  // NiPath::StripAbsoluteBase

namespace NiPath {

// NiPath::RemoveDotDots  // src: PDB 1.10.155
void RemoveDotDots(char* pcPath)
{
    // Remove any "\.\" that remain in the path.
    const char acSlashDotSlash[] = "\\.\\";
    char* pcNext = strstr(pcPath, acSlashDotSlash);
    while (pcNext)
    {
        size_t uiLen = strlen(pcNext);
        const char* pcAfterDotSlash = pcNext + 2;
        strcpy_s(pcNext, uiLen, pcAfterDotSlash);
        pcNext = strstr(pcPath, acSlashDotSlash);
    }

    char* pcPtr;
    if (NiPath_IsRelative(pcPath))
    {
        pcPtr = pcPath;
        while (pcPtr && (*pcPtr == '.' || *pcPtr == '\\'))
        {
            pcPtr++;
        }
    }
    else
    {
        pcPtr = NiPath_StripAbsoluteBase(pcPath);
    }

    if (!pcPtr)
        return;

    size_t stLen = strlen(pcPtr);
    char* pcEndPlusOne = pcPtr + (stLen + 1);
    const char acSlashDotDot[] = "\\..";

    char* pcNextDir = strstr(pcPtr, acSlashDotDot);
    while (pcNextDir)
    {
        *pcNextDir = 0;
        char* pcLastDir = strrchr(pcPtr, '\\');
        if (pcLastDir)
        {
            pcNextDir += 3;
        }
        else
        {
            if (pcNextDir + 3)
            {
                pcNextDir += 4;
            }
            else
            {
                pcNextDir += 3;
            }
            pcLastDir = pcPtr;
        }
        for (int i = 0; i < pcEndPlusOne - pcNextDir; i++)
        {
            pcLastDir[i] = pcNextDir[i];
        }
        pcNextDir = strstr(pcPtr, acSlashDotDot);
    }
}

} // namespace NiPath
}   // namespace f4m_141b3e3b0

// @f4 0x141b3e520
// NiPath::Standardize   nipath.cpp:332
namespace f4m_141b3e530 {
// Always false (a trivial override).
bool NiPath_Standardize()
{
    return false;
}
}   // namespace f4m_141b3e530

// @f4 0x141b3e530
// NiPath::ReplaceInvalidFilenameCharacters   nipath.cpp:356
namespace f4m_141b3e540 {
// Replaces every character that is not allowed in a file name with replacement.
void NiPath_ReplaceInvalidFilenameCharacters(char* name, char replacement) {
    size_t length = strlen(name);
    char* p = name;
    for (size_t i = 0; i < length; ++i, ++p) {
        switch (*p) {
        case '"':
        case '*':
        case '/':
        case ':':
        case '<':
        case '>':
        case '?':
        case '\\':
        case '|':
            *p = replacement;
            break;
        }
    }
}
}   // namespace f4m_141b3e540

// @f4 0x141b3e600
// NiPath::StripAbsoluteBase   nipath.h:75
namespace f4m_141b3e610 {
void NiPath_StripAbsoluteBase();

void NiPath_StripAbsoluteBase_2(void)
{
    NiPath_StripAbsoluteBase();
    return;
}
}   // namespace f4m_141b3e610
