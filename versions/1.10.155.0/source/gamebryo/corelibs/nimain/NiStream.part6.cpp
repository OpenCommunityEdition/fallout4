#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <type_traits>
#include <intrin.h>
#include <windows.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <cstring>
#include "NiObject.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x141bb94b0
// NiStream::RemoveAllObjects   nistream.cpp:396
namespace f4m_141bb94c0 {
extern "C" {
__declspec(dllimport) void EnterCriticalSection(void* cs);
__declspec(dllimport) void LeaveCriticalSection(void* cs);
void NiTLargeArray_RemoveAll(void* obj);
void NiTLargeArray_RemoveAll_2(void* obj);
}

extern char NiStream_ms_kCleanupCriticalSection;

struct Context {
    char pad0[0x340];
    uint32_t* array;      // 0x340
    uint32_t capacity;    // 0x348
    uint32_t count;       // 0x34c
    uint32_t field_350;   // 0x350
    char pad354[4];       // 0x354
    char obj358[0x20];    // 0x358
    char obj378[0x40];    // 0x378
};

void NiStream_RemoveAllObjects(Context* ctx)
{
    EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll(&ctx->obj358);
    NiTLargeArray_RemoveAll_2(&ctx->obj378);

    for (uint32_t i = 0; i < ctx->count; ++i) {
        ctx->array[i] = 0;
    }

    ctx->count = 0;
    ctx->field_350 = 0;

    LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace f4m_141bb94c0

// @f4 0x141bb9630
// NiStream::Save   nistream.cpp:1434
namespace f4m_141bb9640 {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) int strncpy_s(char* dest, size_t size, const char* src, size_t count);
extern "C" void NiPath_Standardize(void* self);
extern "C" void* NiFile_GetFile(void* self, int a, int b);

struct Cls_141bb9640 {
    uint8_t unk00[0x208];
    char buf208[0x104];
    uint8_t unk30c[0x2e4];
    char buf5f0[0x104];
};

extern "C" bool NiStream_Save(Cls_141bb9640* self, const char* src)
{
    char* rdi = self->buf208;
    strcpy_s(rdi, 0x104, src);
    NiPath_Standardize(rdi);
    if (rdi != nullptr && rdi[0] != 0) {
        strncpy_s(self->buf5f0, 0x104, rdi, 0x103);
        NiPath_Standardize(self->buf5f0);
    } else {
        self->buf5f0[0] = 0;
    }
    void* obj = NiFile_GetFile(rdi, 1, 0x8000);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[1])(obj)) {
            void** selfVtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(selfVtbl[4])(self, obj);
            void** objVtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
            return r;
        }
        void** objVtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
    }
    return false;
}
}   // namespace f4m_141bb9640

// @f4 0x141bb9720
// NiStream::Load   nistream.cpp:1034
namespace f4m_141bb9730 {
// The memory stream the target fills.  src: reasoned name
struct NiMemStream {
    char bytes[0x38];
};

// The object whose first virtual consumes the stream.  src: reasoned name
struct StreamConsumer {
    virtual void Unused00();
    virtual bool Consume(NiMemStream* stream);  // slot 1
};

// Initialises a memory stream over the given block.  src: reasoned name
extern "C" void NiMemStream_ctor(NiMemStream* self, void* data, size_t size);

// Destroys the memory stream.  src: reasoned name
extern "C" void NiMemStream_dtor(NiMemStream* self);

// Builds a stream over the arguments and hands it to the consumer.
// src: reasoned name
bool NiStream_Load(StreamConsumer* self, void* data, size_t size)
{
    NiMemStream stream;
    NiMemStream_ctor(&stream, data, size);

    bool result = self->Consume(&stream);

    NiMemStream_dtor(&stream);
    return result;
}
}   // namespace f4m_141bb9730

// @f4 0x141bb97d0
// NiStream::Load   nistream.cpp:1044
namespace f4m_141bb97e0 {
class NiObject;
class NiSearchPath;

// NiBinaryStream and NiStream are not in the shared headers yet; the layouts are the
// 2019 PDB's.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;              // 0x08

    unsigned long long m_uiAbsoluteCurrentPos;      // 0x08
};

// Stand-ins for the member types of NiStream: only their sizes matter here.
struct BSStreamHeader { char m_acOpaque[456]; };
struct NiStreamGroupArray { char m_acOpaque[48]; };
struct NiStreamObjectArray { char m_acOpaque[32]; };
struct NiStreamSizeArray { char m_acOpaque[32]; };
struct NiStreamStringArray { char m_acOpaque[32]; };

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);      // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual bool LoadStream();                      // 0x70

    BSStreamHeader      m_BSStreamHeader;               // 0x008
    NiStreamGroupArray  m_kGroups;                      // 0x1d0
    unsigned int        m_uiNifFileVersion;             // 0x200
    unsigned int        m_uiNifFileUserDefinedVersion;  // 0x204
    char                m_acFileName[260];              // 0x208
    bool                m_bSaveLittleEndian;            // 0x30c
    bool                m_bSourceIsLittleEndian;        // 0x30d
    NiSearchPath*       m_pkSearchPath;                 // 0x310
    NiStreamObjectArray m_kObjects;                     // 0x318
    NiStreamSizeArray   m_kObjectSizes;                 // 0x338
    NiStreamObjectArray m_kTopObjects;                  // 0x358
    NiStreamStringArray m_kFixedStrings;                // 0x378
    NiBinaryStream*     m_pkIstr;                       // 0x398
    NiBinaryStream*     m_pkOstr;                       // 0x3a0
};

// src: PC_PDB_2019 0x141bb97e0
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    // Q14: the result is set to false before the stream is tested, the bad-stream branch
    // comes first, and each branch clears m_pkIstr itself. With one clear after the if, or
    // with the good-stream test first, the result no longer holds its register across the
    // stream test and the first virtual call is made through a different register.
    bool bResult = false;
    if (!*pkIstr)
    {
        m_pkIstr = 0;
    }
    else
    {
        m_pkIstr = pkIstr;
        bResult = LoadStream();
        m_pkIstr = 0;
    }
    return bResult;
}
}   // namespace f4m_141bb97e0

// @f4 0x141bb9820
// NiStream::Save   nistream.cpp:1471
namespace f4m_141bb9830 {
// Saves the stream's objects to an output stream: the output is set for the save and cleared after it; returns what the save returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0F and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// NiStream::Save(NiBinaryStream*): its address is slot 04 of the symbol map's NiStream vtable (src: CommonLibF4 NiStream.h).
bool NiStream::Save(NiBinaryStream* output)
{
    ostr = output;
    bool result = SaveStream();
    ostr = NULL;
    return result;
}
}   // namespace f4m_141bb9830

// @f4 0x141bb9880
// NiStream::GetVersionFromString   nistream.cpp:1612
namespace f4m_141bb9890 {
namespace crt {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) char* strtok_s(char* str, const char* delim, char** context);
extern "C" __declspec(dllimport) int atoi(const char* str);
}

extern "C" const char DAT_142c4bb84[];

