#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MeshBodyIdPair);
        unsigned __int64 m_id;  // 0x0
        hkRefPtr<hkMeshBody> m_mesh;  // 0x8
        hkStringPtr m_filename;  // 0x10
        hkStringPtr m_meshName;  // 0x18
    };
    struct AttachmentIdPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AttachmentIdPair);
        unsigned __int64 m_id;  // 0x0
        hkRefPtr<hkaBoneAttachment> m_attachment;  // 0x8
        hkStringPtr m_filename;  // 0x10
        hkStringPtr m_attachmentName;  // 0x18
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterDebugData);
    hkbCharacterDebugData(hkbCharacter *);
    virtual ~hkbCharacterDebugData();
    void loadSkins(hkbSkinLoader *);
    void unloadSkins(hkbSkinLoader *);
    void refreshSkins(hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> &, hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> &, hkbSkinLoader *, bool &);
    void getSkinIds(hkbCharacterSkinInfo &);
    const hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator> & getSkins() const { return m_skins; }
    const hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator> & getBoneAttachments() const {
        return m_boneAttachments;
    }
    float getDebugSize() const { return m_debugSize; }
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
