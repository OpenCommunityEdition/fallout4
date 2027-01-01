#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>

// @f4 0x1406a7520
// BGSPackageDataList::MoveTowardFront   bgsnamedpackagedata.cpp:332
namespace f4m_1406a7530 {
struct IPackageData
{
    virtual ~IPackageData();
};

class BGSPackageDataList
{
public:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;

    bool MoveTowardFront(IPackageData const* apData);
};

// src: PC_PDB_2019 0x1406a7530
bool BGSPackageDataList::MoveTowardFront(IPackageData const* apData)
{
    unsigned int size = uiDataSize;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    if (size) {
        do {
            if (pDataA[i] == apData) {
                found = i;
                i = size;
            }
            ++i;
        } while (i < size);
        if (found == 0)
            goto notFound;
    }
    if (found >= size) {
notFound:
        return false;
    }
    unsigned int prev = found - 1;
    if (prev >= size)
        return true;
    IPackageData* tmp = pDataA[prev];
    pDataA[prev] = pDataA[found];
    pDataA[found] = tmp;
    unsigned char* uids = pUIDsA;
    unsigned char* a = &uids[found];
    unsigned char* b = &uids[prev];
    unsigned char t = *a;
    *a = *b;
    *b = t;
    return true;
}
}   // namespace f4m_1406a7530

// @f4 0x1406a7c10
// BGSPackageDataList::GetNextUID   bgsnamedpackagedata.cpp:118
namespace f4m_1406a7c20 {
// src: PC_PDB_2019 0x1406a7c20
// Hands out the next package data id that no entry in the list uses yet (0xff when all are taken).

class BGSPackageDataList
{
public:
    unsigned char GetNextUID();

    void* pFirst;
    unsigned char* pUIDs;
    uint16_t usCount;
    unsigned char ucNextUID;
};

unsigned char BGSPackageDataList::GetNextUID()
{
    unsigned char ucUID = ucNextUID;
    bool bInUse = true;
    unsigned int uiTries = 0;
    while (bInUse && uiTries < 0xff)
    {
        ucUID = ucNextUID;
        unsigned int uiCount = usCount;
        ++uiTries;
        unsigned char ucNext = ucUID + 1;
        ucNextUID = ucNext;
        if (ucNextUID >= 0xff)
            ucNextUID = 0;
        bInUse = false;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            if (pUIDs[i] == ucUID)
            {
                bInUse = true;
                i = uiCount;
            }
        }
    }
    if (bInUse)
        ucUID = 0xff;
    return ucUID;
}
}   // namespace f4m_1406a7c20
