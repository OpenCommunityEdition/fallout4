#pragma once

class NiFilename {
public:
    NiFilename(const char *pcFullPath);
    void SetDir(const char *pcDir);
    void SetDrive(const char *pcDrive);
    void SetExt(const char *pcExt);
    void SetFilename(const char *pcFname);
    void SetPlatformSubDir(const char *pcSubDir);
    const char *GetDir() const { return m_acDir; }
    const char *GetDrive() const;
    const char *GetExt() const;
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
