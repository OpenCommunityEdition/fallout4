#pragma once

class NiSearchPath;

class NiSearchPath {
public:
    typedef NiSearchPath *(*SEARCHPATHCREATEFUNC)();
    virtual ~NiSearchPath();
    virtual void Reset();
    virtual bool GetNextSearchPath(char *pcPath, unsigned int uiStringLen);
    NiSearchPath();
    void SetFilePath(const char *pcFilePath);
    void SetReferencePath(const char *pcReferencePath);
    static void SetDefaultPath(const char *);
    static const char *GetDefaultPath();
    static void SetSearchPathCreateCallback(NiSearchPath *(*pFunc)()) { spSearchPathCreateCallback = pFunc; }
    static NiSearchPath *GetSearchPath();
protected:
    static NiSearchPath *(*spSearchPathCreateCallback)();
    static char ms_acDefPath[260];
    unsigned int m_uiNextPath;
    char m_acFilePath[260];
    char m_acReferencePath[260];
};
