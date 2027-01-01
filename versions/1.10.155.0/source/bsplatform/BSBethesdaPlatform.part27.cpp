#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <map>
#include <utility>
#include <windows.h>
#include <stdarg.h>
#include <vector>
#include <chrono>
#include "BSSpinLock.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142579030
// BSStaticStringT<40>::~BSStaticStringT<40>
namespace f4m_142579040 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStaticStringT_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_142579040
