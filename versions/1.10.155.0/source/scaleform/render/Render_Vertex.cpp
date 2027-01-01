#include "scaleform/render/render_vertex.h"

namespace Scaleform { namespace Render { void ConvertVertices(const VertexFormat &, void *, const VertexFormat &, void *, unsigned int, void **); } }

namespace Scaleform { namespace Render {

unsigned __int64 ConvertVertices_Buffered(const VertexFormat &arVertexFormat, unsigned char **apValue, const VertexFormat &arVertexFormat2,
                                          unsigned char *apValue2, unsigned __int64 aiValue, unsigned int *apValue3, void **apBuffer) {
    unsigned int uiSize = arVertexFormat2.Size;
    unsigned int uiValue = static_cast<unsigned int>(aiValue / uiSize) > *apValue3 ? *apValue3 :
        static_cast<unsigned int>(aiValue / uiSize);
    ConvertVertices(arVertexFormat, *apValue, arVertexFormat2, apValue2, uiValue, apBuffer);
    *apValue += arVertexFormat.Size * uiValue;
    *apValue3 -= uiValue;
    return uiValue * uiSize;
}

SystemVertexFormat::~SystemVertexFormat() {}

}}  // namespace Scaleform::Render
