#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiRTTI;
class NiStream;

class NiStringPalette : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiStringPalette();
public:
    NiStringPalette(unsigned int);
    virtual ~NiStringPalette();
    char *GetBasePointer() const { return m_pcBuffer; }
    unsigned int AddString(const char *);
protected:
    bool FindString(const char *, unsigned int &);
    void ReallocateBuffer();
public:
    static const NiRTTI ms_RTTI;
protected:
    char *m_pcBuffer;
    unsigned int m_uiAllocatedSize;
    unsigned int m_uiEndOfBuffer;
};

#include "gamebryo/corelibs/nianimation/nistringpalette.inl"
