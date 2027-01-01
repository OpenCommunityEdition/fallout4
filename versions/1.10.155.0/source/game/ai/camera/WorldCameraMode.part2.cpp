#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140841c50
// TESObjectCELL::ForEachReference<`anonymous namespace'::MoveMapRefFunctor>   tesobjectcell.h:798
namespace f4m_140841c60 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

class NiAVObject {
public:
    void** vftable;
    uint8_t unk08[0x20];
    NiNode* m_parent;
};

struct NiNodeVtbl {
    void* slots[58];
    void (*AttachChild)(NiNode* apThis, NiAVObject* apChild, bool abFirstAvail);
    void* slots59_60[2];
    void (*DetachChild)(NiNode* apThis, NiAVObject* apChild);
};

class NiNode {
public:
    NiNodeVtbl* vftable;

    __forceinline void AttachChild(NiAVObject* apChild, bool abFirstAvail)
    {
        vftable->AttachChild(this, apChild, abFirstAvail);
    }

    __forceinline void DetachChild(NiAVObject* apChild)
    {
        vftable->DetachChild(this, apChild);
    }
};

class TESBoundObject {
public:
    void** vftable;
    uint64_t unk08;
    uint32_t uiFormFlags;

    __forceinline bool IsMarker() const
    {
        return ((uiFormFlags >> 28) & 1) != 0;
    }
};

class TESObjectREFR;

struct TESObjectREFRVtbl {
    void* slots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    TESObjectREFRVtbl* vftable;
    uint8_t unk08[0xd8];
    TESBoundObject* pObjectReference;

    __forceinline NiAVObject* Get3D() const
    {
        return vftable->Get3D(this);
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline operator T*() const { return m_pObject; }
    __forceinline T* operator->() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

namespace anon_140841c60 {

class MoveMapRefFunctor {
public:
    NiNode* pTargetNode;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* apRef)
    {
        if (apRef && apRef->pObjectReference->IsMarker()) {
            NiAVObject* p3D = apRef->Get3D();
            p3D->m_parent->DetachChild(p3D);
            pTargetNode->AttachChild(p3D, true);
        }
        return BSContainer::kContinue;
    }
};

class TESObjectCELL_Sub {
public:
    uint8_t unk00[0x70];
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    uint8_t unk88[0x38];
    BSSpinLock kSpinLock;

    BSContainer::ForEachResult ForEachReference(MoveMapRefFunctor& aFunc);
};

// src: PC_PDB_2019 0x140841c60
BSContainer::ForEachResult TESObjectCELL_Sub::ForEachReference(MoveMapRefFunctor& aFunc)
{
    BSAutoLock<BSSpinLock> lock(kSpinLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (int32_t i = static_cast<int32_t>(ReferencesA.QSize()) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
        result = aFunc(ReferencesA[static_cast<uint32_t>(i)]);
    }
    return result;
}

} // namespace anon_140841c60
}   // namespace f4m_140841c60

// @f4 0x142a70120
// `dynamic initializer for 'sMapCloudNIF''   worldcameramode.cpp:37
namespace f4m_142a70130 {
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
}   // namespace f4m_142a70130

// @f4 0x142a70180
// `dynamic initializer for 'sWorldCameraOverlayNormalSnowTexture''   worldcameramode.cpp:41
namespace f4m_142a70190 {
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");
}   // namespace f4m_142a70190

// @f4 0x142a701e0
// `dynamic initializer for 'sWorldCameraOverlayNormalTexture''   worldcameramode.cpp:40
namespace f4m_142a701f0 {
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");
}   // namespace f4m_142a701f0

// @f4 0x142a70240
// `dynamic initializer for 'sWorldDefaultWorldSpace_G''   worldcameramode.cpp:36
namespace f4m_142a70250 {
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
}   // namespace f4m_142a70250

// @f4 0x142bc43a0
// `dynamic atexit destructor for 'fOverlayNormalSnowStrength''
namespace f4m_142bc43b0 {
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);
}   // namespace f4m_142bc43b0

// @f4 0x142bc43e0
// `dynamic atexit destructor for 'fOverlayNormalStrength''
namespace f4m_142bc43f0 {
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);
}   // namespace f4m_142bc43f0

// @f4 0x142bc4420
// `dynamic atexit destructor for 'fOverlayScale''
namespace f4m_142bc4430 {
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);
}   // namespace f4m_142bc4430

// @f4 0x142bc4460
// `dynamic atexit destructor for 'fOverlaySnowScale''
namespace f4m_142bc4470 {
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);
}   // namespace f4m_142bc4470

// @f4 0x142bc44a0
// `dynamic atexit destructor for 'fWorldCameraDepthBlurScale''
namespace f4m_142bc44b0 {
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);
}   // namespace f4m_142bc44b0

// @f4 0x142bc44e0
// `dynamic atexit destructor for 'fWorldCameraFocalDepth''
namespace f4m_142bc44f0 {
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);
}   // namespace f4m_142bc44f0

// @f4 0x142bc4520
// `dynamic atexit destructor for 'fWorldCameraMaximumDepthBlur''
namespace f4m_142bc4530 {
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);
}   // namespace f4m_142bc4530

// @f4 0x142bc4560
// `dynamic atexit destructor for 'fWorldCameraNearDepthBlurScale''
namespace f4m_142bc4570 {
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);
}   // namespace f4m_142bc4570

// @f4 0x142bc45a0
// `dynamic atexit destructor for 'fWorldTransitionHeight''
namespace f4m_142bc45b0 {
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);
}   // namespace f4m_142bc45b0

// @f4 0x142bc45e0
// `dynamic atexit destructor for 'sMapCloudNIF''
namespace f4m_142bc45f0 {
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
}   // namespace f4m_142bc45f0

// @f4 0x142bc4620
// `dynamic atexit destructor for 'sWorldCameraOverlayNormalSnowTexture''
namespace f4m_142bc4630 {
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");
}   // namespace f4m_142bc4630

// @f4 0x142bc4660
// `dynamic atexit destructor for 'sWorldCameraOverlayNormalTexture''
namespace f4m_142bc4670 {
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");
}   // namespace f4m_142bc4670

// @f4 0x142bc46a0
// `dynamic atexit destructor for 'sWorldDefaultWorldSpace_G''
namespace f4m_142bc46b0 {
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
}   // namespace f4m_142bc46b0
