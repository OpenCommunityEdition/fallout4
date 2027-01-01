#include "f4_common.h"


// @f4 0x140b349a0
// FlashLocationText::UpdateDisplayObject   hudflashobjects.cpp:99
namespace f4m_140b349b0 {
typedef uint64_t (*Callback0R)(void);
extern uint8_t DAT_142c50118[];
extern float DAT_145b5b6d4;
extern void HUDComponentBase_UpdateDisplayObject(uint64_t);
extern void HUDComponentBase_DisableWidgetDisplay(uint64_t);
extern void BSGFxDisplayObject_SetText(uint64_t, uint64_t);

void FlashLocationText_UpdateDisplayObject(int64_t *argument1)
{
  char value1;
  float value2;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0x38)))());
  if (((value1 != '\0') && ((char)argument1[0x20] != '\0')) && (0.0 < *(float *)(argument1 + 0x1f))) {
    value2 = *(float *)(argument1 + 0x1f) - DAT_145b5b6d4;
    *(float *)(argument1 + 0x1f) = value2;
    if (value2 < 0.0) {
      *(uint32_t *)(argument1 + 0x1f) = 0;
    }
    if (((char)argument1[0x20] != '\0') && (*(float *)(argument1 + 0x1f) == 0.0)) {
      *(uint8_t *)(argument1 + 0x20) = 0;
      BSGFxDisplayObject_SetText((uint64_t)(argument1), (uint64_t)(DAT_142c50118));
      HUDComponentBase_DisableWidgetDisplay((uint64_t)(argument1));
    }
  }
  HUDComponentBase_UpdateDisplayObject((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b349b0
