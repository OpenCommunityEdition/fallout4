#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
class BGSTerrainManager;
#endif

namespace BGSBtoDB { struct DBTraits; }

namespace BSResource {

template <>
struct FactoryRequestQueueSize<BGSBtoDB::DBTraits> {
    enum { Value = 512 };
};

template <>
struct FactoryReleaseSteps<BGSBtoDB::DBTraits> {
    enum { Value = 128 };
};

}  // namespace BSResource

class BGSDistantObjectBlock;
class BGSTerrainNode;
class BSCullingProcess;
class BSMultiBoundNode;
class BSStream;
class BSSubIndexTriShape;
class BSTArrayHeapAllocator;
class NiCamera;
class NiNode;
class NiTexture;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

namespace BGSBtoDB {

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(const BGSBtoDB::DBTraits::ArgsType & aRhs);
        ArgsType(BGSTerrainNode * apNode, short asCellX, short asCellY);
        ArgsType();
        ~ArgsType() {}
        const BGSBtoDB::DBTraits::ArgsType & operator=(const BGSBtoDB::DBTraits::ArgsType & aRhs);
        void WaitForTextures() const;
        BGSTerrainNode *QNode() const { return pNode; }
        int QCellX() const;
        int QCellY() const;
        NiTexture * QDiffuse() const;
        NiTexture * QNormal() const;
        NiTexture * QSpecular() const;
    private:
        BGSTerrainNode * pNode;  // 0x0
        int iCellX;  // 0x8
        int iCellY;  // 0xc
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;  // 0x10
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;  // 0x18
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Specular;  // 0x20
    };
    typedef BGSDistantObjectBlock * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, const char * apNameText, const BGSBtoDB::DBTraits::ArgsType & arArgs, BGSDistantObjectBlock *& arResult);
    static void Destroy(BGSDistantObjectBlock *& arpBlock);
    static bool IsReleasable(const BSResource::ID &, BGSDistantObjectBlock * const &);
};

}  // namespace BGSBtoDB

class BGSDistantObjectBlock {
public:
    BGSDistantObjectBlock(BGSTerrainNode * apNode, BSStream & arLoadedStream);
    ~BGSDistantObjectBlock();
    void Detach();
    BGSTerrainNode *GetOwningNode() const { return pNode; }
    BSSubIndexTriShape * GetMesh(const unsigned int & auiMesh) const;
    unsigned int GetMeshCount() const;
    NiNode *GetNode() const { return spNode; }
    BSMultiBoundNode * GetMBNode(const unsigned int & auiMesh) const;
    void Attach();
    bool GetDoneLoading() const;
    bool GetAttached() const { return bAttached; }
    void OnLoadFinished();
    static void UpdateMultiBoundVisibility(const NiCamera * apCamera, BSCullingProcess & aCullProc);
    void UpdateInstanceVisibility(bool abShowAll);
    void UpdateToggles();
    void UpdateLODFade(float afFade, bool abInvertedFadePattern);
    static void DisableBlockVisibility();
    static void EnableBlockVisibility();
    static void SetMapMode(const bool abSet);
    void Show();
    void Hide();
    static bool QBlocksAreLoaded();
    static unsigned int QTotalAttached();
    static unsigned int QTotalCreated();
private:
    static void UpdateInstanceBlockVisibility(void * apDistantObjectBlockAsVoid, bool abShow);
    void RemoveInstanceGroups();
    void Prepare();
    BGSTerrainNode * pNode;  // 0x0
    NiPointer<NiNode> spNode;  // 0x8
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;  // 0x10
    bool bDoneLoading;  // 0x28
    bool bAttached;  // 0x29
    bool bPrepared;  // 0x2a
#ifdef BETAVERSION
public:
    static bool DumpLoadedBlockInfo(BGSTerrainManager *apManager);
    static void CheckBlockDistances();
#endif
};
