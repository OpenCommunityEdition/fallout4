#pragma once
#include <string.h>

class NiFilename {
public:
    NiFilename(const char *pcFullPath);
    void SetDir(const char *pcDir) { strcpy_s(m_acDir, sizeof(m_acDir), pcDir); }
    void SetDrive(const char *pcDrive) { strcpy_s(m_acDrive, sizeof(m_acDrive), pcDrive); }
    void SetExt(const char *pcExt) { strcpy_s(m_acExt, sizeof(m_acExt), pcExt); }
    void SetFilename(const char *pcFname) { strcpy_s(m_acFname, sizeof(m_acFname), pcFname); }
    void SetPlatformSubDir(const char *pcSubDir) { strcpy_s(m_acSubDir, sizeof(m_acSubDir), pcSubDir); }
    const char *GetDir() const { return m_acDir; }
    const char *GetDrive() const;
    const char *GetExt() const { return m_acExt; }
    const char *GetFilename() const { return m_acFname; }
    const char *GetPlatformSubDir() const;
    bool GetFullPath(char *pcFullPath, unsigned int uiStrLen) const;
private:
    void Splitpath(const char *pcStr);
    bool Makepath(char *apcStr, unsigned __int64 auiStrLen) const;
    char m_acDir[256];
    char m_acDrive[3];
    char m_acExt[256];
    char m_acFname[256];
    char m_acSubDir[256];
};
