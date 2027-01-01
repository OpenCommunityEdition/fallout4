#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x141baa220
// BSPositionData::CreateClone   bspositiondata.cpp:56
namespace f4m_141baa230 {
class BSPositionData;

BSPositionData* BSPositionData_CreateClone(BSPositionData* self)
{
    return self;
}
}   // namespace f4m_141baa230

// @f4 0x141baa230
// BSPositionData::LoadBinary   bspositiondata.cpp:80
namespace f4m_141baa240 {
uint64_t NiExtraData_LoadBinary();
class DispatchInterface141baa240_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t BSPositionData_LoadData(uint64_t, uint64_t, uint32_t);

uint64_t BSPositionData_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    NiExtraData_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    outputValue1 = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141baa240_3a*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint32_t value7 = outputValue1;
    const uint64_t callResult3 = BSPositionData_LoadData(arg1, arg2, value7);
    return callResult3;
}
}   // namespace f4m_141baa240

// @f4 0x141baa2a0
// BSPositionData::LinkObject   bspositiondata.cpp:95
namespace f4m_141baa2b0 {
void NiExtraData_LinkObject();

void BSPositionData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141baa2b0

// @f4 0x141baa2b0
// BSPositionData::RegisterStreamables   bspositiondata.cpp:107
namespace f4m_141baa2c0 {
void NiExtraData_RegisterStreamables();

void BSPositionData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141baa2c0

// @f4 0x141baa2c0
// BSPositionData::SaveBinary   bspositiondata.cpp:116
namespace f4m_141baa2d0 {
struct BinaryOutput {
    virtual ~BinaryOutput();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void SaveBinary(NiStream& stream);
};

class BSPositionData : public NiExtraData {
public:
    uint16_t* positions;        // 0x18
    uint8_t pad20[8];
    uint32_t count;             // 0x28

    void BSPositionData_SaveBinary(NiStream& stream);
};

void BSPositionData::BSPositionData_SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.output->Write(&count, sizeof(count));
    uint32_t n = count;
    if (n)
    {
        uint32_t bytes = n * sizeof(uint16_t);
        stream.output->Write(positions, bytes);
    }
}
}   // namespace f4m_141baa2d0

// @f4 0x141baa340
// BSPositionData::IsEqual   bspositiondata.cpp:134
namespace f4m_141baa350 {
void NiExtraData_IsEqual();

void BSPositionData_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace f4m_141baa350

// @f4 0x141baa350
// BSPositionData::CreateObject   bspositiondata.cpp:143
namespace f4m_141baa360 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSPositionData_TagS;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;
extern void* DAT_142e15c48[];

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(void* object, const void* source);
void atexit_f(void* object);
void NiExtraData_SetName(void* object, const void* name);

struct Object_141baa360
{
    uint8_t unk00[8];                  
};

extern Object_141baa360 DAT_1458d4170;

void BSFixedString_ctor(Object_141baa360* string, const char* text);

struct PositionData_141baa360
{
    void* vtable;                      
    uint8_t unk08[0x10];               
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint32_t unk30;                    
    uint32_t unk34;                    
};

void* BSPositionData_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    PositionData_141baa360* data = (PositionData_141baa360*)memory;

    if (memory)
    {
        NiExtraData_ctor(memory, &BSPositionData_TagS);
        data->unk30 = 1;
        data->vtable = DAT_142e15c48;
        data->unk18 = 0;
        data->unk20 = 0;
        data->unk28 = 0;
    }
    else
    {
        data = 0;
    }

    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0)
    {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    NiExtraData_SetName(data, &DAT_1458d4170);
    return data;
}
}   // namespace f4m_141baa360

// @f4 0x141baa420
// BSPositionData::BSPositionData   bspositiondata.cpp:32
namespace f4m_141baa430 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern char BSPositionData_TagS;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

class PositionDataBase_FUN_141b96610
{
public:
    PositionDataBase_FUN_141b96610(void* arg) throw();
    virtual void v0();
    char pad[0x10];
};

// src: RTTI (class name)
class BSPositionData : public PositionDataBase_FUN_141b96610
{
public:
    BSPositionData(uint32_t countA, uint32_t countB);
    virtual void v0();

    uint16_t* dataA;        // 0x18
    uint16_t* dataB;        // 0x20
    uint32_t countA;        // 0x28
    uint32_t countB;        // 0x2c
    uint32_t flags;         // 0x30
};

BSPositionData::BSPositionData(uint32_t a, uint32_t b)
    : PositionDataBase_FUN_141b96610(&BSPositionData_TagS)
{
    countA = a;
    countB = b;
    flags = 1;
    dataA = a ? new uint16_t[a] : 0;
    dataB = b ? new uint16_t[b] : 0;
}
}   // namespace f4m_141baa430

