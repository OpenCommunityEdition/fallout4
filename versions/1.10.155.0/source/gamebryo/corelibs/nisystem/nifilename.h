#pragma once

class NiFilename {
public:
    NiFilename(const char * pcFullPath);
    void SetDir(const char * pcDir);
    void SetDrive(const char * pcDrive);
    void SetExt(const char * pcExt);
    void SetFilename(const char * pcFname);
    void SetPlatformSubDir(const char * pcSubDir);
    const char * GetDir() const;
    const char * GetDrive() const;
    const char * GetExt() const;
    const char * GetFilename() const;
    const char * GetPlatformSubDir() const;
    bool GetFullPath(char * pcFullPath, unsigned int uiStrLen) const;
private:
    void Splitpath(const char * pcStr);
    bool Makepath(char * apcStr, unsigned __int64 auiStrLen) const;
    char m_acDir[256];  // 0x0
    char m_acDrive[3];  // 0x100
    char m_acExt[256];  // 0x103
    char m_acFname[256];  // 0x203
    char m_acSubDir[256];  // 0x303
};
