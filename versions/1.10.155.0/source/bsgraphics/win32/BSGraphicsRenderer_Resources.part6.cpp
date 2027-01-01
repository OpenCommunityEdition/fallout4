#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d37ed0
// DirectX::IsSRGB   directxtex.inl:109
namespace f4m_141d37ee0 {
// True for the value kinds 29, 72, 75, 78, 91, 93 and 99. Real name and enum unknown.

bool DirectX_IsSRGB(int32_t kind)
{
    switch (kind) {
    case 29:
    case 72:
    case 75:
    case 78:
    case 91:
    case 93:
    case 99:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141d37ee0

// @f4 0x141d37f50
// BSGraphics::State::QImmediateTextureLoads   bsgraphicsstate.h:152
namespace f4m_141d37f60 {
// movzx eax, byte ptr [rcx + 0x3b1]. // src: reasoned name

unsigned char BSGraphics_State_QImmediateTextureLoads(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x3b1);
}
}   // namespace f4m_141d37f60

// @f4 0x141d37f60
// BSD3DResourceCreator::TextureCreationRequest::Setup   bsd3dresourcecreator.h:177
namespace f4m_141d37f70 {
void BSD3DResourceCreator_TextureCreationRequest_Setup(uint64_t *destination, uint64_t first, uint64_t second,
                   uint64_t third) {
  destination[0] = first;
  destination[1] = second;
  destination[2] = third;
}
}   // namespace f4m_141d37f70
