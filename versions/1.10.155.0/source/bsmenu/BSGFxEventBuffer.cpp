#include "bsmenu/bsgfxeventbuffer.h"

void BSGFxEventBuffer::ClearEventBuffers() {
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
}
