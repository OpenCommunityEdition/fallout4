#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <ctype.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14006e470
// EffectItem::QRawCost   effectitem.h:181
namespace f4m_14006e470 {
// EffectItem_QRawCost: float getter at offset 0x18.
// src: reasoned â€” movss getter shape.
struct Self14006e470 {
    void* f00;
    void* f08;
    void* f10;
    float value;
};
float EffectItem_QRawCost(Self14006e470* self) { return self->value; }
}   // namespace f4m_14006e470
