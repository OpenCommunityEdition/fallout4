#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/render/render_matrixpool.h"

namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class DataHeader; class EntryHandleTable; class MatrixPool; struct DataPage; struct EntryHandle; struct HandlePageBase; }}}

namespace Scaleform {

namespace Render {

namespace MatrixPoolImpl {

struct HandlePageBase : public Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::HandlePageBase> {
    unsigned int UseCount;  // 0x10
    Scaleform::Render::MatrixPoolImpl::EntryHandle * pFreeList;  // 0x18
    Scaleform::Render::MatrixPoolImpl::EntryHandleTable * pTable;  // 0x20
};

struct HandlePage : public Scaleform::Render::MatrixPoolImpl::HandlePageBase {
    void AddEntriesToFreeList();
    Scaleform::Render::MatrixPoolImpl::EntryHandle Entries[249];  // 0x28
};

struct DataPage : public Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::DataPage> {
    static unsigned __int64 GetDataSize();
    unsigned char * GetData();
    Scaleform::Render::MatrixPoolImpl::DataHeader * GetFirstHeader();
    Scaleform::Render::MatrixPoolImpl::DataHeader * GetHeaderTailEnd();
    Scaleform::Render::MatrixPoolImpl::DataHeader * GetHeaderBufferEnd();
    void Init(Scaleform::Render::MatrixPoolImpl::MatrixPool *);
    Scaleform::Render::MatrixPoolImpl::DataHeader * CreateDataHeader(void *, unsigned __int64, Scaleform::Render::MatrixPoolImpl::EntryHandle *);
    void CopyData(Scaleform::Render::MatrixPoolImpl::DataHeader *, Scaleform::Render::MatrixPoolImpl::DataHeader *);
    Scaleform::Render::MatrixPoolImpl::MatrixPool * pPool;  // 0x10
    unsigned short FreeTail;  // 0x18
    unsigned short FreeMiddle;  // 0x1a
};

struct DefaultMatrixData {
    DefaultMatrixData();
    union {
        Scaleform::Render::MatrixPoolImpl::DataHeader Data;  // 0x0
        unsigned char DataBytes[48];  // 0x0
    };
};

}  // namespace MatrixPoolImpl

}  // namespace Render

}  // namespace Scaleform
