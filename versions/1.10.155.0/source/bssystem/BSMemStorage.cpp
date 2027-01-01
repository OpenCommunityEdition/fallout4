#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x141b58e90
// BSStorage::~BSStorage   bsmemstorage.cpp:16
namespace f4m_141b58ea0 {
extern uint8_t DAT_142c599b0[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_AutoScrapBuffer_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSStorage_dtor(uint64_t *argument1)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c599b0);
  value1 = argument1[2];
  if (value1 == 0) {
    return;
  }
  MemoryManager_AutoScrapBuffer_dtor((uint64_t)(value1 + 8));
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace f4m_141b58ea0

// @f4 0x141b58f00
// BSMemStorage::~BSMemStorage   bsmemstorage.cpp:21
namespace f4m_141b58f10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c599b0[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_AutoScrapBuffer_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSMemStorage_dtor(Object* apArg1)
{
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    (&apArg1->m0)[0] = DAT_142c599b0;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        MemoryManager_AutoScrapBuffer_dtor(&apArg1->m10->m8);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    return DAT_142c599b0;
}
}   // namespace f4m_141b58f10

// @f4 0x141b58f70
// BSMemStorage::GetSize   bsmemstorage.cpp:29
namespace f4m_141b58f80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSMemStorage_GetSize(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b58f80

// @f4 0x141b58f80
// BSMemStorage::GetPosition   bsmemstorage.cpp:36
namespace f4m_141b58f90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSMemStorage_GetPosition(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141b58f90

// @f4 0x141b58f90
// BSMemStorage::Seek   bsmemstorage.cpp:45
namespace f4m_141b58fa0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x141b58fa0
// virtual BSStorageDefs::ErrorCode BSCounterStorage::Seek_141b58fa0(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
// (BSSystem/BSMemStorage.cpp): moves the counted position inside [0, uiBufferSize).

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0,
        kInvalidSeek = 1   // reasoned name
    };

    // src: PC_PDB_2019 (values follow the C stdio origins)
    enum SeekMode
    {
        kSeekBegin = 0,
        kSeekCurrent = 1,
        kSeekEnd = 2
    };
}

// src: PC_PDB_2019 (BSStorage, reduced)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek_141b58fa0(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;

    unsigned int uiRefCount;    // 08
    void* pStreamBuffer;        // 10
    bool bUseStreamBuffer;      // 18
};

// src: PC_PDB_2019 (BSCounterStorage: counts bytes without storing them)
class BSCounterStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek_141b58fa0(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

    unsigned __int64 uiBufferSize;          // 20
    mutable unsigned __int64 uiCurrentPos;  // 28
};

