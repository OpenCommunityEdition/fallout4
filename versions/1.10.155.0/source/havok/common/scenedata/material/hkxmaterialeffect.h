#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxMaterialEffect : public hkReferencedObject {
public:
    enum EffectType {
        EFFECT_TYPE_INVALID,
        EFFECT_TYPE_UNKNOWN,
        EFFECT_TYPE_HLSL_FX_INLINE,
        EFFECT_TYPE_CG_FX_INLINE,
        EFFECT_TYPE_HLSL_FX_FILENAME,
        EFFECT_TYPE_CG_FX_FILENAME,
        EFFECT_TYPE_MAX_ID,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxMaterialEffect);
    static const hkClass &staticClass();
    hkxMaterialEffect(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag), m_data(flag) {}
    hkxMaterialEffect();
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkEnum<EffectType, unsigned char> m_type;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
};