// Parses a dotted string such as "1.2.3.4" into one 32-bit value, first part in the top byte.
unsigned int NiStream_GetVersionFromString(const char* text)
{
    char buffer[16];
    char* context;
    crt::strcpy_s(buffer, 16, text);
    int shift = 0x18;
    unsigned int result = 0;
    char* token = crt::strtok_s(buffer, DAT_142c4bb84, &context);
    while (token) {
        result |= crt::atoi(token) << shift;
        shift -= 8;
        token = crt::strtok_s(0, DAT_142c4bb84, &context);
    }
    return result;
}
}   // namespace f4m_141bb9890

// @f4 0x141bb9900
// NiStream::SetLastError   nistream.cpp:361
namespace f4m_141bb9910 {
struct Obj {
    char m_pad[0x4e8];
    int m_value;
};

void NiStream_SetLastError(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141bb9910

// @f4 0x141bb9910
// NiStream::LoadCString   nistream.cpp:1498
namespace f4m_141bb9920 {
extern "C" void* NiMalloc(int64_t size);

struct Cls_141bb9920 {
    uint8_t unk00[0x398];
    void* unk398;
};

struct Reader_141bb9920 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" void NiStream_LoadCString(Cls_141bb9920* self, void** out)
{
    Reader_141bb9920* reader = static_cast<Reader_141bb9920*>(self->unk398);
    int32_t count;
    void** vtbl = *reinterpret_cast<void***>(reader);
    uint64_t read = reinterpret_cast<uint64_t(*)(void*, int32_t*, int)>(vtbl[5])(reader, &count, 4);
    reader->unk08 += read;
    if (count > 0) {
        void* buf = NiMalloc(static_cast<int64_t>(count + 1));
        *out = buf;
        Reader_141bb9920* reader2 = static_cast<Reader_141bb9920*>(self->unk398);
        void** vtbl2 = *reinterpret_cast<void***>(reader2);
        uint64_t read2 = reinterpret_cast<uint64_t(*)(void*, void*, int64_t)>(vtbl2[5])(reader2, buf, static_cast<int64_t>(count));
        reader2->unk08 += read2;
        reinterpret_cast<uint8_t*>(*out)[static_cast<int64_t>(count)] = 0;
        return;
    }
    *out = nullptr;
}
}   // namespace f4m_141bb9920

// @f4 0x141bb99b0
// NiStream::SaveCString   nistream.cpp:1530
namespace f4m_141bb99c0 {
// src: PC_PDB_2019 0x141bb99c0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveCString(const char* pcString);

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

void NiStream::SaveCString(const char* pcString)
{
    unsigned int uiLength = pcString ? (unsigned int)strlen(pcString) : 0;
    NiStreamSaveBinary(*m_pkOstr, uiLength);
    if (uiLength)
        m_pkOstr->Write(pcString, uiLength);
}
}   // namespace f4m_141bb99c0

// @f4 0x141bb9ae0
// NiStream::SaveFixedString   nistream.cpp:1588
namespace f4m_141bb9af0 {
// src: PC_PDB_2019 0x141bb9af0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;
    bool operator!() const;
    bool operator==(const BSFixedString& kString) const { return pString == kString.pString; }

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedString(const BSFixedString& kString);

    unsigned int GetStringID(const BSFixedString& kString)
    {
        if (kString.QString() == 0)
            return (unsigned int)-1;
        for (unsigned int ui = 0; ui < m_kFixedStrings.GetSize(); ui++)
        {
            if (kString == m_kFixedStrings.GetAt(ui))
                return ui;
        }
        return (unsigned int)-1;
    }

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// The link ID written for a null string.
extern const unsigned int NiStream_NULL_LINKID;

void NiStream::SaveFixedString(const BSFixedString& kString)
{
    if (!kString)
    {
        NiStreamSaveBinary(*m_pkOstr, NiStream_NULL_LINKID);
    }
    else
    {
        unsigned int uiStringID = GetStringID(kString);
        NiStreamSaveBinary(*m_pkOstr, uiStringID);
    }
}
}   // namespace f4m_141bb9af0

// @f4 0x141bb9cc0
// NiStream::RegisterFixedString   nistream.cpp:423
namespace f4m_141bb9cd0 {
// Layout of the part of BSStream this function touches: the container at +0x378 receives items that are not
// already in the array at +0x380 (a data pointer, a capacity and a count).
struct BSStream {
    unsigned char prefix[0x378];
    void* insertContainer;
    void** arrayData;
    uint32_t arrayCapacity;
    uint32_t arraySize;
};

// Out-of-line helpers this function calls.
void* BSFixedString_QString(void** item);
void NiTLargeArray_AddFirstEmpty(void* container, void** item);

// Returns true after either finding the item in the array or adding it to the insert container.
bool NiStream_RegisterFixedString(BSStream* self, void** item) {
    if (BSFixedString_QString(item) != NULL) {
        int index = -1;
        for (uint32_t i = 0; i < self->arraySize; ++i) {
            if (*item == self->arrayData[i]) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            return true;
        }
    }
    NiTLargeArray_AddFirstEmpty(&self->insertContainer, item);
    return true;
}
}   // namespace f4m_141bb9cd0

// @f4 0x141bb9f40
// NiStream::GetLinkIDFromObject   nistream.cpp:513
namespace f4m_141bb9f50 {
// The link ID registered for an object while saving, or 0xFFFFFFFF when it has none (or no object is given).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's hash map of pointers (layout and virtual slots after CommonLibF4 NiTMapBase.h).
template <class Key, class T>
class NiTPointerMap
{
public:
    struct Item
    {
        Item* next;
        Key first;
        T second;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t hash_function(Key key) const;
    virtual bool key_eq(Key left, Key right) const;

    // Finds the key; on success stores its value and returns true.
    bool Lookup(Key key, T& value) const
    {
        uint32_t bucket = hash_function(key);
        for (Item* item = _data[bucket]; item; item = item->next)
        {
            if (key_eq(key, item->first))
            {
                value = item->second;
                return true;
            }
        }
        return false;
    }

    uint32_t _capacity;
    Item** _data;
};

// src: RTTI (NiStream); registerMap after CommonLibF4 NiStream.h.
class NiStream
{
public:
    virtual ~NiStream();
    uint32_t NiStream_GetLinkIDFromObject(const NiObject* object) const;

    unsigned char unknown008[0x3A8];
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
};

uint32_t NiStream::NiStream_GetLinkIDFromObject(const NiObject* object) const
{
    if (!object)
        return 0xFFFFFFFF;
    uint32_t id = 0xFFFFFFFF;
    registerMap.Lookup(object, id);
    return id;
}
}   // namespace f4m_141bb9f50

// @f4 0x141bb9fd0
// NiStream::ReadLinkID   nistream.cpp:458
namespace f4m_141bb9fe0 {
struct Object;
class Type1_398;
struct Local8;
struct Type_146a8cb08;
struct Elem4_8;

struct Object
{
	char pad00[0x398];
	Type1_398* p398;
};

class Type1_398
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5(void*, unsigned int);
	unsigned __int64 u8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type_146a8cb08
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem4_8
{
	unsigned int u0;
};

extern __declspec(thread) Type_146a8cb08* DAT_146a8cb08;

void NiStream_ReadLinkID(Object* apThis)
{
	Local8 kLocal8;
	Type1_398* v0 = (Type1_398*)apThis->p398;
	unsigned __int64 r0 = v0->V5(&kLocal8, 4);
	v0->u8 = v0->u8 + r0;
	Type_146a8cb08* v1 = (Type_146a8cb08*)DAT_146a8cb08;
	unsigned int v2 = v1->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&v1->k0);
	unsigned int r1 = v1->k18.AddUninitialized(kLocalm18, v2, 4);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem4_8* v3 = (Elem4_8*)&((Elem4_8*)v1->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	unsigned int v4 = kLocal8.u0;
	v3->u0 = v4;
	}
	}
}
}   // namespace f4m_141bb9fe0

// @f4 0x141bba060
// NiStream::ReadMultipleLinkIDs   nistream.cpp:489
namespace f4m_141bba070 {
extern unsigned char DAT_142c49db8[];
extern __declspec(thread) unsigned char DAT_146a8cb00[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void NiStream_ReadLinkID(__int64);

int NiStream_ReadMultipleLinkIDs(__int64 a0)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    unsigned int v1023;
    unsigned int v1025;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    unsigned int v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    int v_lh0;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    __int64 t9;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (__int64)(*(__int64*)((char*)(v1003)));
    v1007 = (unsigned int)((int)4);
    v1008 = (__int64)(v1003);
    v1013 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1006) + 40)))((__int64)(v1008), (__int64)(v1005), (int)((int)(v1007)));
    v1023 = (unsigned int)((int)4);
    *(__int64*)((char*)(v1003) + 8) += v1013;
    v1025 = (unsigned int)((int)2816);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)(*(__int64*)DAT_146a8cb00));
    v1029 = (__int64)((__int64)DAT_142c49db8);
    v1030 = (unsigned int)(*(int*)((char*)(v1028) + 16));
    v1031 = (__int64)(v1028 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1028);
    v1036 = (int)BSTArrayBase_AddUninitialized((__int64)(v1031), (__int64)(v1027), (int)((int)(v1030)), (int)((int)(v1023)));
    if (v1036 != (unsigned int)(-1)) {
        v1045 = (unsigned int)(v1036);
        v1046 = (__int64)(*(__int64*)((char*)(v1028) + 8));
        t9 = (__int64)(v1045 << (int)2);
        v1047 = (__int64)(v1046 + t9);
        if (v1047 != (__int64)0) {
            v1048 = (unsigned int)(v_lh0);
            *(int*)((char*)(v1047)) = (int)(v1048);
        }
    }
    v1049 = (unsigned int)(v_lh0);
    v1050 = (unsigned int)((unsigned int)0);
    if (v1049 != (unsigned int)0) {
        do {
            v1051 = (__int64)(v1004);
            NiStream_ReadLinkID((__int64)(v1051));
            v1049 = (unsigned int)(v_lh0);
            v1050 = (unsigned int)(v1050 + (unsigned int)1);
        } while (v1050 < v1049);
    }
    return (int)((int)(v1049));
}
}   // namespace f4m_141bba070

