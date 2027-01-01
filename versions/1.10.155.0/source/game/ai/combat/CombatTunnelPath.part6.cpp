#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1409bbc30
// bhkCharacterController::QSupportLayer   bhkcharactercontroller.h:721
namespace f4m_1409bbc40 {
// src: reasoned name. An object with a uint32_t field at +0x420.
struct FieldHolder_u32_420 {
    char unk00[0x420];
    uint32_t field;  // 420
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportLayer(const FieldHolder_u32_420* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc40

// @f4 0x1409bbc40
// bhkCharacterController::QSupportMaterial   bhkcharactercontroller.h:719
namespace f4m_1409bbc50 {
// src: reasoned name. An object with a uint32_t field at +0x41c.
struct FieldHolder_u32_41c {
    char unk00[0x41c];
    uint32_t field;  // 41c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t bhkCharacterController_QSupportMaterial(const FieldHolder_u32_41c* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc50
