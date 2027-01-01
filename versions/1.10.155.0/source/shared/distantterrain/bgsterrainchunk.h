#pragma once
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace BGSBtrDB { struct DBTraits; }

namespace BSResource {

template <>
struct FactoryRequestQueueSize<BGSBtrDB::DBTraits> {
    enum { Value = 512 };
};

template <>
struct FactoryReleaseSteps<BGSBtrDB::DBTraits> {
    enum { Value = 128 };
};

}  // namespace BSResource

class BGSTerrainChunk;
class BGSTerrainManager;
class BGSTerrainNode;
class BSCullingProcess;
class BSGeometry;
class BSLightingShaderProperty;
class BSMultiBoundNode;
class BSStream;
class NiCamera;
class NiTexture;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

namespace BGSBtrDB {

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(const BGSBtrDB::DBTraits::ArgsType & aRhs);
        ArgsType(BGSTerrainNode * apNode, int aiLevel, short asCellX, short asCellY);
        ArgsType();
        ~ArgsType() {}
        const BGSBtrDB::DBTraits::ArgsType & operator=(const BGSBtrDB::DBTraits::ArgsType & aRhs);
        void WaitForTextures() const;
        BGSTerrainNode *QNode() const { return pNode; }
        int QCellX() const { return iCellX; }
        int QCellY() const { return iCellY; }
    private:
        BGSTerrainNode * pNode;  // 0x0
        int iCellX;  // 0x8
        int iCellY;  // 0xc
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;  // 0x10
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;  // 0x18
    };
    typedef BGSTerrainChunk * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, const char * apNameText, const BGSBtrDB::DBTraits::ArgsType & arArgs, BGSTerrainChunk *& arResult);
    static void Destroy(BGSTerrainChunk *& arpChunk);
    static bool IsReleasable(const BSResource::ID &, BGSTerrainChunk * const &);
};

}  // namespace BGSBtrDB

class BGSTerrainChunk {
public:
    enum ChunkTextureType {
        CHUNK_TEXTURE_DIFFUSE,
        CHUNK_TEXTURE_NORMAL,
    };
    BGSTerrainChunk(BGSTerrainNode * apNode, BSStream & arLoadedStream, int aiCellX, int aiCellY);
    ~BGSTerrainChunk();
    BSLightingShaderProperty * GetShadeProperty();
    BGSTerrainNode *GetOwningNode() { return pNode; }
    BSGeometry *GetMesh() { return spLandMesh; }
    BSMultiBoundNode *GetNode() { return spNode; }
    BSMultiBoundNode *GetWaterNode() { return spWaterNode; }
    bool GetDoneLoading();
    bool GetAttached() { return bAttached; }
    void Attach();
    bool QWaterAttached() { return bWaterAttached; }
    void SetWaterAttached(const bool bAttached) { bWaterAttached = bAttached; }
    void OnLoadFinished();
    void Detach();
    NiTexture * GetTexture(const BGSTerrainChunk::ChunkTextureType aTexType);
    static void UpdateMultiBoundVisibility(const NiCamera * apCamera, BSCullingProcess & aCullProc);
    static void AttachWater(const bool abAttach);
    static void SetMapMode(const bool abSet);
    static unsigned int GetCurrentChunkCount() { return iChunkCount; }
    static unsigned int GetManagerChunkCount(BGSTerrainManager * apManager);
    bool QHidden() { return !spLandMesh || spLandMesh->GetAppCulled(); }
    void Hide();
    void Show();
    static bool QChunksAreLoaded();
    static void AllocateStaticData();
    static void DeallocateStaticData(const bool abShutdown);
    static NiTexture * QNoiseTexture();
    static NiTexture * QDetailNormalTexture();
private:
    void Prepare();
    static unsigned int iChunkCount;
    BGSTerrainNode * pNode;  // 0x0
    NiPointer<BSGeometry> spLandMesh;  // 0x8
    NiPointer<BSMultiBoundNode> spWaterNode;  // 0x10
    NiPointer<BSMultiBoundNode> spNode;  // 0x18
    bool bDoneLoading;  // 0x20
    bool bAttached;  // 0x21
    bool bWaterAttached;  // 0x22
    bool bPrepared;  // 0x23
};