// @f4 0x141bba120
// NiStream::ResolveLinkID   nistream.cpp:465
namespace f4m_141bba130 {
class DispatchInterface141bba130_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiStream_ResolveLinkID(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bba130_25*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint32_t value5 = outputValue1;
    if (!(value5 != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x320);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    return value7;
}
}   // namespace f4m_141bba130

// @f4 0x141bba190
// NiStream::GetObjectFromLinkID   nistream.cpp:476
namespace f4m_141bba1a0 {
// TLS index for the game's thread-local block  // src: PDB 1.10.155
extern "C" unsigned tls_index;

// Thread-local NiStream link ID table at .tls offset 0xb08
// The pointer at this offset points to a struct whose offset+8 holds the uint32_t array
struct NiStreamLinkTable
{
    char pad0[8];
    uint32_t* pLinkIDs;  // 0x8
};

extern __declspec(thread) NiStreamLinkTable* DAT_146a8cb08;

// NiStream class (partial, fields used by this function)  // src: PDB 1.10.155
struct NiStream
{
    char pad0[0x320];
    void** m_kObjects;      // 0x320 (NiTLargeObjectArray of NiPointer<NiObject>)
    char pad328[0x80];
    unsigned int m_uiLinkIndex;  // 0x3a8
};

// NiPointer<NiObject> wrapper  // src: PDB 1.10.155
struct NiPointer_NiObject
{
    void* m_pObject;
};

// NiStream::GetObjectFromLinkID  // src: PDB 1.10.155
void* NiStream_GetObjectFromLinkID(NiStream* self)
{
    unsigned int linkIndex = self->m_uiLinkIndex;
    self->m_uiLinkIndex = linkIndex + 1;

    NiStreamLinkTable* pLinkTable = DAT_146a8cb08;
    uint32_t* pLinkIDs = pLinkTable->pLinkIDs;
    unsigned int linkID = pLinkIDs[linkIndex];

    if (linkID == 0xffffffff)
        return nullptr;

    NiPointer_NiObject* pObject = &((NiPointer_NiObject*)self->m_kObjects)[linkID];
    return pObject->m_pObject;
}
}   // namespace f4m_141bba1a0

// @f4 0x141bba1f0
// NiStream::GetNumberOfLinkIDs   nistream.cpp:501
namespace f4m_141bba200 {
extern __declspec(thread) void *DAT_146a8cb00;

uint32_t NiStream_GetNumberOfLinkIDs(void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t index = *reinterpret_cast<uint32_t *>(bytes + 0x3ac);
  *reinterpret_cast<uint32_t *>(bytes + 0x3ac) = index + 1;
  void *entry = DAT_146a8cb00;
  uint32_t *values =
      *reinterpret_cast<uint32_t **>(static_cast<char *>(entry) + 8);
  return values[index];
}
}   // namespace f4m_141bba200

// @f4 0x141bba230
// NiStream::SetNumberOfLinkIDs   nistream.cpp:508
namespace f4m_141bba240 {
// The allocator behind BSScrapArray: the per-thread scratch array. The block
// lives at +0x08, the count in the shared BSTArrayBase tail.
class BSScrapArrayAllocator {
public:
    void* unk00;        // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unk14;     // +0x14
    BSTArrayBase base;  // +0x18

    // Appends one 32-bit value to the current thread's scratch array.
    void Add(uint32_t value);
};

// The current thread's scratch array.  src: reasoned name (thread-local at SECREL 0xb00)
extern __declspec(thread) BSScrapArrayAllocator* DAT_146a8cb00;

void BSScrapArrayAllocator::Add(uint32_t value)
{
    BSScrapArrayAllocator* array = DAT_146a8cb00;

    uint32_t index = array->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity, sizeof(uint32_t));
    if (index != 0xffffffffu) {
        uint32_t* slot = (uint32_t*)((char*)array->data + index * sizeof(uint32_t));
        if (slot)
            *slot = value;
    }
}
}   // namespace f4m_141bba240

