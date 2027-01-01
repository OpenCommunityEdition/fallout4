#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>

// @f4 0x14034cf20
// TESObjectWEAP::GetFireNodeName   tesobjectweap.cpp:2640
namespace f4m_14034cf30 {
// src: reasoned name

extern unsigned char WEAPON_PROJECTILE_NODE_f[];

void* TESObjectWEAP_GetFireNodeName()
{
    return WEAPON_PROJECTILE_NODE_f;
}
}   // namespace f4m_14034cf30
