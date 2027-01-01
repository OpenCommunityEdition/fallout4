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
    template <class T>
    class TConstPtrAllocation {
    public:
        TConstPtrAllocation(const T * aPtr);
        TConstPtrAllocation();
        void Access(NiGeometryData::TConstPtrAccessor<T> &) const;
        operator bool() const;
        bool operator==(NiGeometryData::TConstPtrAllocation<T> & arAlloc) const;
        bool operator!=(NiGeometryData::TConstPtrAllocation<T> & arAlloc) const;
    protected:
        T * Ptr;
    };
    template <class T>
    class TPtrAllocation : public NiGeometryData::TConstPtrAllocation<T> {
    public:
        TPtrAllocation(T * aPtr);
        TPtrAllocation();
        void Access(NiGeometryData::TConstPtrAccessor<T> &) const;
        void Access(NiGeometryData::TPtrAccessor<T> &) const;
    };
    template <class T>
    class TPtrAccessor {
    public:
        TPtrAccessor(const NiGeometryData::TPtrAllocation<T> & rAlloc);
        TPtrAccessor();
        operator T *() const;
        T & operator[](int aiIndex);
    private:
        T * Ptr;
    };
    template <class T>
    class TConstPtrAccessor {
    public:
        TConstPtrAccessor(const NiGeometryData::TConstPtrAllocation<T> & rAlloc);
        TConstPtrAccessor();
        operator const T *() const;
        const T & operator[](int aiIndex);
    private:
        const T * Ptr;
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
    typedef NiGeometryData::TPtrAllocation<NiPoint3> ?$TPtrAllocation@VNiPoint3@@;
    typedef NiGeometryData::TPtrAllocation<NiPoint3> VertexAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint3> ?$TConstPtrAllocation@VNiPoint3@@;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint3> ConstVertexAllocation;
    typedef NiGeometryData::TPtrAllocation<NiPoint3> NormalAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint3> ConstNormalAllocation;
    typedef NiGeometryData::TPtrAllocation<NiColorA> ?$TPtrAllocation@VNiColorA@@;
    typedef NiGeometryData::TPtrAllocation<NiColorA> ColorAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiColorA> ?$TConstPtrAllocation@VNiColorA@@;
    typedef NiGeometryData::TConstPtrAllocation<NiColorA> ConstColorAllocation;
    typedef NiGeometryData::TPtrAllocation<NiPoint2> ?$TPtrAllocation@VNiPoint2@@;
    typedef NiGeometryData::TPtrAllocation<NiPoint2> TextureAllocation;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint2> ?$TConstPtrAllocation@VNiPoint2@@;
    typedef NiGeometryData::TConstPtrAllocation<NiPoint2> ConstTextureAllocation;
    typedef NiGeometryData::TPtrAllocation<unsigned short> ?$TPtrAllocation@G;
    typedef NiGeometryData::TPtrAllocation<unsigned short> IndexAllocation;
    typedef NiGeometryData::TConstPtrAllocation<unsigned short> ?$TConstPtrAllocation@G;
    typedef NiGeometryData::TConstPtrAllocation<unsigned short> ConstIndexAllocation;
    typedef NiGeometryData::TPtrAccessor<NiPoint3> ?$TPtrAccessor@VNiPoint3@@;
    typedef NiGeometryData::TPtrAccessor<NiPoint3> VertexAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint3> ?$TConstPtrAccessor@VNiPoint3@@;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint3> ConstVertexAccessor;
    typedef NiGeometryData::TPtrAccessor<NiPoint3> NormalAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint3> ConstNormalAccessor;
    typedef NiGeometryData::TPtrAccessor<NiColorA> ?$TPtrAccessor@VNiColorA@@;
    typedef NiGeometryData::TPtrAccessor<NiColorA> ColorAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiColorA> ?$TConstPtrAccessor@VNiColorA@@;
    typedef NiGeometryData::TConstPtrAccessor<NiColorA> ConstColorAccessor;
    typedef NiGeometryData::TPtrAccessor<NiPoint2> ?$TPtrAccessor@VNiPoint2@@;
    typedef NiGeometryData::TPtrAccessor<NiPoint2> TextureAccessor;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint2> ?$TConstPtrAccessor@VNiPoint2@@;
    typedef NiGeometryData::TConstPtrAccessor<NiPoint2> ConstTextureAccessor;
    typedef NiGeometryData::TPtrAccessor<unsigned short> ?$TPtrAccessor@G;
    typedef NiGeometryData::TPtrAccessor<unsigned short> IndexAccessor;
    typedef NiGeometryData::TConstPtrAccessor<unsigned short> ?$TConstPtrAccessor@G;
    typedef NiGeometryData::TConstPtrAccessor<unsigned short> ConstIndexAccessor;
    typedef unsigned char VertexMask;
    virtual void SetActiveVertexCount(unsigned short);
    virtual unsigned short GetActiveVertexCount() const;
    virtual NiTriStripsData * IsTriStripsData();
    virtual NiTriShapeData * IsTriShapeData();
    virtual void CalculateNormals() = 0;
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    virtual ~NiGeometryData();
    void CreateVertices(bool bInitialize);
    unsigned short GetVertexCount() const;
    const NiGeometryData::TConstPtrAllocation<NiPoint3> & GetVertices() const;
    const NiGeometryData::TPtrAllocation<NiPoint3> & GetVertices();
    bool HasVertices() const;
    void CreateNormals(bool bInitialize);
    const NiGeometryData::TConstPtrAllocation<NiPoint3> & GetNormals() const;
    const NiGeometryData::TPtrAllocation<NiPoint3> & GetNormals();
    bool HasNormals() const;
    NiGeometryData::DataFlags GetNormalBinormalTangentMethod() const;
    void StoreNormalBinormalTangent(NiGeometryData::DataFlags eNBTMethod);
    void SetBound(const NiBound &);
    const NiBound & GetBound() const;
    NiBound & GetBound();
    void ClearNormals();
    void ClearColors();
    void CreateColors(bool bInitialize);
    const NiGeometryData::TConstPtrAllocation<NiColorA> & GetColors() const;
    const NiGeometryData::TPtrAllocation<NiColorA> & GetColors();
    bool HasColors() const;
    void CreateTextures(bool bInitialize, unsigned short usSets);
    unsigned short GetTextureSets() const;
    const NiGeometryData::TConstPtrAllocation<NiPoint2> & GetTextures() const;
    const NiGeometryData::TPtrAllocation<NiPoint2> & GetTextures();
    bool HasTextures() const;
    const NiGeometryData::TConstPtrAllocation<NiPoint2> & GetTextureSet(unsigned short) const;
    const NiGeometryData::TPtrAllocation<NiPoint2> & GetTextureSet(unsigned short);
    void AppendTextureSet(NiPoint2 * pkSet);
    void Replace(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod);
    NiGeometryData::Consistency GetConsistency() const;
    void SetConsistency(NiGeometryData::Consistency eConsistency);
    void ForceConsistency(NiGeometryData::Consistency);
    void MarkAsChanged(unsigned short usFlags);
    unsigned int GetKeepFlags() const;
    void SetKeepFlags(unsigned int);
    bool QIgnoreKeepFlags() const;
    void SetIgnoreKeepFlags(bool);
    unsigned int GetCompressFlags() const;
    void SetCompressFlags(unsigned int);
    NiAdditionalGeometryData * GetAdditionalGeometryData() const;
    void SetAdditionalGeometryData(NiAdditionalGeometryData * pkAddData);
    unsigned short GetRevisionID() const;
    void ClearRevisionID();
    unsigned short GetDirtyFlags();
    unsigned short GetDataFlags();
    unsigned int GetMaterialCRC();
    unsigned short GetUniqueID() const;
    void SetData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod);
    void ReplaceData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod);
    void IndexSort(unsigned short *& pusIndex0, unsigned short *& pusIndex1, unsigned char mask) const;
    int VertexCompare(unsigned short v0, unsigned short v1, const NiPoint3 * apVertices, const NiPoint3 * apNormals, const NiColorA * apColors, const NiPoint2 * apTextures) const;
    static unsigned int GetDataAlignment();
    NiGeometryData::TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount) const;
    static NiGeometryData::TPtrAllocation<NiPoint3> AllocateVertices(unsigned int, unsigned int, bool);
    NiGeometryData::TPtrAllocation<NiPoint3> AllocateNormals(unsigned int auiCount) const;
    static NiGeometryData::TPtrAllocation<NiPoint3> AllocateNormals(unsigned int, unsigned int, bool);
    NiGeometryData::TPtrAllocation<NiColorA> AllocateColors(unsigned int auiCount) const;
    static NiGeometryData::TPtrAllocation<NiColorA> AllocateColors(unsigned int, unsigned int, bool);
    NiGeometryData::TPtrAllocation<NiPoint2> AllocateTextures(unsigned int auiCount) const;
    static NiGeometryData::TPtrAllocation<NiPoint2> AllocateTextures(unsigned int, unsigned int, bool);
    static void DeallocateVertices(NiGeometryData::TPtrAllocation<NiPoint3> & arData);
    static void DeallocateNormals(NiGeometryData::TPtrAllocation<NiPoint3> & arData);
    static void DeallocateColors(NiGeometryData::TPtrAllocation<NiColorA> & arData);
    static void DeallocateTextures(NiGeometryData::TPtrAllocation<NiPoint2> & arData);