// @f4 0x141bba2b0
// NiStream::GetGroupFromID   nistream.cpp:865
namespace f4m_141bba2c0 {
struct Holder {
    uint8_t data[0x1d0];
    uint32_t flags;
    uint32_t unused;
    void* inlineData[1];

    void* Get(uint32_t index);
};

void* Holder::Get(uint32_t index)
{
    void** base;
    if (flags & 0x80000000) {
        base = (void**)((uint8_t*)this + 0x1d8);
    } else {
        base = *(void***)((uint8_t*)this + 0x1d8);
    }
    return base[index];
}

void* NiStream_GetGroupFromID(Holder* obj, uint32_t index)
{
    return obj->Get(index);
}
}   // namespace f4m_141bba2c0

// @f4 0x141bba2e0
// NiStream::GetIDFromGroup   nistream.cpp:870
namespace f4m_141bba2f0 {
// A group descriptor: the stream keeps one pointer to each group it has loaded.
class NiObjectGroup {
public:
    unsigned int m_uiSize;
    unsigned int m_uiReserved0;
    void* m_pvBuffer;
    void* m_pvFree;
    unsigned int m_uiRefCount;
    unsigned int m_uiReserved1;
};

// The stream's small group table: up to four descriptors are kept inline, while a larger
// table is held in a separate allocation. The upper bit of m_uiFlags selects inline storage.
class GroupTable {
public:
    unsigned int m_uiFlags;
    unsigned int m_uiReserved;
    union {
        NiObjectGroup* m_apInline[4];
        NiObjectGroup** m_ppHeap;
    };
    unsigned int m_uiSize;
    unsigned int m_uiReserved2;

    unsigned int Count() const { return m_uiSize; }

    NiObjectGroup* At(unsigned int uiIndex) const
    {
        NiObjectGroup** pp = (m_uiFlags >> 31) ? const_cast<NiObjectGroup**>(m_apInline) : m_ppHeap;
        return pp[uiIndex];
    }
};

// The subset of NiStream needed here; the group table begins at offset 0x1d0.
class NiStream {
public:
    char m_acBeforeGroups[0x1d0];
    GroupTable m_kGroups;
    char m_acAfterGroups[0x4f8];

    unsigned int GetIDFromGroup(NiObjectGroup* pkGroup) const;
};

// src: PC_PDB_2019 0x141bba2f0
unsigned int NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiIndex = 0; uiIndex < m_kGroups.Count(); ++uiIndex)
    {
        if (pkGroup == m_kGroups.At(uiIndex))
            return uiIndex;
    }
    return 0;
}
}   // namespace f4m_141bba2f0

// @f4 0x141bba330
// NiStream::SetTexture   nistream.cpp:1650
namespace f4m_141bba340 {
class Type_145c0a220;

class Type_145c0a220
{

public:
	virtual void V0();
	virtual void V1();
};

extern Type_145c0a220* ITextureDB_pHandler;

void NiStream_SetTexture()
{
	ITextureDB_pHandler->V1();
}
}   // namespace f4m_141bba340

// @f4 0x141bba350
// NiStream::GetTexture   nistream.cpp:1655
namespace f4m_141bba360 {
class Type_145c0a220;

class Type_145c0a220
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_145c0a220* ITextureDB_pHandler;

void NiStream_GetTexture()
{
	ITextureDB_pHandler->V2();
}
}   // namespace f4m_141bba360

// @f4 0x141bba370
// NiStream::SetSearchPath   nistream.cpp:1660
namespace f4m_141bba380 {
// Does nothing (an empty override or callback).
void NiStream_SetSearchPath()
{
}
}   // namespace f4m_141bba380

// @f4 0x141bba380
// NiStream::RegisterLoader   nistream.cpp:1063
namespace f4m_141bba390 {
extern void* NiStream_ms_pkLoaders;
void NiTStringTemplateMap_SetAt(void*, void*, void*);

int NiStream_RegisterLoader(void* apArg1, void* apArg2)
{
    NiTStringTemplateMap_SetAt(NiStream_ms_pkLoaders, apArg1, apArg2);
    return 0;
}
}   // namespace f4m_141bba390

// @f4 0x141bba3b0
// NiStream::UnregisterLoader   nistream.cpp:1076
namespace f4m_141bba3c0 {
extern void* NiStream_ms_pkLoaders;
void NiTMapBase_RemoveAt(void*, void*);

void NiStream_UnregisterLoader(void* apArg1)
{
    NiTMapBase_RemoveAt(NiStream_ms_pkLoaders, apArg1);
}
}   // namespace f4m_141bba3c0

// @f4 0x141bba3d0
// NiStream::RegisterPostProcessFunction   nistream.cpp:1081
namespace f4m_141bba3e0 {
extern void* NiStream_ms_pkPostProcessFunctions;
void NiTArray_AddFirstEmpty(void* manager, void* const* item);

void NiStream_RegisterPostProcessFunction(void* item)
{
    NiTArray_AddFirstEmpty(NiStream_ms_pkPostProcessFunctions, &item);
}
}   // namespace f4m_141bba3e0

// @f4 0x141bba400
// NiStream::UnregisterPostProcessFunction   nistream.cpp:1096
namespace f4m_141bba410 {
struct StreamArr {
    uint8_t unk00[8];
    void** data8;
    uint16_t unk10;
    uint16_t count12;
    uint16_t active14;
};

extern "C" StreamArr* NiStream_ms_pkPostProcessFunctions;

// src: PC_PDB_2019 0x141bba410
void target_141bba410(void* fn) {
    StreamArr* arr = NiStream_ms_pkPostProcessFunctions;
    uint16_t n = arr->count12;
    for (uint32_t i = 0; i < n; ++i) {
        if (arr->data8[i] == fn) {
            if (i < n) {
                void* p = arr->data8[i];
                arr->data8[i] = nullptr;
                if (p) {
                    --arr->active14;
                }
                if (i == static_cast<uint16_t>(arr->count12 - 1)) {
                    arr->count12 = static_cast<uint16_t>(arr->count12 - 1);
                }
            }
            return;
        }
    }
}
}   // namespace f4m_141bba410

