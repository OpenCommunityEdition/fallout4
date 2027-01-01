#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bea9a0
// WorkbenchMenuBase::OnMenuStackChanged   workbenchmenubase.cpp:394
namespace f4m_140bea9b0 {
extern unsigned char strWorkbenchItem3D_f[];

void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void IMenu_OnMenuStackChanged(void*);
uint8_t IMenu_IsMenuDisplayEnabled(void*);

void WorkbenchMenuBase_OnMenuStackChanged(void* object)
{
    IMenu_OnMenuStackChanged(object);
    void* result = Interface3D_Renderer_GetByName(strWorkbenchItem3D_f);
    if (result != 0) {
        if (IMenu_IsMenuDisplayEnabled(object) != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace f4m_140bea9b0
