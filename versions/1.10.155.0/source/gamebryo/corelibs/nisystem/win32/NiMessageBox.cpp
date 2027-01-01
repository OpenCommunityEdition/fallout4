#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971770
// NiMessageBox::DefaultMessageBox   nimessagebox.cpp:26
namespace f4m_142971780 {
// Reference: saved FNV message-box helper; actual IAT, argument order and MB_TOPMOST value verified against target.
int NiMessageBox_DefaultMessageBox(const char* text,const char* title){MessageBoxA(0,text,title,MB_TOPMOST);return 0;}
}   // namespace f4m_142971780