// @f4 0x141baa520
// BSPositionData::~BSPositionData   bspositiondata.cpp:41
namespace f4m_141baa530 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e15c48[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(Object*);

void BSPositionData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142e15c48;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	unsigned __int64 v1 = apThis->u20;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	NiExtraData_dtor(apThis);
}
}   // namespace f4m_141baa530

// @f4 0x141baa5c0
// BSPositionData::CreateFromEarlyVersion   bspositiondata.cpp:159
namespace f4m_141baa5d0 {
struct Arg1;
struct Local10;
class Type2_398;
struct Result2;

struct Arg1
{
	char pad00[0x398];
	Type2_398* p398;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class Type2_398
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

struct Result2
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char BSPositionData_TagS[];
extern void* DAT_142e15c48[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_ctor(Result2*, void*);
void BSPositionData_LoadData(Result2*, Arg1*, unsigned int);
void NiObjectNET_AddExtraData(unsigned __int64, Result2*);

Result2* BSPositionData_CreateFromEarlyVersion(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	Type2_398* v0 = apArg1->p398;
	kLocal10.u0 = 0;
	unsigned __int64 r0 = v0->V5(&kLocal10, 4);
	v0->u8 = v0->u8 + r0;
	Result2* v2;
	if (kLocal10.u0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result2* r2 = static_cast<Result2*>(DAT_1438cc980.Allocate(0x38, 0, false));
	Result2* v1;
	if (r2)
	{
	NiExtraData_ctor(r2, BSPositionData_TagS);
	r2->u18 = 0;
	r2->pVtable = DAT_142e15c48;
	r2->u20 = 0;
	r2->u28 = 0;
	r2->u30 = 1;
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	BSPositionData_LoadData(v1, apArg1, kLocal10.u0);
	NiObjectNET_AddExtraData(auiArg0, v1);
	v2 = v1;
	}
	else
	{
	v2 = 0;
	}
	return v2;
}
}   // namespace f4m_141baa5d0

// @f4 0x141baa6b0
// BSPositionData::CreateFromVertexIndexData   bspositiondata.cpp:213
namespace f4m_141baa6c0 {
// The normalized byte input is finite and nonzero. Its magnitude is always
// representable as a normal half, but the older half converter includes the
// general saturation and denormal branches.
static uint16_t FloatToHalf(float value)
{
  uint32_t bits;
  memcpy(&bits, &value, sizeof(bits));
  const uint32_t sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  uint32_t magnitude;
  if (bits > 0x47ffefff) {
    magnitude = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      const unsigned shift = 113 - (bits >> 23);
      bits = (0x800000 | (bits & 0x7fffff)) >> shift;
    } else {
      bits += 0xc8000000;
    }
    magnitude = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<uint16_t>(sign | magnitude);
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HalfPoint {
  unsigned short x, y, z;
};
struct VertexLayout {
  unsigned stride, position, normal, skin;
};
struct SkinVertex {
  unsigned short weights[4];
  unsigned char indices[4];
};
struct NiExtraData {
  virtual ~NiExtraData();
  unsigned refCount;
  const char *name;
};
struct BSPositionData : NiExtraData {
  unsigned short *data;
  SkinVertex *skin;
  unsigned dataLength, skinLength, flags;
};
extern BSPositionData *BSPositionData_ctor(void *, unsigned, unsigned);

// src: RTTI identifies BSPositionData and its NiExtraData base.
BSPositionData *BSPositionData_CreateFromVertexIndexData(const unsigned char *vertices,
                              const unsigned short *indices,
                              unsigned vertexCount, unsigned indexCount,
                              const VertexLayout &layout, bool copySkin) {
  const unsigned vertexWords = 6 * vertexCount;
  const unsigned totalWords = 6 * vertexCount + indexCount;
  const unsigned skinWords = 12 * vertexCount;
  BSPositionData *result = 0;
  if (vertices && indices) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void *storage =
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSPositionData), 0, false);
    result = storage ? BSPositionData_ctor(storage, totalWords + 2, skinWords) : 0;

    unsigned short *data = result->data;
    const unsigned stride = layout.stride;
    for (unsigned i = 0; i < vertexCount; ++i) {
      const unsigned char *source = vertices + i * stride + layout.position;
      memcpy(data + 3u * i, source, sizeof(HalfPoint));
    }
    for (unsigned i = 0; i < vertexCount; ++i) {
      unsigned short *dest = data + vertexCount * 3u + 3u * i;
      const unsigned char *normal = vertices + i * stride + layout.normal;
      dest[0] = FloatToHalf(
          normal[0] * (2.0f / 255.0f) - 1.0f);
      dest[1] = FloatToHalf(
          normal[1] * (2.0f / 255.0f) - 1.0f);
      dest[2] = FloatToHalf(
          normal[2] * (2.0f / 255.0f) - 1.0f);
    }
    memcpy(data + vertexWords, indices, sizeof(*indices) * indexCount);
    if (copySkin) {
      const unsigned char *skin = vertices + layout.skin;
      SkinVertex *output = result->skin;
      for (unsigned i = 0; i < vertexCount; ++i) {
        const unsigned char *source = skin + i * stride;
        memcpy(output + i, source, sizeof(*output));
      }
    }
  }
  return result;
}
}   // namespace f4m_141baa6c0

// @f4 0x141baaa30
// BSPositionData::LoadData   bspositiondata.cpp:66
namespace f4m_141baaa40 {
// src: PC_PDB_2019 0x141baaa40

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiBinaryStream;
class NiStream;

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 uiSize, unsigned int uiAlignment, bool bZero);

protected:
    static void UpdateInitState(char* pStorage, unsigned int* puiState);
};