// @f4 0x141bba5a0
// NiStream::_SDMShutdown   nistream.cpp:270
namespace f4m_141bba5b0 {
class DispatchInterface141bba5b0_32 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface141bba5b0_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t NiStream_ms_pkLoaders;
extern uint64_t NiStream_ms_pkPostProcessFunctions;

void NiStream_SDMShutdown()
{
    const uint64_t value1 = NiStream_ms_pkLoaders;
    if (value1 == 0) {
        const uint64_t value2 = NiStream_ms_pkPostProcessFunctions;
        if (value2 == 0) {
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<DispatchInterface141bba5b0_32*>(value2)->Invoke(1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    reinterpret_cast<DispatchInterface141bba5b0_18*>(value1)->Invoke(1);
    const uint64_t value4 = NiStream_ms_pkPostProcessFunctions;
    if (value4 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141bba5b0_32*>(value4)->Invoke(1);
    return;
}
}   // namespace f4m_141bba5b0

// @f4 0x141bba5e0
// NiStream::CreateObjectByRTTI   nistream.cpp:722
namespace f4m_141bba5f0 {
typedef void* (*Callback_141bba5f0)();

struct Node_141bba5f0
{
    Node_141bba5f0* next;       // 0x00
    void* key;                  // 0x08
    Callback_141bba5f0 value;   // 0x10
};

class Table_141bba5f0
{
public:
    virtual void v0();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);

    void* pad08;
    Node_141bba5f0** buckets;   // 0x10
};

extern Table_141bba5f0* NiStream_ms_pkLoaders;

void* NiStream_CreateObjectByRTTI(void* key)
{
    Table_141bba5f0* table = NiStream_ms_pkLoaders;
    uint32_t index = table->Hash(key);
    for (Node_141bba5f0* node = table->buckets[index]; node; node = node->next)
    {
        if (table->Equals(key, node->key))
            return node->value();
    }
    return 0;
}
}   // namespace f4m_141bba5f0

// @f4 0x141bba670
// NiStream::SetFilePath   nistream.cpp:1681
namespace f4m_141bba680 {
struct FileSettings
{
    std::aligned_storage<0x5f0, 8>::type fileState;
    char path[260];

    void NiStream_SetFilePath(const char* sourcePath);
};

void NiPath_Standardize(char* path);

void FileSettings::NiStream_SetFilePath(const char* sourcePath)
{
    if (sourcePath && *sourcePath)
    {
        strncpy_s(path, sizeof(path), sourcePath, sizeof(path) - 1);
        NiPath_Standardize(path);
    }
    else
    {
        path[0] = '\0';
    }
}
}   // namespace f4m_141bba680

// @f4 0x141bba6d0
// NiStream::GetNextSearchPath   nistream.cpp:1664
namespace f4m_141bba6e0 {
extern uint8_t NiStream_bUseDefaultPath;

uint8_t NiStream_GetNextSearchPath(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = NiStream_bUseDefaultPath;
    if (!(value1 == 0)) {
        static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg2), static_cast<size_t>(0x104), reinterpret_cast<const char*>(arg1 + 0x5f0), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x104) - 0x1))));
        NiStream_bUseDefaultPath = 0;
        return 1;
    }
    return 0;
}
}   // namespace f4m_141bba6e0

// @f4 0x141bba720
// NiStream::LoadHeader   nistream.cpp:527
namespace f4m_141bba730 {
struct NifInput {
    virtual ~NifInput();
    virtual void seekRelative();
    virtual void seekAbsolute();
    virtual void position();
    virtual void size();
    virtual size_t readBytes(void* destination, size_t count);
    size_t bytesRead;

    void read(void* destination, unsigned count) {
        bytesRead += readBytes(destination, count);
    }
};

struct NifHeaderState {
    void* dispatch;
    unsigned bsVersion;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[308];
    unsigned version;
    unsigned userVersion;
    char streamTables[0x110];
    char objects[0x80];
    NifInput* input;
    char streamState[0x148];
    unsigned error;
    char message[260];

    bool fail(unsigned code, const char* reason) {
        error = code;
        strcpy_s(message, sizeof(message), reason);
        return false;
    }
};

extern unsigned NiStream_ms_uiNifMinVersion, NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMinUserDefinedVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern void NiBinaryStream_GetLine(NifInput*, char*, unsigned);
extern void NiTLargeArray_SetSize(void*, unsigned);

bool NiStream_LoadHeader(NifHeaderState* state) {
    char header[128];
    NiBinaryStream_GetLine(state->input, header, sizeof(header));
    if (!strstr(header, "File Format"))
        return state->fail(2, "Not a NIF file");

    state->input->read(&state->version, 4);
    if (state->version < NiStream_ms_uiNifMinVersion)
        return state->fail(3, "NIF version is too old.");
    if (state->version > NiStream_ms_uiNifMaxVersion)
        return state->fail(4, "Unknown NIF version.");

    unsigned char endian = 1;
    if (state->version >= 0x14000003) {
        state->input->read(&endian, 1);
        if (endian != 1)
            return state->fail(6, "Endian mismatch.");
    }
    if (state->version >= 0x0a000108) {
        state->input->read(&state->userVersion, 4);
        if (state->version == 0x0a000165)
            state->userVersion = 1;
    }
    if (state->userVersion < NiStream_ms_uiNifMinUserDefinedVersion)
        return state->fail(3, "NIF user defined version is too old.");
    if (state->userVersion > NiStream_ms_uiNifMaxUserDefinedVersion)
        return state->fail(4, "Unknown NIF user defined version.");

    unsigned objectCount;
    state->input->read(&objectCount, 4);
    NiTLargeArray_SetSize(state->objects, objectCount);
    state->bsVersion = 0;
    if (state->version > 0x0a000100 && (state->version <= 0x0a000108 || state->userVersion)) {
        if (state->version > 0x0a000101) {
            state->input->read(&state->bsVersion, 4);
            if (state->version == 0x0a000102)
                state->version = 0x0a000101;
        }
        unsigned char length;
        state->input->read(&length, 1);
        state->input->read(state->author, length);
        state->input->read(&length, 1);
        state->input->read(state->processScript, length);
        state->input->read(&length, 1);
        state->input->read(state->exportScript, length);
        if (state->bsVersion >= 103) {
            state->input->read(&length, 1);
            state->input->read(state->maxFilePath, length);
        }
        if (state->bsVersion < 72)
            return state->fail(3, "NIF BSversion is too old");
        if (state->bsVersion > 130)
            return state->fail(4, "NIF BSversion is newer than is currently supported!");
    }
    return true;
}
}   // namespace f4m_141bba730

// @f4 0x141bbab00
// NiStream::SaveHeader   nistream.cpp:1140
namespace f4m_141bbab10 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

void NiBinaryStream_PutS(NiBinaryStream* output, const char* text);
extern const char DAT_142e17538[];
extern uint32_t NiStream_ms_uiNifMaxVersion;
extern uint32_t NiStream_ms_uiNifMaxUserDefinedVersion;
extern const uint32_t BSStreamHeader_uiCurrVersion;

struct BSStreamHeader {
    uint32_t version;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[260];
};

class NiStream {
public:
    void* vtable;
    BSStreamHeader header;
    uint8_t streamState[0x32c - 0x1d0];
    uint32_t objectCount;
    uint8_t objectState[0x3a0 - 0x330];
    NiBinaryStream* output;

    void SaveHeader();
};

// src: CommonLibF4 NiStream slot 0x0D and BSStreamHeader fields, Gamebryo header string.
void NiStream::SaveHeader()
{
    uint8_t littleEndian = 1;
    NiBinaryStream_PutS(output, DAT_142e17538);
    output->Write(NiStream_ms_uiNifMaxVersion);
    output->Write(littleEndian);
    output->Write(NiStream_ms_uiNifMaxUserDefinedVersion);
    {
        uint32_t count = objectCount;
        output->Write(count);
    }
    if (NiStream_ms_uiNifMaxUserDefinedVersion) {
        output->Write(BSStreamHeader_uiCurrVersion);
        uint8_t length = static_cast<uint8_t>(strlen(header.author) + 1);
        output->Write(length);
        output->WriteBytes(header.author, length);

        length = static_cast<uint8_t>(strlen(header.processScript) + 1);
        output->Write(length);
        output->WriteBytes(header.processScript, length);

        length = static_cast<uint8_t>(strlen(header.exportScript) + 1);
        output->Write(length);
        output->WriteBytes(header.exportScript, length);

        length = static_cast<uint8_t>(strlen(header.maxFilePath) + 1);
        output->Write(length);
        output->WriteBytes(header.maxFilePath, length);
    }
}
}   // namespace f4m_141bbab10

