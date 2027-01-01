#include "bsmain/bsutilities.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"

namespace DirectX { namespace PackedVector { unsigned short XMConvertFloatToHalf(float); } }
namespace DirectX { namespace PackedVector { float XMConvertHalfToFloat(unsigned short); } }

bool BSUtilities::HasMorpherController(NiObjectNET *apObj) {
    return false;
}

unsigned short BSUtilities::ConvertFloatToHalf(float afValue) {
    return DirectX::PackedVector::XMConvertFloatToHalf(afValue);
}

float BSUtilities::ConvertHalfToFloat(unsigned short afValue) {
    return DirectX::PackedVector::XMConvertHalfToFloat(afValue);
}
