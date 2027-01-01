#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsreference.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

class NiBinaryStream;
class NiObject;
class NiObjectNET;

// Policies for the map from names to objects: the map does not own the names, and compares only their pointers.
namespace BSStreamObjectRefMap {

template <class T, class U>
struct KVSPol {
    typedef const T &KeyArgType;
    typedef T KeyRetType;
    typedef U ValueArgType;
    typedef U ValueRetType;

    KVSPol(const KVSPol<T, U> &arRhs) : Key(arRhs.Key), Value(arRhs.Value) {}
    KVSPol(const T &arKey, U aValue) : Key(arKey), Value(aValue) {}
    ~KVSPol() {}

    T QKey() const { return Key; }
    U QValue() const { return Value; }
    void SetValue(U aValue) { Value = aValue; }

    void Set(const KVSPol<T, U> &arRhs) {
        Key = arRhs.Key;
        Value = arRhs.Value;
    }
    void Set(const T &arKey, U aValue) {
        Key = arKey;
        Value = aValue;
    }

private:
    T Key;
    U Value;
};

template <class T, class U>
struct MPol : public BSTScatterTable<T, U, KVSPol, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {
    typedef BSTScatterTable<T, U, KVSPol, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8> BaseType;

    MPol() {}
    MPol(unsigned int auiSize) : BaseType(auiSize) {}
};

}  // namespace BSStreamObjectRefMap

class BSStream : public NiStream {
public:
    enum OBJECT_REF_LEVELS {
        ORL_BASIC,
        ORL_CHILDREN,
        ORL_CHILDNODES = 3,
        ORL_PROPERTIES,
        ORL_EFFECTS = 8,
        ORL_TEXTURES = 16,
        ORL_LEVELMASK = 31,
        ORL_ALL = 31,
    };
    enum OBJECTREFFLAGS {
        ORF_ADDING = 128,
    };
    BSStream() { pObjectRefMap = 0; }
    virtual ~BSStream() { KillObjectRefMap(); }

    void CreateObjectRefMap(unsigned int);

    void KillObjectRefMap() {
        if (pObjectRefMap)
            delete pObjectRefMap;
        pObjectRefMap = 0;
    }

    void ClearObjectRefMap();
    void AddObjectRef(NiObjectNET *, unsigned int);
    void RemoveObjectRef(NiObjectNET *, unsigned int);
    void ObjectRefRec(NiObjectNET *apObject, unsigned int aiLevels);

    NiObjectNET *GetObjectReference(const char *apString) {
        NiObjectNET *pobject = 0;
        if (pObjectRefMap && apString)
            pObjectRefMap->GetAt(apString, pobject);
        return pobject;
    }

    void FreeAllObjects();
    virtual bool Load(NiBinaryStream *apFileName);
    virtual bool Load(char *apFileName, unsigned __int64 apStream);
    virtual bool Load(const char *apFileName);
    bool Load(const char *apFileName, NiBinaryStream *apStream);
    virtual bool Save(NiBinaryStream *apFileName);
    virtual bool Save(char *&apcBuffer, unsigned __int64 &auiBufferSize);
    virtual bool Save(const char *apFileName);
    virtual bool RegisterSaveObject(NiObject *apObject);
    const char *GetFileName() const;
    static const NiTStringPointerMap<NiObject *(*)()> *GetCreateMap();
    static void RegisterLoadersINI(const char *apINIFilePath);
    static NiObject *(*GetCreatorFunction(const char *apObjectName))();
    static void InitLoaders();
protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
    void LoadShaderTextures(char *apcName);
    static void GetModifiedTextureFilename(char *apDstFileName, const char *apSrcFileName, const char *apPostfix);
    BSTHashMap<const char *, NiObjectNET *, BSStreamObjectRefMap::MPol> *pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};
