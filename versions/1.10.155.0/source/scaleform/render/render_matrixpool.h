#pragma once
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { class Cxform; template <class T> class Matrix2x4; template <class T> class Matrix3x4; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class DataHeader; class HMatrix; class MatrixPool; struct DataPage; struct EntryHandle; struct HandlePage; struct HandlePageBase; }}}

namespace Scaleform {

namespace Render {

namespace MatrixPoolImpl {

class HMatrixConstants {
public:
    enum ElementIndex {
        Element_Cxform,
        Element_T0,
        Element_T1,
        Element_UserData,
        Element_Matrix,
        Element_Last_Index = 4,
    };
    enum FormatBits {
        Has_Cxform = 1,
        Has_T0,
        Has_T1 = 4,
        Has_UserData = 8,
        Has_3D = 16,
        Has_2D = 0,
        Has_T0_T1 = 6,
        Has_Cxform_T0 = 3,
        Has_Cxform_T0_T1 = 7,
        Has_Cxform_3D = 17,
        Has_Cxform_T0_3D = 19,
        Has_Cxform_T0_T1_3D = 23,
    };
    struct ElementsInfo {
        unsigned char Offsets[5];  // 0x0
    };
    // The data is in units of 16 bytes: the other elements first, and the matrix of 2 or 3 units at the end.
    static unsigned GetFormatDataSize(unsigned formatBits) {
        return (MatrixElementSizeTable[formatBits & 0xF].Offsets[Element_Matrix] + ((formatBits & Has_3D) ? 3 : 2)) * 16;
    }
    static Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo MatrixElementSizeTable[16];
};

struct EntryHandle {
    void ReleaseHandle();
    Scaleform::Render::MatrixPoolImpl::HandlePage * GetHandlePage();
    void ReallocToFormat(unsigned int);
    void ReallocAddElement(Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex);
    void AddRef();
    void Release();
    void *GetData(HMatrixConstants::ElementIndex index);
    void *GetUserDataPtr();
    Scaleform::Render::Matrix2x4<float> * GetMatrixPtr();
    Scaleform::Render::Matrix3x4<float> * GetMatrix3DPtr();
    Scaleform::Render::Cxform * GetCxformPtr();
    Scaleform::Render::Matrix2x4<float> * GetTextureMatrixPtr(Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex);
    bool FormatHasElement(HMatrixConstants::ElementIndex index) const;
    unsigned GetFormatBits() const;
    union {
        Scaleform::Render::MatrixPoolImpl::DataHeader * pHeader;  // 0x0
        Scaleform::Render::MatrixPoolImpl::EntryHandle * pNext;  // 0x0
    };
};

class EntryHandleTable {
    bool allocEntryPage();
    void freeEntryPage(Scaleform::Render::MatrixPoolImpl::HandlePage *);
public:
    EntryHandleTable(Scaleform::MemoryHeap *, Scaleform::Render::MatrixPoolImpl::MatrixPool *);
    ~EntryHandleTable();
    Scaleform::Render::MatrixPoolImpl::EntryHandle * AllocEntry(Scaleform::Render::MatrixPoolImpl::DataHeader *);
    void FreeEntry(Scaleform::Render::MatrixPoolImpl::EntryHandle *);
private:
    Scaleform::MemoryHeap * pHeap;  // 0x0
    Scaleform::Render::MatrixPoolImpl::MatrixPool * pPool;  // 0x8
    Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase> FullPages;  // 0x10
    Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase> PartiallyFreePages;  // 0x20
};

class DataHeader : public Scaleform::Render::MatrixPoolImpl::HMatrixConstants {
public:
    void AddRef() { ++RefCount; }
    void Release();
    UByte *GetDataStart() { return (UByte *)(this + 1); }
    void *GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * 16; }
    void *GetUserDataPtr() { return GetData(Element_UserData); }
    Matrix2x4<float> *GetMatrixPtr() { return (Matrix2x4<float> *)GetData(Element_Matrix); }
    Matrix3x4<float> *GetMatrix3DPtr() { return (Matrix3x4<float> *)GetData(Element_Matrix); }
    Cxform *GetCxformPtr() { return (Cxform *)GetData(Element_Cxform); }
    Matrix2x4<float> *GetTextureMatrixPtr(ElementIndex index) { return (Matrix2x4<float> *)GetData(index); }
    const Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo & GetElementInfo() const {
        return Scaleform::Render::MatrixPoolImpl::HMatrixConstants::MatrixElementSizeTable[Format & 0xF];
    }
    bool FormatHasElement(Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex aeElementIndex) {
        return ((1 << aeElementIndex) & Format) != 0;
    }
    unsigned int GetFormatBits() const { return Format; }
    Scaleform::Render::MatrixPoolImpl::DataPage * GetDataPage();
    Scaleform::Render::MatrixPoolImpl::DataHeader * GetNextHeader(unsigned int);
    Scaleform::Render::MatrixPoolImpl::EntryHandle * pHandle;  // 0x0
    unsigned long RefCount;  // 0x8
    short DataPageOffset;  // 0xc
    unsigned char UnitSize;  // 0xe
    unsigned char Format;  // 0xf
};

inline void EntryHandle::AddRef() { pHeader->AddRef(); }
inline void EntryHandle::Release() { pHeader->Release(); }
inline void *EntryHandle::GetData(HMatrixConstants::ElementIndex index) { return pHeader->GetData(index); }
inline void *EntryHandle::GetUserDataPtr() { return pHeader->GetUserDataPtr(); }
inline Matrix2x4<float> *EntryHandle::GetMatrixPtr() { return pHeader->GetMatrixPtr(); }
inline Matrix3x4<float> *EntryHandle::GetMatrix3DPtr() { return pHeader->GetMatrix3DPtr(); }
inline Cxform *EntryHandle::GetCxformPtr() { return pHeader->GetCxformPtr(); }
inline Matrix2x4<float> *EntryHandle::GetTextureMatrixPtr(HMatrixConstants::ElementIndex index) { return pHeader->GetTextureMatrixPtr(index); }
inline bool EntryHandle::FormatHasElement(HMatrixConstants::ElementIndex index) const { return pHeader->FormatHasElement(index); }
inline unsigned EntryHandle::GetFormatBits() const { return pHeader->GetFormatBits(); }

class HMatrix : public Scaleform::Render::MatrixPoolImpl::HMatrixConstants {
    static Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex toTextureElementIndex(unsigned int auiValue) {
        return static_cast<Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex>(auiValue + 1);
    }
public:
    HMatrix(const Scaleform::Render::MatrixPoolImpl::HMatrix &arHMatrix) {
        Scaleform::Render::MatrixPoolImpl::EntryHandle *pHandle2 = arHMatrix.pHandle;
        pHandle = pHandle2;
        if (pHandle2 != &NullHandle)
            ++pHandle2->pHeader->RefCount;
    }
    HMatrix() : pHandle(&NullHandle) {}
private:
    HMatrix(Scaleform::Render::MatrixPoolImpl::EntryHandle *apEntryHandle) : pHandle(apEntryHandle) {}
public:
    ~HMatrix() {
        if (pHandle != &NullHandle)
            pHandle->pHeader->Release();
    }
    void Clear();
    bool IsNull() const { return pHandle == &NullHandle; }
    void operator=(const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    bool operator==(const Scaleform::Render::MatrixPoolImpl::HMatrix &arHMatrix) const { return pHandle == arHMatrix.pHandle; }
    bool operator!=(const HMatrix &other) const { return pHandle != other.pHandle; }
    void SetMatrix2D(const Scaleform::Render::Matrix2x4<float> &);
    void SetCxform(const Scaleform::Render::Cxform &);
    void SetTextureMatrix(const Scaleform::Render::Matrix2x4<float> &, unsigned int);
    void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    void SetUserData(const void *, unsigned __int64);
    void SetUserDataFloat(const float *apValue, unsigned __int64 aiValue) { SetUserData(apValue, aiValue * 4); }
    // Elements that the matrix does not have are the identity.
    const Matrix3x4<float> &GetMatrix3D() const { return !Has3D() ? Matrix3x4<float>::Identity : *pHandle->GetMatrix3DPtr(); }
    const Matrix2x4<float> &GetMatrix2D() const { return *pHandle->GetMatrixPtr(); }
    const Cxform &GetCxform() const { return !HasCxform() ? Cxform::Identity : *pHandle->GetCxformPtr(); }
    const Matrix2x4<float> &GetTextureMatrix(unsigned index) const {
        ElementIndex element = toTextureElementIndex(index);
        return !pHandle->FormatHasElement(element) ? Matrix2x4<float>::Identity : *pHandle->GetTextureMatrixPtr(element);
    }
    const void *GetUserData() const { return !HasUserData() ? 0 : pHandle->GetUserDataPtr(); }
    const float *GetUserDataFloat() const { return (const float *)GetUserData(); }
    unsigned int GetFormatBits() const { return pHandle->pHeader->Format; }
    bool HasCxform() const { return (pHandle->GetFormatBits() & Has_Cxform) != 0; }
    bool HasTextureMatrix(unsigned int auiValue) const { return (pHandle->pHeader->Format & (1 << auiValue + 1)) != 0; }
    bool HasUserData() const { return (pHandle->GetFormatBits() & Has_UserData) != 0; }
    bool Has3D() const { return (pHandle->GetFormatBits() & Has_3D) != 0; }
private:
    static Scaleform::Render::MatrixPoolImpl::EntryHandle NullHandle;
    Scaleform::Render::MatrixPoolImpl::EntryHandle * pHandle;  // 0x0
};

class MatrixPool : public Scaleform::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool, 73>, public Scaleform::Render::MatrixPoolImpl::HMatrixConstants {
public:
    enum SqueezeType {
        Squeeze_Incremental,
        Squeeze_Full,
        Squeeze_Force,
    };
    MatrixPool(Scaleform::MemoryHeap *);
    virtual ~MatrixPool();
    Scaleform::Render::MatrixPoolImpl::HMatrix CreateMatrix(const Scaleform::Render::Matrix3x4<float> &, const Scaleform::Render::Cxform &, unsigned int);
    Scaleform::Render::MatrixPoolImpl::HMatrix CreateMatrix(const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Cxform &, unsigned int);
    Scaleform::Render::MatrixPoolImpl::HMatrix CreateMatrix(const Scaleform::Render::Matrix3x4<float> &, unsigned int);
    Scaleform::Render::MatrixPoolImpl::HMatrix CreateMatrix(const Scaleform::Render::Matrix2x4<float> &, unsigned int);
    Scaleform::Render::MatrixPoolImpl::HMatrix CreateMatrix(unsigned int);
    bool MemorySqueeze(Scaleform::Render::MatrixPoolImpl::MatrixPool::SqueezeType);
    unsigned __int64 GetAllocatedSpace() const;
private:
    Scaleform::Render::MatrixPoolImpl::MatrixPool * getThis() { return this; }
    Scaleform::Render::MatrixPoolImpl::EntryHandle * createMatrixHelper(const Scaleform::Render::Matrix3x4<float> &, const Scaleform::Render::Cxform &, unsigned int);
    Scaleform::Render::MatrixPoolImpl::EntryHandle * createMatrixHelper(const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Cxform &, unsigned int);
    bool allocDataPage();
    void freeDataPage(Scaleform::Render::MatrixPoolImpl::DataPage *);
    bool ensureAllocSpace(unsigned __int64);
    Scaleform::Render::MatrixPoolImpl::DataHeader * allocData(unsigned __int64, Scaleform::Render::MatrixPoolImpl::EntryHandle *);
    Scaleform::Render::MatrixPoolImpl::EntryHandle * allocMatrixData(unsigned int);
    bool reallocMatrixData(Scaleform::Render::MatrixPoolImpl::EntryHandle *, unsigned int);
    bool squeezeMemoryRange(Scaleform::Render::MatrixPoolImpl::DataPage *, Scaleform::Render::MatrixPoolImpl::DataPage *, Scaleform::Render::MatrixPoolImpl::MatrixPool::SqueezeType);
    Scaleform::MemoryHeap * pHeap;  // 0x10
    unsigned __int64 AllocatedSpace;  // 0x18
    unsigned __int64 DataPageCount;  // 0x20
    unsigned __int64 FreedSpace;  // 0x28
    Scaleform::Render::MatrixPoolImpl::EntryHandleTable HandleTable;  // 0x30
    Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage> DataPages;  // 0x60
    Scaleform::Render::MatrixPoolImpl::DataPage * pAllocPage;  // 0x70
    Scaleform::Render::MatrixPoolImpl::DataPage * pSqueezePage;  // 0x78
    Scaleform::Render::MatrixPoolImpl::DataPage * pLastFreedPage;  // 0x80
};

}  // namespace MatrixPoolImpl

}  // namespace Render

}  // namespace Scaleform
