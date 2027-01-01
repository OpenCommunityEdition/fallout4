#pragma once

class NiPath {
public:
    static bool IsRelative(const char *pcPath);
    static bool IsUniqueAbsolute(const char *pcPath);
    static unsigned __int64 ConvertToRelative(char *pcRelativePath, unsigned __int64 stRelBytes, const char *pcAbsolutePath, const char *pcRelativeToHere);
    static unsigned __int64 ConvertToAbsolute(char *pcAbsolutePath, unsigned __int64 stAbsBytes, const char *pcRelativePath, const char *pcRelativeToHere);
    static unsigned __int64 ConvertToAbsolute(char *pcPath, unsigned __int64 stPathBytes);
    static unsigned __int64 ConvertToAbsolute(char *pcPath, unsigned __int64 stPathBytes, const char *pcRelativeToHere);
    static void RemoveSlashDotSlash(char *pcPath);
    static void RemoveDotDots(char *pcPath);
    static bool GetCurrentWorkingDirectory(char *pcPath, unsigned __int64 stDestSize);
    static bool GetExecutableDirectory(char *pcPath, unsigned __int64 auiDestSize);
    static bool Standardize(char *pcPath);
    static void ReplaceInvalidFilenameCharacters(char *pcFilename, char cReplacement);
protected:
    static char *StripAbsoluteBase(char *pcAbsolutePath) { return (char *)StripAbsoluteBase((const char *)pcAbsolutePath); }
    static const char *StripAbsoluteBase(const char *pcAbsolutePath);
};
