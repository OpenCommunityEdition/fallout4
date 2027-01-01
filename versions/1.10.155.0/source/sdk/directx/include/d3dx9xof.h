#pragma once
#include <windows.h>
#include <objidl.h>

struct ID3DXFile;
struct ID3DXFileData;
struct ID3DXFileEnumObject;
struct ID3DXFileSaveData;
struct ID3DXFileSaveObject;

struct _D3DXF_FILELOADRESOURCE {
    HINSTANCE__ * hModule;  // 0x0
    const char * lpName;  // 0x8
    const char * lpType;  // 0x10
};

struct _D3DXF_FILELOADMEMORY {
    const void * lpMemory;  // 0x0
    unsigned __int64 dSize;  // 0x8
};

struct ID3DXFile : public IUnknown {
    virtual long CreateEnumObject(const void *, unsigned long, ID3DXFileEnumObject **) = 0;
    virtual long CreateSaveObject(const void *, unsigned long, unsigned long, ID3DXFileSaveObject **) = 0;
    virtual long RegisterTemplates(const void *, unsigned __int64) = 0;
    virtual long RegisterEnumTemplates(ID3DXFileEnumObject *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXFileSaveObject : public IUnknown {
    virtual long GetFile(ID3DXFile **) = 0;
    virtual long AddDataObject(const _GUID &, const char *, const _GUID *, unsigned __int64, const void *, ID3DXFileSaveData **) = 0;
    virtual long Save() = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXFileSaveData : public IUnknown {
    virtual long GetSave(ID3DXFileSaveObject **) = 0;
    virtual long GetName(char *, unsigned __int64 *) = 0;
    virtual long GetId(_GUID *) = 0;
    virtual long GetType(_GUID *) = 0;
    virtual long AddDataObject(const _GUID &, const char *, const _GUID *, unsigned __int64, const void *, ID3DXFileSaveData **) = 0;
    virtual long AddDataReference(const char *, const _GUID *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXFileEnumObject : public IUnknown {
    virtual long GetFile(ID3DXFile **) = 0;
    virtual long GetChildren(unsigned __int64 *) = 0;
    virtual long GetChild(unsigned __int64, ID3DXFileData **) = 0;
    virtual long GetDataObjectById(const _GUID &, ID3DXFileData **) = 0;
    virtual long GetDataObjectByName(const char *, ID3DXFileData **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3DXFileData : public IUnknown {
    virtual long GetEnum(ID3DXFileEnumObject **) = 0;
    virtual long GetName(char *, unsigned __int64 *) = 0;
    virtual long GetId(_GUID *) = 0;
    virtual long Lock(unsigned __int64 *, const void **) = 0;
    virtual long Unlock() = 0;
    virtual long GetType(_GUID *) = 0;
    virtual int IsReference() = 0;
    virtual long GetChildren(unsigned __int64 *) = 0;
    virtual long GetChild(unsigned __int64, ID3DXFileData **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
