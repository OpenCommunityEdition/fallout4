#include "f4_common.h"


// @f4 0x142336050
// Scaleform::Render::HAL::drawMaskClearRectangles   render_hal.cpp:1117
namespace f4m_142336060 {
namespace Scaleform {
namespace Render {
template <class T>
class Matrix2x4 {
    __declspec(align(16)) T M[2][4];

public:
    Matrix2x4()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }
    void SetToAppend(const Matrix2x4& first, const Matrix2x4& second);
};

typedef Matrix2x4<float> Matrix2F;

namespace MatrixPoolImpl {
struct DataHeader {
    char AllocationState[0xf];
    unsigned char Format;
};

struct EntryHandle {
    DataHeader* pHeader;
};

struct MatrixElementOffsets {
    unsigned char Matrix;
    unsigned char OptionalElements[4];
};
extern "C" const MatrixElementOffsets DAT_143872fd4[16];

class HMatrix {
    EntryHandle* pHandle;

public:
    const Matrix2F& GetMatrix2D() const
    {
        const DataHeader* header = pHandle->pHeader;
        const int offset = DAT_143872fd4[header->Format & 0xf].Matrix << 4;
        return *reinterpret_cast<const Matrix2F*>(reinterpret_cast<const char*>(header + 1) + offset);
    }
};
} // namespace MatrixPoolImpl

class MatrixState {
    char MatrixStateData[0x1e0];

public:
    Matrix2F UserView;
};

class HAL {
    struct VirtualMethods {
        void (*RenderMethods[80])();
        void (*drawMaskClearRectangles)(HAL*, const Matrix2F*, size_t);
    };

    char HALState[0x20];
    MatrixState* Matrices;
protected:
    virtual void drawMaskClearRectangles(const MatrixPoolImpl::HMatrix* bounds, size_t count);
};

// src: PC_PDB_2019 0x142336060
void HAL::drawMaskClearRectangles(const MatrixPoolImpl::HMatrix* bounds, size_t count)
{
    size_t first = 0;
    if (!count)
        return;

    do {
        const size_t BatchSize = 32;
        const size_t batch = count < BatchSize ? count : BatchSize;
        Matrix2F matrices[BatchSize];
        for (unsigned i = 0; i < batch; ++i)
            matrices[i].SetToAppend(bounds[first + i].GetMatrix2D(), Matrices->UserView);

        const VirtualMethods* methods = *reinterpret_cast<const VirtualMethods* const*>(this);
        methods->drawMaskClearRectangles(this, matrices, batch);
        count -= batch;
        first += batch;
    } while (count);
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142336060

