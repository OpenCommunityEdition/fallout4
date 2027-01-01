#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkMeshBody;
class hkaBoneAttachment;
class hkbCharacter;
class hkbCharacterSkinInfo;
class hkbSkinLoader;
struct hkContainerHeapAllocator;

class hkbCharacterDebugData : public hkReferencedObject {
public:
    struct MeshBodyIdPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned __int64 m_id;  // 0x0
        hkRefPtr<hkMeshBody> m_mesh;  // 0x8
        hkStringPtr m_filename;  // 0x10
        hkStringPtr m_meshName;  // 0x18
    };
    struct AttachmentIdPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned __int64 m_id;  // 0x0
        hkRefPtr<hkaBoneAttachment> m_attachment;  // 0x8
        hkStringPtr m_filename;  // 0x10
        hkStringPtr m_attachmentName;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterDebugData(hkbCharacter *);
    virtual ~hkbCharacterDebugData();
    void loadSkins(hkbSkinLoader *);
    void unloadSkins(hkbSkinLoader *);
    void refreshSkins(hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> &, hkbSkinLoader *, bool &);
    void getSkinIds(hkbCharacterSkinInfo &);
    const hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> & getSkins() const;
    const hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> & getBoneAttachments() const;
    float getDebugSize() const;
protected:
    float computeDebugSize();
public:
    int m_startStateIndex;  // 0x10
    int m_numCharacterViewers;  // 0x14
protected:
    hkRefPtr<hkbCharacter> m_character;  // 0x18
    float m_debugSize;  // 0x20
    hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> m_skins;  // 0x28
    hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> m_boneAttachments;  // 0x38
    hkBool m_hasRagdoll;  // 0x48
};