BSStorageDefs::ErrorCode BSCounterStorage::Seek_141b58fa0(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
{
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
    switch (aeSeekMode) {
    case BSStorageDefs::kSeekBegin:
        if (aiOffset < 0 || (unsigned __int64)aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = aiOffset;
        break;
    case BSStorageDefs::kSeekCurrent:
        if ((aiOffset < 0 && (unsigned __int64)-aiOffset > uiCurrentPos) || (aiOffset > 0 && uiCurrentPos + aiOffset >= uiBufferSize))
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos += aiOffset;
        break;
    case BSStorageDefs::kSeekEnd:
        if (aiOffset > 0 || (unsigned __int64)-aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = uiBufferSize + aiOffset;
        break;
    }
    return eResult;
}
}   // namespace f4m_141b58fa0

// @f4 0x141b59010
// BSMemStorage::Read   bsmemstorage.cpp:81
namespace f4m_141b59020 {
namespace BSStorageDefs {
    enum ErrorCode { Success, EndOfStream };
}

class BSStorage {
public:
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const = 0;
private:
    unsigned char storageState[24];
};

class BSMemStorage : public BSStorage {
public:
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const;
private:
    unsigned __int64 uiBufferSize;
    mutable unsigned __int64 uiCurrentPos;
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 0x141b59020
BSStorageDefs::ErrorCode BSMemStorage::Read(unsigned __int64 auiNumBytes, unsigned char* const aucBytes) const
{
    BSStorageDefs::ErrorCode result = BSStorageDefs::Success;
    if (uiCurrentPos + auiNumBytes > uiBufferSize) {
        result = BSStorageDefs::EndOfStream;
    } else {
        memcpy_s(aucBytes, auiNumBytes, pBuffer + uiCurrentPos, auiNumBytes);
        uiCurrentPos += auiNumBytes;
    }
    return result;
}
}   // namespace f4m_141b59020

// @f4 0x141b59070
// BSMemStorage::Write   bsmemstorage.cpp:98
namespace f4m_141b59080 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    void* m28;
    void* volatile m30;
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void*, rsize_t, const void*, rsize_t);

int BSMemStorage_Write(Object* apArg1, unsigned __int64 apArg2, const unsigned char* apArg3)
{
    uintptr_t pos = (uintptr_t)apArg1->m28;
    if (pos + apArg2 > (uintptr_t)apArg1->m20)
    {
        return 1;
    }
    memcpy_s((uint8_t*)apArg1->m30 + pos, apArg2, apArg3, apArg2);
    (*(uintptr_t*)&apArg1->m28) += apArg2;
    return 0;
}
}   // namespace f4m_141b59080

// @f4 0x141b590d0
// BSCounterStorage::GetSize   bsmemstorage.cpp:113
namespace f4m_141b590e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSCounterStorage_GetSize(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b590e0

// @f4 0x141b590e0
// BSCounterStorage::GetPosition   bsmemstorage.cpp:120
namespace f4m_141b590f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSCounterStorage_GetPosition(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141b590f0

// @f4 0x141b590f0
// BSCounterStorage::Seek   bsmemstorage.cpp:129
namespace f4m_141b59100 {
// src: PC_PDB_2019 0x141b59100
// virtual BSStorageDefs::ErrorCode BSCounterStorage::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
// (BSSystem/BSMemStorage.cpp): moves the counted position inside [0, uiBufferSize).

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0,
        kInvalidSeek = 1   // reasoned name
    };

    // src: PC_PDB_2019 (values follow the C stdio origins)
    enum SeekMode
    {
        kSeekBegin = 0,
        kSeekCurrent = 1,
        kSeekEnd = 2
    };
}

// src: PC_PDB_2019 (BSStorage, reduced)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;

    unsigned int uiRefCount;    // 08
    void* pStreamBuffer;        // 10
    bool bUseStreamBuffer;      // 18
};

// src: PC_PDB_2019 (BSCounterStorage: counts bytes without storing them)
class BSCounterStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

    unsigned __int64 uiBufferSize;          // 20
    mutable unsigned __int64 uiCurrentPos;  // 28
};

BSStorageDefs::ErrorCode BSCounterStorage::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const
{
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
    switch (aeSeekMode) {
    case BSStorageDefs::kSeekBegin:
        if (aiOffset < 0 || (unsigned __int64)aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = aiOffset;
        break;
    case BSStorageDefs::kSeekCurrent:
        if ((aiOffset < 0 && (unsigned __int64)-aiOffset > uiCurrentPos) || (aiOffset > 0 && uiCurrentPos + aiOffset >= uiBufferSize))
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos += aiOffset;
        break;
    case BSStorageDefs::kSeekEnd:
        if (aiOffset > 0 || (unsigned __int64)-aiOffset >= uiBufferSize)
            eResult = BSStorageDefs::kInvalidSeek;
        else
            uiCurrentPos = uiBufferSize + aiOffset;
        break;
    }
    return eResult;
}
}   // namespace f4m_141b59100

// @f4 0x141b59170
// BSCounterStorage::Read   bsmemstorage.cpp:165
namespace f4m_141b59180 {
class BSCounterStorage;

unsigned int BSCounterStorage_Read(const BSCounterStorage*)
{
    return 0x2u;
}
}   // namespace f4m_141b59180

// @f4 0x141b59180
// BSCounterStorage::Write   bsmemstorage.cpp:174
namespace f4m_141b59190 {
// BSCounterStorage_Write: 24 bytes, BSCounterStorage, virtual function slot 5.
// Adds an amount to the running total and raises the recorded maximum when the
// total catches up with it.  src: RTTI (BSCounterStorage, virtual function slot 5).

struct BSCounterStorage {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Add(uint64_t amount);

    char     pad18[0x18];
    uint64_t m_max;    // 0x20
    uint64_t m_total;  // 0x28
};

int BSCounterStorage::Add(uint64_t amount)
{
    m_total += amount;
    if (m_total >= m_max)
        m_max = m_total + 1;
    return 0;
}
}   // namespace f4m_141b59190