inline void* operator new[](size_t uiSize)
{
    return MemoryManager::GetInstance()->Allocate(uiSize, 0, false);
}

// A binary stream's virtual read, wrapped so the position advances by the bytes read.
class NiBinaryStream
{
public:
    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiRead = DoRead(pvBuffer, uiBytes);
        m_uiPosition += uiRead;
        return uiRead;
    }

private:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiPosition;              // 0x08
};

class NiStream
{
public:
    uint8_t m_reserved[0x398];
    NiBinaryStream* m_pkIstr;                   // 0x398
};

class BSPositionData : public NiExtraData
{
protected:
    void LoadData(NiStream& arStream, unsigned int auiSize);

private:
    unsigned short* pData;                      // 0x18
    unsigned short* pSkinningData;              // 0x20
    unsigned int uiSize;                        // 0x28
    unsigned int uiSkinningDataSize;            // 0x2C
    unsigned int uiUsers;                       // 0x30
};

void BSPositionData::LoadData(NiStream& arStream, unsigned int auiSize)
{
    uiSize = auiSize;
    if (auiSize == 0)
        return;

    pData = new unsigned short[auiSize];

    arStream.m_pkIstr->Read(pData, sizeof(unsigned short) * auiSize);
}
}   // namespace f4m_141baaa40

// @f4 0x141baab10
// NiStreamLoadBinary<unsigned short>   nistream.inl:28
namespace f4m_141baab20 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141baab20

// @f4 0x141baab40
// NiStreamSaveBinary<unsigned short>   nistream.inl:55
namespace f4m_141baab50 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141baab50

// @f4 0x141baab70
// BSPositionData::BSPositionData   bspositiondata.h:64
namespace f4m_141baab80 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern char BSPositionData_TagS[];
extern void* DAT_142e15c48[];
void NiExtraData_ctor(Object*, void*);

Object* BSPositionData_ctor_2(Object* apThis)
{
	NiExtraData_ctor(apThis, BSPositionData_TagS);
	apThis->u30 = 1;
	apThis->pVtable = DAT_142e15c48;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141baab80

// @f4 0x141baabb0
// BSPositionData::`scalar deleting destructor'
namespace f4m_141baabc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPositionData;

void BSPositionData_dtor(BSPositionData* object);  // BSPositionData's destructor

// src: RTTI (slot 0 of BSPositionData's vtable, .?AVBSPositionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPositionData* object, unsigned int flags)
{
    BSPositionData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141baabc0

// @f4 0x141baac10
// BSPositionData::GetRTTI   bspositiondata.h:50
namespace f4m_141baac20 {
struct NiRTTI;
extern const NiRTTI BSPositionData_ms_RTTI;

class BSPositionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPositionData::GetRTTI() const
{
    return &BSPositionData_ms_RTTI;
}
}   // namespace f4m_141baac20

// @f4 0x141baac20
// BSPositionData::KeepForExport   bspositiondata.h:87
namespace f4m_141baac30 {
class BSPositionData;

bool BSPositionData_KeepForExport(const BSPositionData*)
{
    return true;
}
}   // namespace f4m_141baac30

// @f4 0x141baac30
// BSPositionData::QDataForWrite   bspositiondata.h:69
namespace f4m_141baac40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSPositionData_QDataForWrite(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141baac40

// @f4 0x141baac40
// BSPositionData::QSkinningDataForWrite   bspositiondata.h:73
namespace f4m_141baac50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSPositionData_QSkinningDataForWrite(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141baac50

// @f4 0x142aeeef0
// `dynamic initializer for 'BSPositionData::TagS''   bspositiondata.cpp:25
namespace f4m_142aeef00 {
class BSFixedString;

extern BSFixedString BSPositionData_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPosDataFixedString()
{
    BSFixedString_ctor(&BSPositionData_TagS, "BSPosData");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142aeef00

// @f4 0x142aeef20
// `dynamic initializer for 'BSPositionData::ms_RTTI''   bspositiondata.cpp:23
namespace f4m_142aeef30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPositionData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPositionData type by name.  src: STRING "BSPositionData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPositionData_ms_RTTI, "BSPositionData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aeef30

// @f4 0x142bfe040
// `dynamic atexit destructor for 'BSPositionData::TagS''
namespace f4m_142bfe050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPositionData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSPositionData_TagS); }
}   // namespace f4m_142bfe050
