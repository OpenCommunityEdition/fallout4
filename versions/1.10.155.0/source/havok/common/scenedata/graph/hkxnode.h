#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkReferencedObject;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T> class hkRefPtr;

class hkxNode : public hkxAttributeHolder {
public:
    struct AnnotationData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AnnotationData);
        static const hkClass &staticClass();
        AnnotationData(hkFinishLoadedObjectFlag flag) : m_description(flag) {}
        AnnotationData();
        static const hkInternalClassMember Members[];
        float m_time;
        hkStringPtr m_description;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxNode);
    static const hkClass &staticClass();
    hkxNode(hkFinishLoadedObjectFlag flag) :
        hkxAttributeHolder(flag),
        m_name(flag),
        m_object(flag),
        m_keyFrames(flag),
        m_children(flag),
        m_annotations(flag),
        m_linearKeyFrameHints(flag),
        m_userProperties(flag) {
    }
    hkxNode();
    virtual ~hkxNode();
    hkxNode *findChildByName(const char *) const;
    hkxNode *findDescendantByName(const char *) const;
    void replaceAllObjects(const hkReferencedObject *, const hkReferencedObject *);
    hkResult getPathToNode(const hkxNode *, hkArray<const hkxNode *, hkContainerHeapAllocator> &) const;
    int getNumDescendants() const;
    hkRefVariant findVariantByObject(const hkReferencedObject *) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefVariant m_object;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_keyFrames;
    hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator> m_children;
    hkArray<AnnotationData, hkContainerHeapAllocator> m_annotations;
    hkArray<float, hkContainerHeapAllocator> m_linearKeyFrameHints;
    hkStringPtr m_userProperties;
    hkBool m_selected;
    hkBool m_bone;
};
