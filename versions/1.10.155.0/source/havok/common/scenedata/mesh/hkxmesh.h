#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkxMaterial;
class hkxMeshSection;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

class hkxMesh : public hkReferencedObject {
public:
    class UserChannelInfo : public hkxAttributeHolder {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(UserChannelInfo);
        static const hkClass &staticClass();
        UserChannelInfo(const UserChannelInfo &);
        UserChannelInfo(hkFinishLoadedObjectFlag f) : hkxAttributeHolder(f), m_name(f), m_className(f) {}
        UserChannelInfo();
        static const hkInternalClassMember Members[];
        hkStringPtr m_name;
        hkStringPtr m_className;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxMesh);
    static const hkClass &staticClass();
    hkxMesh(hkFinishLoadedObjectFlag);
    hkxMesh();
    virtual ~hkxMesh();
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void appendGeometry(hkGeometry &, hkArray<hkxMaterial *, hkContainerHeapAllocator> *) const;
    void removeUserChannel(int);
    static const hkInternalClassMember Members[];
    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;
    hkArray<hkRefPtr<UserChannelInfo>, hkContainerHeapAllocator> m_userChannelInfos;
};