protected:
    NiGeometryData();
    NiGeometryData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod);
    void IndexQSort(unsigned short * pusIndex, int l, int r, const NiPoint3 * apVertices, const NiPoint3 * apNormals, const NiColorA * apColors, const NiPoint2 * apTextures) const;
    int ChoosePivot(unsigned short * pusIndex, int l, int r, const NiPoint3 * apVertices, const NiPoint3 * apNormals, const NiColorA * apColors, const NiPoint2 * apTextures) const;
    void SetNumTextureSets(unsigned short usNumTextureSets);
    void SetNormalBinormalTangentMethod(NiGeometryData::DataFlags eNBTMethod);
public:
    static const NiRTTI ms_RTTI;
    static const unsigned int uiDefaultAlignmentC;
protected:
    static unsigned short ms_usNextID;
    unsigned short m_usVertices;  // 0x10
    unsigned short m_usID;  // 0x12
    unsigned short m_usDirtyFlags;  // 0x14
    unsigned short m_usDataFlags;  // 0x16
    NiBound m_kBound;  // 0x20
    NiGeometryData::TPtrAllocation<NiPoint3> VertexA;  // 0x30
    NiGeometryData::TPtrAllocation<NiPoint3> NormalA;  // 0x38
    NiGeometryData::TPtrAllocation<NiColorA> ColorA;  // 0x40
    NiGeometryData::TPtrAllocation<NiPoint2> TextureA;  // 0x48
    BSReadWriteLock VBLock;  // 0x50
    unsigned int m_uiMaterialCRC;  // 0x58
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;  // 0x60
    unsigned char m_ucKeepFlags;  // 0x68
    unsigned char m_ucCompressFlags;  // 0x69
    bool m_bSaveVertexData;  // 0x6a
    bool m_bIgnoreKeepFlags;  // 0x6b
};