// @f4 0x141bbb0d0
// NiStream::SaveStream   nistream.cpp:1387
namespace f4m_141bbb0e0 {
struct Object_141bbb0e0;

struct Record_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0(Object_141bbb0e0* stream);

    long refCount;                                  
};

struct BinaryStream_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual uint64_t unk18();
};

struct ObjectSizes_141bbb0e0 {
    uint64_t unk00;                                 
    uint32_t* sizes;                                
    uint32_t unk10;                                 
    uint32_t count;                                 
    uint32_t changedCount;                          
};

struct Object_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual uint64_t unka0();
    virtual void unka8(uint64_t value);

    uint8_t unk08Data[0x318];                       
    Record_141bbb0e0** objects;                   
    uint32_t unk328;                                
    uint32_t objectCount;                           
    uint32_t unk330;                                
    uint32_t unk334;                                
    ObjectSizes_141bbb0e0 objectSizes;              
    uint8_t unk354[0x44];                           
    BinaryStream_141bbb0e0* outputStream;           
    void* inputStream;                              
    void* resourceBuckets;                          
};

void NiTLargeArray_SetSize_2(ObjectSizes_141bbb0e0* sizes, uint32_t count);
void NiStream_SaveRTTI(Object_141bbb0e0* stream);
void NiStream_SaveFixedStringTable(Object_141bbb0e0* stream);
void NiStream_UpdateObjectGroups(Object_141bbb0e0* stream);
void NiStream_SaveObjectGroups(Object_141bbb0e0* stream);
void NiTMapBase_RemoveAll(void* chains);

// src: PC_PDB_2019 0x141bbb0e0
bool NiStream_SaveStream(Object_141bbb0e0* stream)
{
    stream->unk80();

    ObjectSizes_141bbb0e0* sizes = &stream->objectSizes;
    NiTLargeArray_SetSize_2(sizes, stream->objectCount);

    stream->unk68();
    NiStream_SaveRTTI(stream);

    uint64_t link = stream->unka0();
    NiStream_SaveFixedStringTable(stream);
    NiStream_UpdateObjectGroups(stream);
    NiStream_SaveObjectGroups(stream);

    uint32_t i = 0;
    while (i < stream->objectCount)
    {
        Record_141bbb0e0* object = stream->objects[i];
        uint64_t before = stream->outputStream->unk18();
        object->unkf0(stream);
        uint64_t after = stream->outputStream->unk18();
        uint32_t delta = (uint32_t)(after - before);

        if (i >= sizes->count)
        {
            sizes->count = i + 1;
            if (delta != 0)
                ++sizes->changedCount;
        }
        else
        {
            uint32_t* values = sizes->sizes;
            if (delta != 0)
            {
                if (values[i] == 0)
                    ++sizes->changedCount;
            }
            else
            {
                if (values[i] != 0)
                    --sizes->changedCount;
            }
        }
        sizes->sizes[i] = delta;
        ++i;
    }

    stream->unk90();
    stream->unka8(link);

    uint32_t j = 0;
    while (j < stream->objectCount)
    {
        Record_141bbb0e0* object = stream->objects[j];
        if (object)
        {
            stream->objects[j] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->unk08();
        }
        ++j;
    }

    stream->objectCount = 0;
    stream->unk330 = 0;
    NiTMapBase_RemoveAll(&stream->resourceBuckets);
    return true;
}
}   // namespace f4m_141bbb0e0

// @f4 0x141bbb290
// NiStream::RegisterObjects   nistream.cpp:1377
namespace f4m_141bbb2a0 {
// Registers each top-level object of the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }
    T* operator->() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void NiStream_RegisterObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::NiStream_RegisterObjects()
{
    for (uint32_t i = 0; i < topObjects._freeIdx; ++i)
        topObjects._data[i]->RegisterStreamables(*this);
}
}   // namespace f4m_141bbb2a0

// @f4 0x141bbb420
// NiStream::SaveTopLevelObjects   nistream.cpp:1194
namespace f4m_141bbb430 {
// Writes the number of top-level objects, then a link to each of them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void NiStream_SaveTopLevelObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::NiStream_SaveTopLevelObjects()
{
    uint32_t count = topObjects._freeIdx;
    ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        SaveLinkID(topObjects._data[i]);
}
}   // namespace f4m_141bbb430

// @f4 0x141bbb660
// NiStream::PreSaveObjectSizeTable   nistream.cpp:1263
namespace f4m_141bbb670 {
// Binary stream the object stream reads from and writes to.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition();
    virtual void GetBufferInfo(void* info);
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t absolutePosition;  // 08
};

// Object stream; only the fields used here.
struct NiStream {
    uint8_t unk000[0x32c];
    uint32_t objectCount;  // 32C
    uint8_t unk330[0x70];
    NiBinaryStream* stream;  // 3A0

    uint64_t NiStream_PreSaveObjectSizeTable();
};

// Writes a zero size for every object and returns where the table starts.
uint64_t NiStream::NiStream_PreSaveObjectSizeTable()
{
    uint64_t start = stream->GetPosition();
    uint32_t size = 0;
    for (uint32_t i = 0; i < objectCount; ++i) {
        NiBinaryStream* output = stream;
        output->absolutePosition += output->DoWrite(&size, 4);
    }
    return start;
}
}   // namespace f4m_141bbb670

// @f4 0x141bbb6f0
// NiStream::SaveObjectSizeTable   nistream.cpp:1276
namespace f4m_141bbb700 {
struct OutStream3 {
    virtual void v0(); virtual void v1();
    virtual void v10(uint64_t delta);
    virtual uint64_t v18();
    virtual void v4(); virtual void v5();
    virtual uint64_t v30(const uint32_t* val, uint32_t sz);
    uint64_t pos08;
};

struct WriterObj {
    uint8_t unk00[0x340];
    uint32_t* arr340;
    uint32_t unk348;
    uint32_t count34c;
    uint8_t unk350[0x3a0 - 0x350];
    OutStream3* stream3a0;
};

bool write_u32_arr(WriterObj* self, uint64_t a2) {
    int64_t diff = (int64_t)(self->stream3a0->v18() - a2);
    self->stream3a0->v10((uint64_t)(-diff));
    for (uint32_t i = 0; i < self->count34c; ++i) {
        uint32_t val = self->arr340[i];
        OutStream3* s = self->stream3a0;
        s->pos08 += s->v30(&val, 4);
    }
    return true;
}
}   // namespace f4m_141bbb700

