#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

class hkMemoryMeshSystem;
class hkaAnimationContainer;
class hkaMeshBinding;
class hkbCharacter;
class hkxMesh;
struct hkContainerHeapAllocator;

class hkbSkinLoader : public hkReferencedObject {
public:
    struct SkinEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SkinEntry);
        hkRefPtr<hkMeshBody> m_skin;
        hkStringPtr m_filename;
        hkStringPtr m_skinName;
    };
    struct BoneAttachmentEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoneAttachmentEntry);
        hkRefPtr<hkaBoneAttachment> m_boneAttachment;
        hkStringPtr m_filename;
        hkStringPtr m_boneAttachmentName;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbSkinLoader);
    hkbSkinLoader(hkbAssetLoader *, int, bool, bool, bool);
    virtual ~hkbSkinLoader();
    hkMeshBody *loadSkin(hkbCharacter *, const char *, const char *);
    hkaBoneAttachment *loadBoneAttachment(hkbCharacter *, const char *, const char *);
    void unloadFile(const char *);
    void versionPre2011SkinAndBoneAttachments(hkbCharacter *);
protected:
    hkaMeshBinding *findSkinInFile(hkbCharacter *, const char *, const char *);
    hkaBoneAttachment *findBoneAttachmentInFile(hkbCharacter *, const char *, const char *);
    hkaAnimationContainer *loadAnimationContainer(hkbCharacter *, const char *);
    void resolveTextureFilenames(hkxMesh *, const char *);
    void assignUniqueNamesToMaterials(hkbCharacter *, hkxMesh *);
    hkArray<SkinEntry, hkContainerHeapAllocator> m_loadedSkins;
    hkArray<BoneAttachmentEntry, hkContainerHeapAllocator> m_loadedBoneAttachments;
    hkRefPtr<hkbAssetLoader> m_assetLoader;
    hkMemoryMeshSystem *m_meshSystem;
    int m_maxBonesPerSkin;
    hkBool m_ignoreSkins;
    hkBool m_unloadSkins;
    hkBool m_allowMipmap;
};
