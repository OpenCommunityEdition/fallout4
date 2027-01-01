#pragma once
#include "bscore/bsreadwritelock.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAdditionalGeometryData;
class NiColorA;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriShapeData;
class NiTriStripsData;

class NiGeometryData : public NiObject {
public:
    template <class T> class TConstPtrAccessor;
    template <class T> class TPtrAccessor;

    template <class T>
    class TConstPtrAllocation {
    public:
        TConstPtrAllocation(const T *aPtr) : Ptr(const_cast<T *>(aPtr)) {}
        TConstPtrAllocation() : Ptr(0) {}
        void Access(TConstPtrAccessor<T> &arAccessor) const { arAccessor.Ptr = Ptr; }
        operator bool() const { return Ptr != 0; }
        bool operator==(TConstPtrAllocation<T> &arAlloc) const { return Ptr == arAlloc.Ptr; }
        bool operator!=(TConstPtrAllocation<T> &arAlloc) const { return Ptr != arAlloc.Ptr; }

    protected:
        template <class U> friend class TConstPtrAccessor;
        template <class U> friend class TPtrAccessor;
        T *Ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T> {
    public:
        TPtrAllocation(T *aPtr) : TConstPtrAllocation<T>(aPtr) {}
        TPtrAllocation() {}
        void Access(TConstPtrAccessor<T> &arAccessor) const { arAccessor.Ptr = this->Ptr; }
        void Access(TPtrAccessor<T> &arAccessor) const { arAccessor.Ptr = this->Ptr; }
    };

    template <class T>
    class TPtrAccessor {
    public:
        TPtrAccessor(const TPtrAllocation<T> &rAlloc) : Ptr(rAlloc.Ptr) {}
        TPtrAccessor() : Ptr(0) {}
        operator T *() const { return Ptr; }
        T &operator[](int aiIndex) { return Ptr[aiIndex]; }

    private:
        friend class TPtrAllocation<T>;
        T *Ptr;
    };

    template <class T>
    class TConstPtrAccessor {
    public:
        TConstPtrAccessor(const TConstPtrAllocation<T> &rAlloc) : Ptr(rAlloc.Ptr) {}
        TConstPtrAccessor() : Ptr(0) {}
        operator const T *() const { return Ptr; }
        const T &operator[](int aiIndex) { return Ptr[aiIndex]; }

    private:
        friend class TConstPtrAllocation<T>;
        friend class TPtrAllocation<T>;
        const T *Ptr;
    };

    enum DataFlags {
        NBT_METHOD_NONE,
        NBT_METHOD_NDL = 0x1000,
        NBT_METHOD_DEPRECATED = 0x2000,
        NBT_METHOD_ATI = 0x3000,
        NBT_METHOD_MASK = 0xf000,
        TEXTURE_SET_MASK = 1,
    };

    enum Consistency {
        MUTABLE,
        STATIC = 0x4000,
        CONSISTENCY_MASK = 0x7000,
    };