// @f4 0x141bbb790
// NiStream::LoadObjectSizeTable   nistream.cpp:788
namespace f4m_141bbb7a0 {
// BSStream slot 22: reads one 32-bit value per entry into a counted array.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct CountedArray
{
    void* first;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
    uint32_t nonZero;
    inline void SetAt(uint32_t index, uint32_t value)
    {
        if (index >= size)
        {
            size = index + 1;
            if (value != 0)
                ++nonZero;
        }
        else if (value != 0)
        {
            if (data[index] == 0)
                ++nonZero;
        }
        else if (data[index] != 0)
            --nonZero;
        data[index] = value;
    }
};

struct BSStream
{
    uint32_t header[0xcb];
    uint32_t count;
    uint32_t word330;
    uint32_t word334;
    CountedArray values;
    uint32_t tailWords[0x10];
    NiBinaryStream* istr;
};

void NiTLargeArray_SetSize_2(CountedArray* array, uint32_t count);

bool NiStream_LoadObjectSizeTable(BSStream* self)
{
    CountedArray* values = &self->values;
    NiTLargeArray_SetSize_2(values, self->count);
    uint32_t i = 0;
    for (; i < self->count; ++i)
    {
        NiBinaryStream* s = self->istr;
        uint32_t v = 0;
        s->absolutePos += s->DoRead(&v, 4);
        values->SetAt(i, v);
    }
    return true;
}
}   // namespace f4m_141bbb7a0

// @f4 0x141bbb860
// NiStream::FreeLoadData   nistream.cpp:1484
namespace f4m_141bbb870 {
// The global lock.  src: reasoned name
extern "C" char NiStream_ms_kCleanupCriticalSection[];

// Resets the sub-object.  src: reasoned name
extern "C" void NiTLargeArray_RemoveAll(void* aSub);

// The Windows lock functions.  src: CRT
extern "C" __declspec(dllimport) void EnterCriticalSection(void* aLock);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* aLock);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char m_sub318[0x90];  // 0x318
    void* m_p3a8;         // 0x3a8
};

// Resets the sub-object under the global lock.
// src: reasoned name
void NiStream_FreeLoadData(Self* self)
{
    EnterCriticalSection(NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll((char*)self + 0x318);
    memset(&self->m_p3a8, 0, sizeof(self->m_p3a8));
    LeaveCriticalSection(NiStream_ms_kCleanupCriticalSection);
}
}   // namespace f4m_141bbb870

// @f4 0x141bbb8b0
// NiStream::SetSelectiveUpdateFlagsForOldVersions   nistream.cpp:1132
namespace f4m_141bbb8c0 {
// Does nothing (an empty override or callback).
void NiStream_SetSelectiveUpdateFlagsForOldVersions()
{
}
}   // namespace f4m_141bbb8c0

// @f4 0x141bbb8c0
// NiStream::SetSelectiveUpdateFlagsTTTFRecursive   nistream.cpp:1110
namespace f4m_141bbb8d0 {
// src: PC_PDB_2019 0x141bbb8d0
// NiStream::SetSelectiveUpdateFlagsTTTFRecursive — clear 0x10, set 0xe, walk child array.

struct NiNode;
struct NiAVObject;

// src: PC_PDB_2019 0x141bbb8d0: recursive entry thunk
extern "C" void DAT_189bbb929(void* stream, NiAVObject* object);
struct NiAVObject
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* v04();
    char pad[0x108 - 8];
    volatile unsigned __int64 flags;
};

struct NiNode
{
    char pad[0x128];
    NiAVObject** children;
    char pad2[2];
    unsigned short count;
};

class NiStream
{
public:
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject);
};

void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    unsigned __int64 flags = pkAVObject->flags;
    flags &= ~0x10ull;
    flags |= 0xeull;
    pkAVObject->flags = flags;
    NiNode* node = pkAVObject->v04();
    if (!node)
        return;
    for (unsigned int i = 0; i < node->count; ++i)
    {
        NiAVObject* child = node->children[i];
        if (child)
            SetSelectiveUpdateFlagsTTTFRecursive(child);
    }
}
}   // namespace f4m_141bbb8d0

// @f4 0x141bbb950
// NiStream::LoadRTTIString   nistream.cpp:1517
namespace f4m_141bbb960 {
class DispatchInterface141bbb960_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bbb960_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint32_t NiStream_LoadRTTIString(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bbb960_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bbb960_49*>(value5)->Invoke(arg2, value6);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint32_t value10 = outputValue1;
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value10) + arg2) = 0;
    return value10;
}
}   // namespace f4m_141bbb960

// @f4 0x141bbc230
// NiStream::RTTIError   nistream.cpp:707
namespace f4m_141bbc240 {
struct ErrorReporter_141bbc240 {
    uint8_t unk000[0x4e8];   
    uint32_t errorCode;      
    char message[0x104];     
};

void NiStream_RTTIError(ErrorReporter_141bbc240* reporter, const char* name)
{
    reporter->errorCode = 5;
    strcpy_s(reporter->message, 0x104, name);
    strcat_s(reporter->message, 0x104, ": cannot find create function.");
}
}   // namespace f4m_141bbc240

// @f4 0x141bbc280
// NiStream::GetStringID   nistream.cpp:434
namespace f4m_141bbc290 {
extern uint64_t BSFixedString_QString(uint64_t);

uint32_t NiStream_GetStringID(int64_t argument1,int64_t *argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t stringCount;
  int64_t stringHandle;

  value2 = BSFixedString_QString((uint64_t)(argument2));
  if (value2 != 0) {
    stringCount = *(uint32_t *)(argument1 + 0x38c);
    value1 = 0;
    if (stringCount != 0) {
      stringHandle = *argument2;
      value3 = *(int64_t **)(argument1 + 0x380);
      do {
        if (stringHandle == *value3) {
          return value1;
        }
        value1 = value1 + 1;
        value3 = value3 + 1;
      } while (value1 < stringCount);
    }
  }
  return 0xffffffff;
}
}   // namespace f4m_141bbc290

// @f4 0x141bbc2e0
// NiStream::SaveFixedStringTable   nistream.cpp:1292
namespace f4m_141bbc2f0 {
// src: PC_PDB_2019 0x141bbc2f0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T>
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T>
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedStringTable();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

void NiStream::SaveFixedStringTable()
{
    NiStreamSaveBinary(*m_pkOstr, m_kFixedStrings.GetSize());

    // Longest string in the table, so a loader can size one buffer for all of them.
    unsigned __int64 uiLongest = 0;
    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        unsigned __int64 uiLength = m_kFixedStrings.GetBase()[us].QLength();
        if (uiLength > uiLongest)
            uiLongest = uiLength;
    }
    unsigned int uiMaxLength = (unsigned int)uiLongest;
    NiStreamSaveBinary(*m_pkOstr, uiMaxLength);

    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        const BSFixedString& kString = m_kFixedStrings.GetAt(us);
        unsigned int uiLength = kString.QLength();
        const char* pcString = kString.QString();
        NiStreamSaveBinary(*m_pkOstr, uiLength);
        if (uiLength)
            m_pkOstr->Write(pcString, uiLength);
    }
}
}   // namespace f4m_141bbc2f0

