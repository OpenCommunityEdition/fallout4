#pragma once
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

class BSNodeReferences;
class NiBinaryStream;
class NiObject;
class NiObjectNET;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T> class NiTStringPointerMap;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;
namespace BSStreamObjectRefMap { template <class T, class U> struct KVSPol; template <class T, class U> struct MPol; }

namespace BSStreamObjectRefMap {

template <class T, class U>
struct MPol : public BSTScatterTable<T, U, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, DEPENDENT> {
    // TODO MPol: DEPENDENT MPol(DEPENDENT)
    // TODO MPol: DEPENDENT MPol()
};

template <class T, class U>
struct KVSPol {
    typedef const T & KeyArgType;
    typedef T KeyRetType;
    typedef U ValueArgType;
    typedef U ValueRetType;
    // TODO KVSPol: DEPENDENT KVSPol(const BSStreamObjectRefMap::KVSPol<T, U> &)
    // TODO KVSPol: DEPENDENT KVSPol(const T &, U)
    // TODO ~KVSPol: DEPENDENT ~KVSPol()
    T QKey() const;
    U QValue() const;
    // TODO SetValue: DEPENDENT SetValue(U)
    // TODO Set: DEPENDENT Set(const BSStreamObjectRefMap::KVSPol<T, U> &)
    // TODO Set: DEPENDENT Set(const T &, U)
private:
    T Key;
    U Value;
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
    BSStream();
    virtual ~BSStream();
    void CreateObjectRefMap(unsigned int);
    void KillObjectRefMap();
    void ClearObjectRefMap();
    void AddObjectRef(NiObjectNET *, unsigned int);
    void RemoveObjectRef(NiObjectNET *, unsigned int);
    void ObjectRefRec(NiObjectNET * apObject, unsigned int aiLevels);
    NiObjectNET * GetObjectReference(const char * apString);
    void FreeAllObjects();
    virtual bool Load(NiBinaryStream * apFileName);
    virtual bool Load(char * apFileName, unsigned __int64 apStream);
    virtual bool Load(const char * apFileName);
    bool Load(const char * apFileName, NiBinaryStream * apStream);
    virtual bool Save(NiBinaryStream * apFileName);
    virtual bool Save(char *& apcBuffer, unsigned __int64 & auiBufferSize);
    virtual bool Save(const char * apFileName);
    virtual bool RegisterSaveObject(NiObject * apObject);
    const char * GetFileName() const;
    static const NiTStringPointerMap<NiObject * (*)()> * GetCreateMap();
    static void RegisterLoadersINI(const char * apINIFilePath);
    static NiObject * (*GetCreatorFunction(const char * apObjectName))();
    static void InitLoaders();
protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
    void LoadShaderTextures(char * apcName);
    static void GetModifiedTextureFilename(char * apDstFileName, const char * apSrcFileName, const char * apPostfix);
    BSTHashMap<const char *, NiObjectNET *, BSStreamObjectRefMap::MPol> * pObjectRefMap;  // 0x6f8
    NiPointer<BSNodeReferences> spNodeReferences;  // 0x700
};
