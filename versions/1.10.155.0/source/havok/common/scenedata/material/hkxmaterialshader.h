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

class hkxMaterialShader : public hkReferencedObject {
public:
    enum ShaderType {
        EFFECT_TYPE_INVALID,
        EFFECT_TYPE_UNKNOWN,
        EFFECT_TYPE_HLSL_INLINE,
        EFFECT_TYPE_CG_INLINE,
        EFFECT_TYPE_HLSL_FILENAME,
        EFFECT_TYPE_CG_FILENAME,
        EFFECT_TYPE_MAX_ID,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxMaterialShader);
    static const hkClass &staticClass();
    hkxMaterialShader(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_name(flag),
        m_vertexEntryName(flag),
        m_geomEntryName(flag),
        m_pixelEntryName(flag),
        m_data(flag) {
    }
    hkxMaterialShader();
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkEnum<ShaderType, unsigned char> m_type;
    hkStringPtr m_vertexEntryName;
    hkStringPtr m_geomEntryName;
    hkStringPtr m_pixelEntryName;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
};