// @f4 0x141bbc570
// NiStream::LoadObjectGroups   nistream.cpp:846
namespace f4m_141bbc580 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown141bbc580Allocate(MemoryManager& manager, size_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c62ea8[];
extern const void* DAT_142c496c8[];

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<32>)
class Unknown141bbc580Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown141bbc580Functor {
    const void* const* vtable;
    Unknown141bbc580Allocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown141bbc580Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A block of objects loaded together.  src: f4decomp_symbols.json (NiObjectGroup)
class NiObjectGroup {
public:
    NiObjectGroup(uint32_t size) throw();
};

static const size_t kNiObjectGroupSize = 0x20;

// A BSTSmallArray of object groups.  src: PC_PDB_2019 (BSTSmallArray<NiObjectGroup *,4>)
class Unknown141bbc580Groups {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    NiObjectGroup** GetData() { return static_cast<NiObjectGroup**>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void SetCapacity(uint32_t count)
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, GetCapacity(), count, sizeof(NiObjectGroup*));
    }

    uint32_t AddUninitialized()
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        return base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
    }

    void Add(NiObjectGroup* item)
    {
        Unknown141bbc580Functor functor;
        functor.vtable = DAT_142c62ea8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiObjectGroup** slot = GetData() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown141bbc580Allocator allocator;
    BSTArrayBase base;
};

// A stream of bytes.  src: PC_PDB_2019 NiBinaryStream
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual uint64_t DoRead(void* buffer, uint32_t bytes);

    void Read(void* buffer, uint32_t bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }

    uint64_t m_uiAbsoluteCurrentPos;
};

// A reader or writer of NIF files.  src: PC_PDB_2019 NiStream
class NiStream {
protected:
    void LoadObjectGroups();

public:
    char unk00[0x1d0];
    Unknown141bbc580Groups m_kGroups;
    char unk200[0x398 - 0x200];
    NiBinaryStream* m_pkIstr;
};

// Reads the sizes of the object groups and makes a group for each; group 0 stays empty.
// src: PC_PDB_2019 0x141bbc580
void NiStream::LoadObjectGroups()
{
    uint32_t uiNumGroups;
    m_pkIstr->Read(&uiNumGroups, 4);
    ++uiNumGroups;
    m_kGroups.SetCapacity(uiNumGroups);
    uint32_t index = m_kGroups.AddUninitialized();
    NiObjectGroup** slot = m_kGroups.GetData() + index;
    if (slot) {
        *slot = nullptr;
    }
    for (uint32_t i = 1; i < uiNumGroups; ++i) {
        uint32_t uiSize;
        m_pkIstr->Read(&uiSize, 4);
        m_kGroups.Add(new (Unknown141bbc580Allocate(DAT_1438cc980, kNiObjectGroupSize)) NiObjectGroup(uiSize));
    }
}
}   // namespace f4m_141bbc580

// @f4 0x141bbc750
// NiStream::SaveObjectGroups   nistream.cpp:1364
namespace f4m_141bbc760 {
struct Cls_141bbc760 {
    uint8_t unk00[0x1d0];
    uint32_t unk1d0;
    uint8_t unk1d4[4];
    void* unk1d8;
    uint8_t unk1e0[0x18];
    uint32_t unk1f8;
    uint8_t unk1fc[0x1a4];
    void* unk3a0;
};

extern "C" void NiStream_SaveObjectGroups(Cls_141bbc760* self)
{
    uint32_t eax = self->unk1f8;
    void* rbx = self->unk3a0;
    void* rdi = self;
    uint32_t local = eax - 1;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t rax = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl[6])(rbx, &local, 4);
    uint32_t ebp = 1;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += rax;
    if (self->unk1f8 <= ebp) {
        return;
    }
    do {
        void* rax2;
        if (self->unk1d0 & 0x80000000U) {
            rax2 = &self->unk1d8;
        } else {
            rax2 = self->unk1d8;
        }
        void* rbx2 = self->unk3a0;
        uint32_t ecx = ebp;
        void* rdx = reinterpret_cast<void**>(rax2)[ecx];
        uint32_t eax3 = *reinterpret_cast<uint32_t*>(rdx);
        local = eax3;
        void** vtbl2 = *reinterpret_cast<void***>(rbx2);
        uint64_t rax4 = reinterpret_cast<uint64_t(*)(void*, uint32_t*, uint32_t)>(vtbl2[6])(rbx2, &local, 4);
        ++ebp;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx2) + 8) += rax4;
    } while (ebp < self->unk1f8);
}
}   // namespace f4m_141bbc760

// @f4 0x141bbd280
// BSTSmallArray<NiObjectGroup *,4>::~BSTSmallArray<NiObjectGroup *,4>
namespace f4m_141bbd290 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141bbd290 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141bbd290 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141bbd290 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141bbd290::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141bbd290

// @f4 0x141bbded0
// NiStream::`scalar deleting destructor'
namespace f4m_141bbdee0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiStream;

void NiStream_dtor(NiStream* object);  // NiStream's destructor

// src: RTTI (slot 0 of NiStream's vtable, .?AVNiStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStream* object, unsigned int flags)
{
    NiStream_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbdee0

// @f4 0x141bbe500
// NiTArray<void (__cdecl*)(NiStream &,NiObject *),NiTMallocInterface<void (__cdecl*)(NiStream &,NiObject *)> >::GetAt   nitarray.inl:144
namespace f4m_141bbe510 {
void** NiTArray_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_141bbe510

// @f4 0x141bbe9b0
// ITextureDB::QInstance   nitexture.h:71
namespace f4m_141bbe9c0 {
extern void* ITextureDB_pHandler;

void* ITextureDB_QInstance()
{
    return ITextureDB_pHandler;
}
}   // namespace f4m_141bbe9c0

// @f4 0x142aef410
// `dynamic initializer for 'NiStream::ms_kCleanupCriticalSection''   nistream.cpp:70
namespace f4m_142aef420 {
extern unsigned char NiStream_ms_kCleanupCriticalSection[];
extern unsigned char destroy_ms_kCleanupCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_ms_kCleanupCriticalSection()
{
    InitializeCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    atexit_f((void (*)())&destroy_ms_kCleanupCriticalSection);
}
}   // namespace f4m_142aef420

// @f4 0x142aef460
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef470 {
// init_ISQRT_FACTOR: static initialiser: ISQRT_FACTOR_f = DAT_142c5d278 / (a * sqrt(a)) * DAT_142d055b4,
// where a = DAT_142d055b0.

extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float DAT_142c5d278;
extern float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    __m128 value = _mm_load_ss(&DAT_142d055b0);
    __m128 numerator = _mm_load_ss(&DAT_142c5d278);
    __m128 scale = _mm_mul_ss(_mm_sqrt_ps(value), value);
    ISQRT_FACTOR_f = _mm_cvtss_f32(_mm_div_ss(numerator, scale)) * DAT_142d055b4;
}
}   // namespace f4m_142aef470

// @f4 0x142bfe080
// `dynamic atexit destructor for 'NiStream::ms_kCleanupCriticalSection''
namespace f4m_142bfe090 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

void destroy_ms_kCleanupCriticalSection_2()
{
    DeleteCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace f4m_142bfe090
