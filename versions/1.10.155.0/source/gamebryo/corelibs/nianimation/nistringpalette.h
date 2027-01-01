#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiRTTI;
class NiStream;

class NiStringPalette : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiStringPalette();
public:
    NiStringPalette(unsigned int);
    virtual ~NiStringPalette();
    char * GetBasePointer() const;
    unsigned int AddString(const char *);
protected:
    bool FindString(const char *, unsigned int &);
    void ReallocateBuffer();
public:
    static const NiRTTI ms_RTTI;
protected:
    char * m_pcBuffer;  // 0x10
    unsigned int m_uiAllocatedSize;  // 0x18
    unsigned int m_uiEndOfBuffer;  // 0x1c
};
