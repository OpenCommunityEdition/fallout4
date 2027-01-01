#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace BGSBttDB { struct DBTraits; }

namespace BSResource {

template <>
struct FactoryRequestQueueSize<BGSBttDB::DBTraits> {
    enum { Value = 1024 };
};

template <>
struct FactoryReleaseSteps<BGSBttDB::DBTraits> {
    enum { Value = 128 };
};

}  // namespace BSResource

class BGSDistantTreeBlock;
class BGSTerrainNode;
class BSDistantTreeShaderProperty;
class BSMultiStreamInstanceTriShape;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAlphaProperty;
class NiBinaryStream;
class NiTexture;
class TESWorldSpace;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; }

namespace BGSBttDB {

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(const BGSBttDB::DBTraits::ArgsType & aRhs);
        ArgsType(BGSTerrainNode * apNode, unsigned int auiLevel);
        ArgsType();
        ~ArgsType() {}
        const BGSBttDB::DBTraits::ArgsType & operator=(const BGSBttDB::DBTraits::ArgsType & aRhs);
        BGSTerrainNode *QNode() const { return pNode; }
        unsigned int QLevel() const { return uiLevel; }
    private:
        BGSTerrainNode * pNode;  // 0x0
        unsigned int uiLevel;  // 0x8
    };
    typedef BGSDistantTreeBlock * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BGSBttDB::DBTraits::ArgsType &, BGSDistantTreeBlock *&);
    static void Destroy(BGSDistantTreeBlock *& arpChunk);
    static bool IsReleasable(const BSResource::ID &, BGSDistantTreeBlock * const &);
};

}  // namespace BGSBttDB

class BGSDistantTreeBlock {
public:
    struct StoredInstanceData {
        NiPoint3 Pos;  // 0x0
        float fRotZ;  // 0xc
        float fScale;  // 0x10
        unsigned int id;  // 0x14
        unsigned int uiGroup;  // 0x18
        bool bHidden;  // 0x1c
    };
    struct InstanceData {
        unsigned int id;  // 0x0
        unsigned short x;  // 0x4
        unsigned short y;  // 0x6
        unsigned short z;  // 0x8
        unsigned short fRotZ;  // 0xa
        unsigned short fScale;  // 0xc
        bool bHidden;  // 0xe
    };
    struct TreeType {
        unsigned int uiNumber;  // 0x0
        float fWidth;  // 0x4
        float fHeight;  // 0x8
        float u0;  // 0xc
        float v0;  // 0x10
        float u1;  // 0x14
        float v1;  // 0x18
        NiPointer<BSTriShape> spTreeModel;  // 0x20
    };
    struct TreeGroup {
        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;  // 0x0
        BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator> Instances;  // 0x8
        unsigned int uiNum;  // 0x20
        bool bShaderPropertyUpToDate;  // 0x24
        unsigned char ucTreeType;  // 0x25
    };
    bool QAttached() const { return bAttached; }
    BGSDistantTreeBlock(BGSTerrainNode * apNode, unsigned int auiLevel);
    ~BGSDistantTreeBlock();
    static unsigned int GetBlockCount();
    void SetOwningNode(BGSTerrainNode *);
    BGSTerrainNode *GetOwningNode() const { return pNode; }
    void AddTree(unsigned int uiType, const BGSDistantTreeBlock::InstanceData & apInstanceData);
    static void AddType(const BGSDistantTreeBlock::TreeType & aType);
    void ClearTrees();
    void OnLoadFinished();
    void Attach();
    void Detach();
    static void CompressInstance(const BGSDistantTreeBlock::StoredInstanceData & aSourceInstance, BGSDistantTreeBlock::InstanceData & aDestInstance);
    static void ExpandInstance(const BGSDistantTreeBlock::InstanceData & aSourceInstance, BGSDistantTreeBlock::StoredInstanceData & aDestInstance);
    void Read(NiBinaryStream & arInputFile);
    static void ReadTypes(NiBinaryStream & arInputFile);
    void HideTree(const unsigned int, bool);
    void ShowTree(const unsigned int);
    void UpdateShaderProperties();
    void UpdateTreeVisibility();
    void ShowAllTrees() { bAllVisible = true; }
    void CullTrees(const bool abCull);
    static void ClearTypes();
    static void DeallocateStaticData();
    static void AllocateStaticData(TESWorldSpace * apWorld);
    static bool QStaticDataLoaded();
private:
    static void AllocateStaticDataForTreeType(BGSDistantTreeBlock::TreeType & aType);
    void SetupInstanceVB(BGSDistantTreeBlock::TreeGroup & aGroup);
    BSDistantTreeShaderProperty * GetShaderPropertyByTreeFormID(const unsigned int);
    BGSDistantTreeBlock::TreeType &QTreeType(const unsigned char &aucType) {
        if (aucType >= TreeTypes.QSize())
            return TreeTypes[0];
        return TreeTypes[aucType];
    }
    static BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> TreeTypes;
    static NiPointer<NiAlphaProperty> spSharedAlpha;
    static unsigned int uiLevel;
    static NiPointer<NiTexture> spAtlasTexture;
    static bool bStaticDataLoaded;
    static const unsigned int uiVertsPerTree;
    static const unsigned int uiTrisPerTree;
    BSTArray<BGSDistantTreeBlock::TreeGroup *, BSTArrayHeapAllocator> TreeGroups;  // 0x0
    BSTHashMap<unsigned int, BGSDistantTreeBlock::InstanceData *, BSTDefaultScatterTable> InstanceMap;  // 0x18
    BSTHashMap<unsigned int, BGSDistantTreeBlock::TreeGroup *, BSTDefaultScatterTable> NextGroup;  // 0x48
    BGSTerrainNode * pNode;  // 0x78
    bool bDoneLoading;  // 0x80
    bool bAttached;  // 0x81
    bool bAllVisible;  // 0x82
};
