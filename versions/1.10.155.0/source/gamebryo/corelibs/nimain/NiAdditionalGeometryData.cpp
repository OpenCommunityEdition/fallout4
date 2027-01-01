#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiAdditionalGeometryData.cpp"
void *_NiMalloc(unsigned __int64);

void NiAdditionalGeometryData::NiAGDDataStream::FillInByteSizeArray(unsigned int *pauiDataArray, unsigned int &uiIndex,
    unsigned int uiArraySize) {
    switch (m_uiType) {
    case 4:
        pauiDataArray[uiIndex++] = 4;
    case 3:
        pauiDataArray[uiIndex++] = 4;
    case 2:
        pauiDataArray[uiIndex++] = 4;
    case 1:
        pauiDataArray[uiIndex++] = 4;
        break;
    case 8:
        pauiDataArray[uiIndex++] = 4;
    case 7:
        pauiDataArray[uiIndex++] = 4;
    case 6:
        pauiDataArray[uiIndex++] = 4;
    case 5:
        pauiDataArray[uiIndex++] = 4;
        break;
    case 12:
        pauiDataArray[uiIndex++] = 4;
    case 11:
        pauiDataArray[uiIndex++] = 4;
    case 10:
        pauiDataArray[uiIndex++] = 4;
    case 9:
        pauiDataArray[uiIndex++] = 4;
        break;
    case 16:
        pauiDataArray[uiIndex++] = 2;
    case 15:
        pauiDataArray[uiIndex++] = 2;
    case 14:
        pauiDataArray[uiIndex++] = 2;
    case 13:
        pauiDataArray[uiIndex++] = 2;
        break;
    case 20:
        pauiDataArray[uiIndex++] = 2;
    case 19:
        pauiDataArray[uiIndex++] = 2;
    case 18:
        pauiDataArray[uiIndex++] = 2;
    case 17:
        pauiDataArray[uiIndex++] = 2;
        break;
    case 24:
        pauiDataArray[uiIndex++] = 1;
    case 23:
        pauiDataArray[uiIndex++] = 1;
    case 22:
        pauiDataArray[uiIndex++] = 1;
    case 21:
        pauiDataArray[uiIndex++] = 1;
        break;
    case 28:
        pauiDataArray[uiIndex++] = 1;
    case 27:
        pauiDataArray[uiIndex++] = 1;
    case 26:
        pauiDataArray[uiIndex++] = 1;
    case 25:
        pauiDataArray[uiIndex++] = 1;
        break;
    case 32:
        pauiDataArray[uiIndex++] = 1;
    case 31:
        pauiDataArray[uiIndex++] = 1;
    case 30:
        pauiDataArray[uiIndex++] = 1;
    case 29:
        pauiDataArray[uiIndex++] = 1;
        break;
    default:
        break;
    }
}

void NiAdditionalGeometryData::NiAGDDataStream::LoadBinary(NiStream &kStream) {
    unsigned char outputValue;
    NiStreamLoadBinary(kStream, &outputValue, 4);
    m_uiType = outputValue;
    NiStreamLoadBinary(kStream, &outputValue, 4);
    m_uiUnitSize = outputValue;
    NiStreamLoadBinary(kStream, m_uiTotalSize);
    NiStreamLoadBinary(kStream, &outputValue, 4);
    m_uiStride = outputValue;
    NiStreamLoadBinary(kStream, &outputValue, 4);
    NiStreamLoadBinary(kStream, m_uiBlockOffset);
    kStream.Istr().Read(this, 1);
}

bool NiAdditionalGeometryData::NiAGDDataStream::IsEqual(const NiAdditionalGeometryData::NiAGDDataStream *pkOther) {
    return m_uiType == pkOther->m_uiType && m_uiUnitSize == pkOther->m_uiUnitSize && m_uiTotalSize == pkOther->m_uiTotalSize &&
        m_uiStride == pkOther->m_uiStride && m_uiBlockOffset == pkOther->m_uiBlockOffset && m_uFlags.QFlags() == pkOther->m_uFlags.QFlags();
}

bool NiAdditionalGeometryData::NiAGDDataBlock::IsEqual(const NiAdditionalGeometryData::NiAGDDataBlock *pkOther) {
    if (m_uiDataBlockSize != pkOther->m_uiDataBlockSize)
        return false;
    return !memcmp(m_pucDataBlock, pkOther->m_pucDataBlock, m_uiDataBlockSize);
}

unsigned char *NiAdditionalGeometryData::NiAGDDataBlock::AllocateBuffer(unsigned int uiBufferSize) {
    return static_cast<unsigned char *>(_NiMalloc(uiBufferSize));
}

void NiAdditionalGeometryData::NiAGDDataBlock::FreeBuffer() {
    unsigned char *ptr = m_pucDataBlock;
    if (ptr && m_bOwnData)
        _NiFree(ptr);
    m_pucDataBlock = 0;
    m_uiDataBlockSize = 0;
    m_bBSHeap = false;
    m_bIsTempData = false;
    m_bOwnData = false;
}

bool NiAdditionalGeometryData::SetDataBlock(unsigned char *pucData, unsigned int uiTotalSize, bool bCopyData) {
    if (DataBlock.m_uiDataBlockSize != uiTotalSize) {
        if (DataBlock.m_pucDataBlock && DataBlock.m_bOwnData)
            _NiFree(DataBlock.m_pucDataBlock);
        DataBlock.m_pucDataBlock = 0;
        DataBlock.m_uiDataBlockSize = 0;
        DataBlock.m_bBSHeap = false;
        DataBlock.m_bIsTempData = false;
        DataBlock.m_bOwnData = false;
    }
    if (!DataBlock.m_pucDataBlock) {
        if (bCopyData) {
            DataBlock.m_bBSHeap = false;
            unsigned char *pucCopyData = static_cast<unsigned char *>(_NiMalloc(uiTotalSize));
            if (pucData)
                ourMemcpy(pucCopyData, pucData, uiTotalSize);
            pucData = pucCopyData;
        }
        DataBlock.m_uiDataBlockSize = uiTotalSize;
        DataBlock.m_pucDataBlock = pucData;
    }
    DataBlock.m_bOwnData = bCopyData;
    return true;
}

const unsigned char *NiAdditionalGeometryData::GetDataBlock(unsigned int &uiBlockSize) {
    uiBlockSize = DataBlock.m_uiDataBlockSize;
    return DataBlock.m_pucDataBlock;
}

unsigned char *NiAdditionalGeometryData::LockDataBlock(unsigned int &uiBlockSize) {
    uiBlockSize = DataBlock.m_uiDataBlockSize;
    return DataBlock.m_pucDataBlock;
}

void NiAdditionalGeometryData::UnlockDataBlock() {
    ++m_uiRevID;
}

unsigned int NiAdditionalGeometryData::GetDataStreamCount() {
    return m_uiDataStreamCount;
}

namespace CreateNS_NiAdditionalGeometryData {

NiObject *Create() {
    return NiAdditionalGeometryData::CreateObject();
}

}  // namespace CreateNS_NiAdditionalGeometryData

NiObject *NiAdditionalGeometryData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 929);
    return new NiAdditionalGeometryData;
}

void NiAdditionalGeometryData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiAdditionalGeometryData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
