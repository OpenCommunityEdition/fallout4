#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegendb.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\facegen\\BSFaceGenModel.h"

class BSFaceGenModel;
class BSFaceGenModelMeshData;
class BSFaceGenMorphData;
class BSFixedString;
class BSTriShape;
class NiNode;
class NiRTTI;
class TESModelTri;
struct FffTriFileDataS;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits; }}
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSSkin { class Instance; }

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted {
public:
    const BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> &GetTri() const {
        BSASSERT(78, hTri != nullptr, "hTri != nullptr");
        return hTri->QData();
    }
    BSFaceGenMorphData *QMorphData() const {
        if (hTri && hTri->QData())
            return hTri->QData()->QMorphData();
        return 0;
    }
    const FffTriFileDataS &QTriData() const { return hTri->QData()->QData(); }
private:
    BSFaceGenModelMeshData(const BSFaceGenModelMeshData &);
public:
    BSFaceGenModelMeshData();
    ~BSFaceGenModelMeshData();
private:
    const BSFaceGenModelMeshData & operator=(const BSFaceGenModelMeshData &);
public:
    NiPointer<NiNode> spModelRoot;  // 0x8
    NiPointer<BSTriShape> spModel;  // 0x10
    BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > hTri;  // 0x18
    NiPointer<BSFaceGenMorphData> spCharGenMorphs;  // 0x20
};

class BSFaceGenModel : public NiRefObject {
public:
    class Protector {
        Protector(const BSFaceGenModel::Protector & aLock);
        Protector();
    public:
        Protector(BSNonReentrantSpinLock &aLock) : Lock(aLock), bLocked(aLock.TryLock()) {}
        ~Protector() {
            if (bLocked)
                Lock.Unlock();
        }
        operator bool() const { return bLocked; }
    private:
        const BSFaceGenModel::Protector & operator=(const BSFaceGenModel::Protector &);
        BSNonReentrantSpinLock & Lock;  // 0x0
        bool bLocked;  // 0x8
    };
    BSFaceGenModel(const BSFaceGenModel & aRhs);
    BSFaceGenModel();
    virtual ~BSFaceGenModel();
    const BSFaceGenModel & operator=(const BSFaceGenModel & aRhs);
    bool GetSkinInstance(NiPointer<BSSkin::Instance> & arspResult) const;
    bool GetMorph(NiPointer<BSFaceGenMorphData> & arspResult) const;
    bool LoadModel(const char * apNIFFilename, const char * apTRIFilename, bool abHair, bool abHasWrinkleData, const char * apWrinkleMapPath);
    bool CreateNewMesh(NiPointer<BSTriShape> & aspReturnMesh);
    bool ApplyMorphToNewMesh(const BSFixedString & arMorphName, TESModelTri * apMorphs, NiPointer<BSTriShape> & aspReturnMesh, float afAmount);
    bool ApplyMorphToExistingMesh(const BSFixedString & arMorphName, TESModelTri * apMorphs, NiPointer<BSTriShape> & aspReturnMesh, float afAmount, bool abApplyToBase);
    void UnloadMeshData();
    const BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> &GetModelMeshData() { return spMeshData; }
    void SetModelMeshData(BSFaceGenModelMeshData *apMeshData) { spMeshData = apMeshData; }
private:
    bool LoadModelMesh(const char * apNIFFilename, const char * apTRIFilename, bool abHair, bool abHasWrinkleData, const char * apWrinkleMapPath);
protected:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;  // 0x10
    BSNonReentrantSpinLock MeshProtect;  // 0x18
};

class BSFaceGenModelExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BSFaceGenModelExtraData(BSFaceGenModel * apModel);
    const NiPointer<BSFaceGenModel> &GetModel() { return spModel; }
    void SetBoneName(unsigned int auiBone, const BSFixedString & arBoneName);
    const BSFixedString & GetBoneName(unsigned int auiBone);
    static const BSFixedString &Tag() { return sTag; }
    static void InitSDM();
    static void KillSDM();
    static const NiRTTI ms_RTTI;
    static BSFixedString sTag;
protected:
    NiPointer<BSFaceGenModel> spModel;  // 0x18
    BSFixedString sBoneNames[128];  // 0x20
};
