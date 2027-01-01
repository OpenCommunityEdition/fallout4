#pragma once
#include "bsmain/bsmodeldb.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include <functional>
#include "bscore/bstarray.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/tesforms/objects/tesobject.h"

class BSCloningProcess;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class QueuedFile;
class TESFile;
class TESObjectREFR;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSSimpleList;
template <class T> class BSTScrapSet;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap {
public:
    class RootFacade : public BSFadeNode {
    public:
        class HandleArray : public BSIntrusiveRefCounted {
        public:
            HandleArray(unsigned int auiHandleCount);
            ~HandleArray();
            void AddHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&aHandle);
        private:
            BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> >, BSTArrayHeapAllocator> HandleA;
        };
        typedef BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray, BSTSmartPointerIntrusiveRefCount> HandleArraySmartPtr;
        virtual const NiRTTI *GetRTTI() const;
        RootFacade();
        RootFacade(unsigned int auiHandleCount);
        virtual ~RootFacade();
        void AddHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&aHandle);
        virtual NiObject *CreateClone(NiCloningProcess &arCloning);
        void CopyMembers(BGSStaticCollection::RootFacade *apDest, NiCloningProcess &arCloning);
        void SetRootHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&amHandle);
        static const NiRTTI ms_RTTI;
    private:
        BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray, BSTSmartPointerIntrusiveRefCount> spHandleA;
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > RootHandle;
    };
    struct REF_COL_DATA {
        REF_COL_DATA(int aiValue) : Location(NiPoint3::ZERO), Angle(NiPoint3::ZERO), fScale(-1.0f) {}
        REF_COL_DATA() : Location(NiPoint3::ZERO), Angle(NiPoint3::ZERO), fScale(-1.0f) {}
        bool operator==(const BGSStaticCollection::REF_COL_DATA &data) const { return memcmp(this, &data, 28) == 0; }
        bool operator!=(const BGSStaticCollection::REF_COL_DATA &data) const { return memcmp(this, &data, 28) != 0; }
        NiPoint3 Location;
        NiPoint3 Angle;
        float fScale;
    };
    typedef BSSimpleList<BGSStaticCollection::REF_COL_DATA> CollectionDataList;
    typedef BSTHashMap<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable> CollectionDataMap;
    BGSStaticCollection();
    virtual ~BGSStaticCollection();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    void ClearDataMap(bool abRemoveFormUsers);
    void AddRefToDataMap(TESObjectREFR *apRef, const NiPoint3 &aPivot);
    void RemoveObjectFromDataMap(TESBoundObject *apObject);
    int CheckRefDataForLOD();
    void CreateModelFromData();
    void FragmentCollectionRef(TESObjectREFR *, BSTScrapSet<TESObjectREFR *> *);
    void ForEach(std::function<void __cdecl(TESBoundObject *,BGSStaticCollection::REF_COL_DATA const &)> aFunc);
    void QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void CreateClone(NiPointer<NiAVObject> &arOutObject, BSCloningProcess &aProcess, bool abMergeShapes, bool abLOD);
protected:
    void GenerateNIFID(BSResource::ID &arOutID, bool abMerged) const;
    bool GetOrCreateBaseModel(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &aHandle, bool abMergeShapes, bool abLOD) const;
    BSFadeNode *Build3D(bool abLOD, bool abMergeShapes) const;
    void BuildCreatedNIFName(char *apFilename, unsigned int aiMaxSize);
    BSTHashMap<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable> *pDataMap;
};
