#pragma once
#include <windows.h>
#include <objidl.h>

// As in the SDK: no padding in the structures of XAudio2
#pragma pack(push, 1)

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_PROCESS_BUFFER_PARAMETERS;
struct XAPO_REGISTRATION_PROPERTIES;
struct tWAVEFORMATEX;

struct XAPO_REGISTRATION_PROPERTIES {
    _GUID clsid;  // 0x0
    wchar_t FriendlyName[256];  // 0x10
    wchar_t CopyrightInfo[256];  // 0x210
    unsigned int MajorVersion;  // 0x410
    unsigned int MinorVersion;  // 0x414
    unsigned int Flags;  // 0x418
    unsigned int MinInputBufferCount;  // 0x41c
    unsigned int MaxInputBufferCount;  // 0x420
    unsigned int MinOutputBufferCount;  // 0x424
    unsigned int MaxOutputBufferCount;  // 0x428
};

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS {
    const tWAVEFORMATEX * pFormat;  // 0x0
    unsigned int MaxFrameCount;  // 0x8
};

enum XAPO_BUFFER_FLAGS {
    XAPO_BUFFER_SILENT,
    XAPO_BUFFER_VALID,
};

struct XAPO_PROCESS_BUFFER_PARAMETERS {
    void * pBuffer;  // 0x0
    XAPO_BUFFER_FLAGS BufferFlags;  // 0x8
    unsigned int ValidFrameCount;  // 0xc
};

struct __declspec(uuid("A90BC001-E897-E897-55E4-9E4700000000")) IXAPO : public IUnknown {
    virtual long GetRegistrationProperties(XAPO_REGISTRATION_PROPERTIES **) = 0;
    virtual long IsInputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **) = 0;
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **) = 0;
    virtual long Initialize(const void *, unsigned int) = 0;
    virtual void Reset() = 0;
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *) = 0;
    virtual void UnlockForProcess() = 0;
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int) = 0;
    virtual unsigned int CalcInputFrames(unsigned int) = 0;
    virtual unsigned int CalcOutputFrames(unsigned int) = 0;
};

struct __declspec(uuid("A90BC001-E897-E897-55E4-9E4700000001")) IXAPOParameters : public IUnknown {
    virtual void SetParameters(const void *, unsigned int) = 0;
    virtual void GetParameters(void *, unsigned int) = 0;
};

#pragma pack(pop)