    typedef TPtrAllocation<NiPoint3> VertexAllocation;
    typedef TConstPtrAllocation<NiPoint3> ConstVertexAllocation;
    typedef TPtrAllocation<NiPoint3> NormalAllocation;
    typedef TConstPtrAllocation<NiPoint3> ConstNormalAllocation;
    typedef TPtrAllocation<NiColorA> ColorAllocation;
    typedef TConstPtrAllocation<NiColorA> ConstColorAllocation;
    typedef TPtrAllocation<NiPoint2> TextureAllocation;
    typedef TConstPtrAllocation<NiPoint2> ConstTextureAllocation;
    typedef TPtrAllocation<unsigned short> IndexAllocation;
    typedef TConstPtrAllocation<unsigned short> ConstIndexAllocation;
    typedef TPtrAccessor<NiPoint3> VertexAccessor;
    typedef TConstPtrAccessor<NiPoint3> ConstVertexAccessor;
    typedef TPtrAccessor<NiPoint3> NormalAccessor;
    typedef TConstPtrAccessor<NiPoint3> ConstNormalAccessor;
    typedef TPtrAccessor<NiColorA> ColorAccessor;
    typedef TConstPtrAccessor<NiColorA> ConstColorAccessor;
    typedef TPtrAccessor<NiPoint2> TextureAccessor;
    typedef TConstPtrAccessor<NiPoint2> ConstTextureAccessor;
    typedef TPtrAccessor<unsigned short> IndexAccessor;
    typedef TConstPtrAccessor<unsigned short> ConstIndexAccessor;
    typedef unsigned char VertexMask;
    virtual void SetActiveVertexCount(unsigned short);
    virtual unsigned short GetActiveVertexCount() const;
    virtual NiTriStripsData *IsTriStripsData() { return 0; }
    virtual NiTriShapeData *IsTriShapeData() { return 0; }
    virtual void CalculateNormals() = 0;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiGeometryData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void CreateVertices(bool bInitialize);
    unsigned short GetVertexCount() const;
    const TConstPtrAllocation<NiPoint3> &GetVertices() const { return VertexA; }
    const TPtrAllocation<NiPoint3> &GetVertices() { return VertexA; }
    bool HasVertices() const { return VertexA; }
    void CreateNormals(bool bInitialize);
    const TConstPtrAllocation<NiPoint3> &GetNormals() const { return NormalA; }
    const TPtrAllocation<NiPoint3> &GetNormals() { return NormalA; }
    bool HasNormals() const { return NormalA; }
    DataFlags GetNormalBinormalTangentMethod() const;
    void StoreNormalBinormalTangent(DataFlags eNBTMethod);
    void SetBound(const NiBound &);
    const NiBound &GetBound() const;
    NiBound &GetBound();
    void ClearNormals();
    void ClearColors();
    void CreateColors(bool bInitialize);
    const TConstPtrAllocation<NiColorA> &GetColors() const { return ColorA; }
    const TPtrAllocation<NiColorA> &GetColors() { return ColorA; }
    bool HasColors() const { return ColorA; }
    void CreateTextures(bool bInitialize, unsigned short usSets);
    unsigned short GetTextureSets() const;
    const TConstPtrAllocation<NiPoint2> &GetTextures() const { return TextureA; }
    const TPtrAllocation<NiPoint2> &GetTextures() { return TextureA; }
    bool HasTextures() const { return TextureA; }
    const TConstPtrAllocation<NiPoint2> &GetTextureSet(unsigned short) const;
    const TPtrAllocation<NiPoint2> &GetTextureSet(unsigned short);
    void AppendTextureSet(NiPoint2 *pkSet);
    void Replace(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod);
    Consistency GetConsistency() const;
    void SetConsistency(Consistency eConsistency);
    void ForceConsistency(Consistency);
    void MarkAsChanged(unsigned short usFlags);
    unsigned int GetKeepFlags() const;
    void SetKeepFlags(unsigned int);
    bool QIgnoreKeepFlags() const;
    void SetIgnoreKeepFlags(bool);
    unsigned int GetCompressFlags() const;
    void SetCompressFlags(unsigned int);
    NiAdditionalGeometryData *GetAdditionalGeometryData() const;
    void SetAdditionalGeometryData(NiAdditionalGeometryData *pkAddData);
    unsigned short GetRevisionID() const;
    void ClearRevisionID();
    unsigned short GetDirtyFlags();
    unsigned short GetDataFlags();
    unsigned int GetMaterialCRC() { return m_uiMaterialCRC; }
    unsigned short GetUniqueID() const;
    void SetData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod);
    void ReplaceData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod);
    void IndexSort(unsigned short *&pusIndex0, unsigned short *&pusIndex1, unsigned char mask) const;
    int VertexCompare(unsigned short v0, unsigned short v1, const NiPoint3 *apVertices, const NiPoint3 *apNormals, const NiColorA *apColors, const NiPoint2 *apTextures) const;
    static unsigned int GetDataAlignment() { return uiDefaultAlignmentC; }
    TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount) const { return AllocateVertices(auiCount, 16, true); }
    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount, unsigned int auiAlignment, bool abAlignmentRequired);
    TPtrAllocation<NiPoint3> AllocateNormals(unsigned int auiCount) const { return AllocateNormals(auiCount, GetDataAlignment(), true); }
    static TPtrAllocation<NiPoint3> AllocateNormals(unsigned int auiCount, unsigned int auiAlignment, bool abAlignmentRequired);
    TPtrAllocation<NiColorA> AllocateColors(unsigned int auiCount) const { return AllocateColors(auiCount, GetDataAlignment(), true); }
    static TPtrAllocation<NiColorA> AllocateColors(unsigned int auiCount, unsigned int auiAlignment, bool abAlignmentRequired);
    TPtrAllocation<NiPoint2> AllocateTextures(unsigned int auiCount) const { return AllocateTextures(auiCount, GetDataAlignment(), true); }
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned int auiCount, unsigned int auiAlignment, bool abAlignmentRequired);
    static void DeallocateVertices(TPtrAllocation<NiPoint3> &arData);
    static void DeallocateNormals(TPtrAllocation<NiPoint3> &arData);
    static void DeallocateColors(TPtrAllocation<NiColorA> &arData);
    static void DeallocateTextures(TPtrAllocation<NiPoint2> &arData);
protected:
    NiGeometryData();
    NiGeometryData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod);
    void IndexQSort(unsigned short *pusIndex, int l, int r, const NiPoint3 *apVertices, const NiPoint3 *apNormals, const NiColorA *apColors, const NiPoint2 *apTextures) const;
    int ChoosePivot(unsigned short *pusIndex, int l, int r, const NiPoint3 *apVertices, const NiPoint3 *apNormals, const NiColorA *apColors, const NiPoint2 *apTextures) const;
    void SetNumTextureSets(unsigned short usNumTextureSets);
    void SetNormalBinormalTangentMethod(DataFlags eNBTMethod);
public:
    static const NiRTTI ms_RTTI;
    static const unsigned int uiDefaultAlignmentC = 4;
protected:
    static unsigned short ms_usNextID;
    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<NiColorA> ColorA;
    TPtrAllocation<NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

#include "gamebryo/corelibs/nimain/nigeometrydata.inl"
