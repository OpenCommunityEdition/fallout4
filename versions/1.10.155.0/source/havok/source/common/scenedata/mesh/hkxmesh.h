#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/attributes/hkxattributeholder.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        UserChannelInfo(const hkxMesh::UserChannelInfo &);
        UserChannelInfo(hkFinishLoadedObjectFlag);
        UserChannelInfo();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x20
        hkStringPtr m_className;  // 0x28
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxMesh(hkFinishLoadedObjectFlag);
    hkxMesh();
    virtual ~hkxMesh();
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void appendGeometry(hkGeometry &, hkArray<hkxMaterial *, hkContainerHeapAllocator> *) const;
    void removeUserChannel(int);
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;  // 0x10
    hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator> m_userChannelInfos;  // 0x20
};
