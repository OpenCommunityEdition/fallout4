#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x14128bf50
// Inventory3DManager::RotateModel   inventory3dmanager.cpp:1040
namespace f4m_14128bf60 {
extern const __m128 DirectX_g_XMMask3,DirectX_g_XMMaskW;

inline __m128 ComposeMatrixColumn(const __m128& a,const __m128& b,const __m128& c,const __m128& column)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(column,column,0),a),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0x55),b)),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0xaa),c));
}
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float a,float b,float c) : x(a),y(b),z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x;y=p.y;z=p.z;return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator-() const { return NiPoint3(-x,-y,-z); }
    NiPoint3& operator+=(const NiPoint3& p) { x+=p.x;y+=p.y;z+=p.z;return *this; }
    float x,y,z;
};
extern const NiPoint3 NiPoint3_ZERO;
class NiPoint2 { public: NiPoint2(const NiPoint2& p) : x(p.x),y(p.y) {} float x,y; };
// Sixteen-byte ABI alignment is required by the native transform helpers' aligned accesses.
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x,y,z,w; };
    union { NiPoint4Struct v;float m_pt[4]; };
    const __m128& GetSIMD() const { return *reinterpret_cast<const __m128*>(m_pt); }
    void SetSIMD(const __m128& value) { _mm_store_ps(m_pt,value); }
    NiPoint4() {}
    NiPoint4& operator=(const NiPoint4& p)
    { Set(p.v.x,p.v.y,p.v.z,p.v.w);return *this; }
    void Set(float x,float y,float z,float w) { v.x=x;v.y=y;v.z=z;v.w=w; }
};
class NiMatrix3
{
public:
    void FromEulerAnglesZYX(float,float,float);
    __m128 TransformSIMDVector(const __m128& value) const
    {
        return _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x00),m_pEntry[0].GetSIMD()),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x55),m_pEntry[1].GetSIMD())),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0xaa),m_pEntry[2].GetSIMD()));
    }
    NiPoint4 m_pEntry[3];
};
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    void MakeIdentity();
    const __m128& GetTranslateScale() const
    { return reinterpret_cast<const NiPoint4*>(&m_Translate)->GetSIMD(); }
    void SetTranslateScale(const __m128& value)
    { reinterpret_cast<NiPoint4*>(&m_Translate)->SetSIMD(value); }
    // Reconstructed genuine transform composition; no forced inlining or register controls.
    NiTransform operator*(const NiTransform& rhs) const
    {
        const __m128 a=m_Rotate.m_pEntry[0].GetSIMD();
        const __m128 b=m_Rotate.m_pEntry[1].GetSIMD();
        const __m128 c=m_Rotate.m_pEntry[2].GetSIMD();
        const __m128 packed=GetTranslateScale();
        const __m128 otherPacked=rhs.GetTranslateScale();
        const __m128 first=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[0].GetSIMD());
        const __m128 second=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[1].GetSIMD());
        const __m128 third=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[2].GetSIMD());
        __m128 transformed=ComposeMatrixColumn(a,b,c,otherPacked);
        transformed=_mm_or_ps(_mm_and_ps(transformed,DirectX_g_XMMask3),_mm_and_ps(otherPacked,DirectX_g_XMMaskW));
        NiTransform result;
        result.m_Rotate.m_pEntry[0].SetSIMD(first);
        result.m_Rotate.m_pEntry[1].SetSIMD(second);
        result.m_Rotate.m_pEntry[2].SetSIMD(third);
        result.SetTranslateScale(_mm_add_ps(_mm_mul_ps(transformed,_mm_shuffle_ps(packed,packed,0xff)),
            _mm_and_ps(packed,DirectX_g_XMMask3)));
        return result;
    }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiQuaternion { public: float m_fW,m_fX,m_fY,m_fZ; };
// Point and radius storage does not itself require SIMD alignment.
class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3_ZERO),m_iRadiusAsInt(0) {}
    NiPoint3 m_kCenter;
    union { float m_fRadius;int m_iRadiusAsInt; };
};
class NiCamera;class NiNode;class NiTimeController;class NiExtraDataContainer;class NiCollisionObject;
class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(newRefCount==0) DeleteThis(); }
    unsigned int m_uiRefCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(const NiPointer& p) : m_pObject(p.m_pObject) { if(m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
namespace BSStringPool { class Entry; }
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
template<class T,class Owner> class NiTFlags
{
public:
    bool GetBit(unsigned int bit) const { return (Flags & (T(1)<<bit))!=0; }
    T Flags;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData&);
    NiNode* m_pkParent;
    NiTransform m_kLocal,m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
class TESFileContainer { public: const TESFileArray* pArray; };
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject;
class BGSCreatedObjectManager { public: class BSTCreatedObjectSmartPointerPolicy; };
template<class T,class Policy> class BSTSmartPointer { public: T* pPtr;T* operator->() const { return pPtr; } };
struct BaseLoadedInventoryModel
{
    BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima,PanMaxima;
    float fInitialDistance,fBoundRadius,HorizontalBound,VerticalBound,VerticalBoundOffset;
};
struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    // Unaccessed interpolator and lighting/camera suffix retains its measured extent.
    unsigned char unusedInterpolationAndLighting[96];
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase
{
public:
    T& back() { return static_cast<T*>(this->data)[this->size-1]; }
};
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
};
namespace nsInventory3DManager { void CalcWorldBound(NiAVObject*,NiBound&); }
class Inventory3DManager : public BSInputEventUser
{
public:
    void RotateModel(const NiPoint2& arXY);
    bool bUseBoundForScale:1;
    bool bStartedZoomThisFrame:1;
    bool bUseStoredModelPosition:1;
    bool bRotating:1;
    bool bModelPositionInScreenCoords:1;
    bool bCenterOnBoundCenter:1;
    NiPoint3 ModelPosition;
    float ModelScale;
    // Measured unused member gap, not an alignment directive.
    unsigned char unusedBeforeLoadedModels[12];
    BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition,StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    unsigned char unusedAfterPreviousInput[152];
};
inline void ClampModelRotation(float& value)
{
    if(value>0.08f) value=0.08f;
    else if(!(value>=-0.08f)) value=-0.08f;
}
// src: PC_PDB_2019 0x14128bf60
void Inventory3DManager::RotateModel(const NiPoint2& arXY)
{
    if(!LoadedModelsA.size) return;
    if(LoadedModelsA.back().spModel->m_uFlags.GetBit(0) || LoadedModelsA.back().spItemBase->cFormType==0x22) return;
    NiPointer<NiAVObject> model=LoadedModelsA.back().spModel;
    NiBound bound;
    nsInventory3DManager::CalcWorldBound(model,bound);
    const NiPoint3 pivot=bound.m_kCenter-model->m_kLocal.m_Translate;
    NiTransform translationMatrix,reverseTranslate;
    translationMatrix.MakeIdentity();
    reverseTranslate.MakeIdentity();
    translationMatrix.m_Translate=-pivot;
    reverseTranslate.m_Translate=pivot;
    NiTransform rotationTrans;
    rotationTrans.MakeIdentity();
    rotationTrans.m_Translate=NiPoint3_ZERO;
    rotationTrans.m_fScale=1.0f;
    NiPoint2 rotation=arXY;
    ClampModelRotation(rotation.x);
    ClampModelRotation(rotation.y);
    rotationTrans.m_Rotate.FromEulerAnglesZYX(rotation.x,0.0f,-rotation.y);
    NiTransform localTrans;
    localTrans.m_Translate=NiPoint3_ZERO;
    localTrans.m_fScale=1.0f;
    localTrans.m_Rotate=model->m_kLocal.m_Rotate;
    localTrans=reverseTranslate*rotationTrans*translationMatrix*localTrans;
    model->m_kLocal.m_Rotate=localTrans.m_Rotate;
    NiUpdateData updateData;
    model->Update(updateData);
    nsInventory3DManager::CalcWorldBound(model,bound);
    model->m_kLocal.m_Translate=model->m_kLocal.m_Translate+localTrans.m_Translate;
    model->Update(updateData);
}
static_assert(sizeof(NiPoint3)==12 && sizeof(NiPoint2)==8,"points");
static_assert(sizeof(NiPoint4)==16 && __alignof(NiPoint4)==16,"native row ABI");
static_assert(sizeof(NiMatrix3)==48,"matrix");
static_assert(sizeof(NiTransform)==64 && offsetof(NiTransform,m_Translate)==48,"transform");
static_assert(sizeof(NiBound)==16,"bound");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(NiObjectNET)==40 && sizeof(NiAVObject)==288,"scene prefixes");
static_assert(offsetof(NiAVObject,m_kLocal)==48 && offsetof(NiAVObject,m_uFlags)==264,"scene fields");
static_assert(offsetof(TESForm,cFormType)==26,"form type");
static_assert(sizeof(BaseLoadedInventoryModel)==64 && sizeof(LoadedInventoryModel)==160,"model entries");
typedef BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> ModelArray;
static_assert(sizeof(ModelArray)==24 && offsetof(ModelArray,size)==16,"model array");
static_assert(sizeof(Inventory3DManager)==320 && offsetof(Inventory3DManager,LoadedModelsA)==48,"manager prefix");
}   // namespace f4m_14128bf60

// @f4 0x14128d340
// Inventory3DManager::UnloadModel   inventory3dmanager.cpp:820
namespace f4m_14128d350 {
enum ENUM_FORM_ID
{
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    void* __vftable;
    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iFormFlags2;
    uint8_t cFormType;
};

class TESBoundObject;
class TESObjectREFR;

class TESBoundObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void UnClone3D(TESObjectREFR* apRequester);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer();

    T* pObject;
};

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void SetObjectReference(TESBoundObject* apObject);

    void SetExtra(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        uint32_t uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& aspObject);
};

class Main
{
public:
    static void ForceUpgradeTextures(NiAVObject* apObject, bool abForce, bool abWait);
};

class VatsEffectControl
{
public:
    static void ClearTargets();
};

struct BaseLoadedInventoryModel
{
    TESForm* pItem;
    uint64_t unk08;
    NiPointer<NiAVObject> spModel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// stand-in for the BSTInterpolator member at +0x40
struct LocationRotationInterpStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    LocationRotationInterpStandIn LocationRotationInterp;
    NiNode* pLightOffsetNode;
    uint64_t ItemHash;
    void* pRenderCamera;
};

struct NiPoint2 { float x, y; };
struct NiMatrix3 { float entry[3][4]; };
struct NiQuaternion { float w, x, y, z; };

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
protected:
    void UnloadModel(LoadedInventoryModel& aLoadedModel);
    TESBoundObject* GetBoundObj(TESForm* apForm) const;

public:

    uint8_t ucFlags;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    void* LoadedModelsA_pBuffer;
    uint32_t LoadedModelsA_uiCapacity;
    uint32_t unk3c;
    uint32_t LoadedModelsA_uiSize;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spOriginalExtra;
};

static_assert(offsetof(Inventory3DManager, pTempRef) == 0xb0, "layout");
static_assert(offsetof(Inventory3DManager, spOriginalExtra) == 0xb8, "layout");
static_assert(offsetof(LoadedInventoryModel, pLightOffsetNode) == 0x88, "layout");
static_assert(sizeof(LoadedInventoryModel) == 0xa0, "layout");

// src: PC_PDB_2019 0x14128d350
void Inventory3DManager::UnloadModel(LoadedInventoryModel& aLoadedModel)
{
    TESBoundObject* pObj = GetBoundObj(aLoadedModel.pItem);
    if (pObj) {
        ENUM_FORM_ID eType = aLoadedModel.pItem->GetFormType();
        if (eType == ENUM_FORM_ID(0x19) || eType == ENUM_FORM_ID(0x7b) || eType == ENUM_FORM_ID(0x15)) {
            pObj->UnClone3D(0);
        } else if (eType != ENUM_FORM_ID(0x1e)) {
            pTempRef->SetObjectReference(pObj);
            TESObjectREFR** ppRef = &pTempRef;
            (*ppRef)->SetExtra(spOriginalExtra);
            pObj->UnClone3D(pTempRef);
        }
    }
    if (pTempRef)
        VatsEffectControl::ClearTargets();
    Main::ForceUpgradeTextures(aLoadedModel.spModel, true, false);
    NiObjectGarbage::Add(NiPointer<NiRefObject>(aLoadedModel.spModel));
    aLoadedModel.spModel = 0;
    aLoadedModel.pLightOffsetNode = 0;
}
}   // namespace f4m_14128d350

// @f4 0x14128d450
// Inventory3DManager::SetupItemForDisplay   inventory3dmanager.cpp:593
namespace f4m_14128d460 {
class NiNode;
class NiUpdateData;
class NiAVObject {
public:
  struct Methods {
    void *other[4];
    NiNode *(*IsNode)(NiAVObject *);
    void *slots[46];
    void *nodeSlots[7];
    void (*AttachChild)(NiNode *, NiAVObject *, bool);
    void *remaining[2];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  Methods *methods;
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {
public:
};

class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class ScrapHeap;
class MemoryManager {
  friend MemoryManager &GetMemoryManager();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry DAT_143808004;
extern void BSTScatterTableBase_dtor(void *table);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};

class TESForm;
struct LoadedInventoryModel {
  TESForm *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  char renderState[136];
};
struct LoadedModels : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  LoadedInventoryModel &operator[](unsigned i) const {
    return static_cast<LoadedInventoryModel *>(data)[i];
  }
  LoadedInventoryModel &back() const { return (*this)[GetSize() - 1]; }
};
class Inventory3DManager {
  char displayState[48];
  LoadedModels LoadedModelsA;

protected:
  void SetupItemForDisplay(TESForm *apItemBase);
};
struct BoundsVisitor {
  float &horizontalBoundSqr, &minZ, &maxZ;
};
extern void BSVisit_TraverseScenegraphAVObjects(NiAVObject *, Closure &);
extern void BSVisit_TraverseScenegraphGeometries(NiAVObject *, BoundsVisitor &);

// src: PC_PDB_2019 0x14128d460
void Inventory3DManager::SetupItemForDisplay(TESForm *apItemBase) {
  if (LoadedModelsA.size <= 0)
    return;
  NiAVObject *model = LoadedModelsA.back().spModel;
  if (model && apItemBase) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.sentinel = &DAT_143808004;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    ScatterBase &t = objsToIgnore.table;
    if (model->methods->IsNode(model)) {
      Closure fn = {objsToIgnore};
      BSVisit_TraverseScenegraphAVObjects(model, fn);
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->methods->DetachChild(iter.p->value, iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
    }
    NiUpdateData updateData;
    model->Update(updateData);
    float horizontalBoundSqr = 0, minZ = FLT_MAX, maxZ = -FLT_MAX;
    BoundsVisitor visitor = {horizontalBoundSqr, minZ, maxZ};
    BSVisit_TraverseScenegraphGeometries(model, visitor);
    Entry *first2 = 0, *bound2 = 0;
    if (t.entries) {
      bound2 = t.entries + t.capacity;
      first2 = Seek(t.entries, bound2);
    }
    Cursor iter2;
    iter2.p = first2;
    iter2.limit = bound2;
    Entry *limit2 = iter2.limit;
    Entry *end2 = t.entries ? t.entries + t.capacity : 0;
    for (; iter2.p != end2;) {
      iter2.p->value->methods->AttachChild(iter2.p->value, iter2.p->key, true);
      do {
        ++iter2.p;
      } while (IsEmpty(iter2.p, limit2));
    }
    model->Update(updateData);
  }
}
}   // namespace f4m_14128d460

// @f4 0x14128e9a0
// nsInventory3DManager::CalcWorldBound   inventory3dmanager.cpp:133
namespace f4m_14128e9b0 {
class NiNode;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    center = o.center;
    radius = r;
    return *this;
  }
};
class NiAVObject {
public:
  virtual void a0();
  virtual void a1();
  virtual void a2();
  virtual void a3();
  virtual NiNode *IsNode();
  virtual void a5();
  virtual void a6();
  virtual void a7();
  virtual void a8();
  virtual void a9();
  virtual void a10();
  virtual void a11();
  virtual void a12();
  virtual void a13();
  virtual void a14();
  virtual void a15();
  virtual void a16();
  virtual void a17();
  virtual void a18();
  virtual void a19();
  virtual void a20();
  virtual void a21();
  virtual void a22();
  virtual void a23();
  virtual void a24();
  virtual void a25();
  virtual void a26();
  virtual void a27();
  virtual void a28();
  virtual void a29();
  virtual void a30();
  virtual void a31();
  virtual void a32();
  virtual void a33();
  virtual void a34();
  virtual void a35();
  virtual void a36();
  virtual void a37();
  virtual void a38();
  virtual void a39();
  virtual void a40();
  virtual void a41();
  virtual void a42();
  virtual void a43();
  virtual void a44();
  virtual void a45();
  virtual void a46();
  virtual void a47();
  virtual void a48();
  virtual void a49();
  virtual void a50();
  virtual void UpdateWorldBound();

  char pad08[0xa8];
  NiBound bound;
};
class NiNode : public NiAVObject {
public:
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool first);
  virtual void n59();
  virtual void n60();
  virtual void DetachChild(NiAVObject *child);
};

struct NiUpdateData {
  float time;
  void *a;
  void *b;
  unsigned flags;
  NiUpdateData() : time(0), a(0), b(0), flags(0) {}
};

class ScrapHeap;
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry DAT_143808004;
extern void BSTScatterTableBase_dtor(void *table);
void ProcessForwardableRequest(void *, void *);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};
extern void BSVisit_TraverseScenegraphAVObjects_2(NiAVObject *apObject, Closure &arFunc);

// src: PC_PDB_2019 0x14128e9b0
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.sentinel = &DAT_143808004;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    Closure fn = {objsToIgnore};
    BSVisit_TraverseScenegraphAVObjects_2(apObject, fn);
    ScatterBase &t = objsToIgnore.table;
    if (t.capacity != t.freeList) {
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->DetachChild(iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
      NiUpdateData data;
      ProcessForwardableRequest(apObject, &data);
      apObject->UpdateWorldBound();
      arBound = apObject->bound;
      Entry *first2 = 0, *bound2 = 0;
      if (t.entries) {
        bound2 = t.entries + t.capacity;
        first2 = Seek(t.entries, bound2);
      }
      Cursor iter2;
      iter2.p = first2;
      iter2.limit = bound2;
      Entry *limit2 = iter2.limit;
      Entry *end2 = t.entries ? t.entries + t.capacity : 0;
      for (; iter2.p != end2;) {
        iter2.p->value->AttachChild(iter2.p->key, true);
        do {
          ++iter2.p;
        } while (IsEmpty(iter2.p, limit2));
      }
      ProcessForwardableRequest(apObject, &data);
    } else {
      arBound = apObject->bound;
    }
  } else {
    arBound = apObject->bound;
  }
}
}
}   // namespace f4m_14128e9b0

// @f4 0x1412906a0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::Add<TESForm *,TESBoundObject *,NiPointer<NiAVObject>,float,unsigned __int64,NiCamera *>   bstarray.inl:689
namespace f4m_1412906b0 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
struct RefPtr {
    RefPtr(const RefPtr& other) {
        NiRefObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;
};

struct EffectArray;
void BSTArray_ConstructItems(EffectArray* array, uint32_t index, uint32_t count, void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

struct EffectArray {
    uint32_t BSTArray_Add(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a 0xa0-byte effect entry and initialises it; returns its index or -1.
uint32_t EffectArray::BSTArray_Add(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, 0xa0);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems(this, index, 1, first, second, pointer, strength, third, fourth);
    }
    return index;
}
}   // namespace f4m_1412906b0

// @f4 0x141293770
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_141293780 {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cf070;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x141293780
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace f4m_141293780

// @f4 0x1412937d0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_1412937e0 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x1412937e0
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace f4m_1412937e0

// @f4 0x141294390
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::Add   bsqueuedresourcecollection.h:150
namespace f4m_1412943a0 {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cf070;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412943a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace f4m_1412943a0

// @f4 0x141294490
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::Add   bsqueuedresourcecollection.h:150
namespace f4m_1412944a0 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412944a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace f4m_1412944a0

// @f4 0x1412946d0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:602
namespace f4m_1412946e0 {
// src: PDB 1.10.155

extern "C" void BSFixedString_ctor(void* dst, void* src);
extern "C" void* DAT_142c6ca70[];
extern "C" void* DAT_142c496c8[];

struct MoveHandle_1412946e0 {
    void* p;
    __forceinline MoveHandle_1412946e0(MoveHandle_1412946e0&& o) : p(o.p) { o.p = 0; }
};

struct BSFixedStringMove_1412946e0 {
    const char* s;
    __forceinline BSFixedStringMove_1412946e0(BSFixedStringMove_1412946e0&& o) { BSFixedString_ctor(this, &o); }
};

namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource { template <class T> class EntryDB {}; }

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        MoveHandle_1412946e0 pHandle;
        BSFixedStringMove_1412946e0 name;
        uint32_t flags;
        __forceinline HandleEntry(HandleEntry&& o)
            : pHandle(static_cast<MoveHandle_1412946e0&&>(o.pHandle)),
              name(static_cast<BSFixedStringMove_1412946e0&&>(o.name)),
              flags(o.flags) {
            o.flags = 0xffffffffu;
        }
    };
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap; }
};

struct LocalFunctor_1412946e0 {
    void* vftable;
    BSTSmallArrayHeapAllocator<24>* allocator;
    __forceinline LocalFunctor_1412946e0(BSTSmallArrayHeapAllocator<24>* a) : vftable(DAT_142c6ca70), allocator(a) {}
    __forceinline ~LocalFunctor_1412946e0() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1412946e0(T&& item);
};

template <>
uint32_t BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add_1412946e0(
    BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&& item) {
    uint32_t idx;
    {
        LocalFunctor_1412946e0 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), GetCapacity(), sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry));
    }
    ::new (static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry*>(GetData()) + idx)
        BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry(
            static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&&>(item));
    return idx;
}
}   // namespace f4m_1412946e0

// @f4 0x141294790
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture   inventory3dmanager.h:315
namespace f4m_1412947a0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    BSFixedString(BSFixedString&& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412947a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A texture name and whether it is sRGB.  src: PC_PDB_2019 (BSTTuple<BSFixedString,bool>)
struct Unknown1412947a0Texture {
    Unknown1412947a0Texture(const BSFixedString& name, bool sRGB) : first(name), second(sRGB) {}
    Unknown1412947a0Texture(Unknown1412947a0Texture&& other)
        : first(static_cast<BSFixedString&&>(other.first)), second(other.second)
    {
    }

    BSFixedString first;
    bool second;
};

// A BSTArray<BSTTuple<BSFixedString,bool>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TexturesToLoadA)
class Unknown1412947a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(Unknown1412947a0Texture&& item)
    {
        Unknown1412947a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1412947a0Texture));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1412947a0Texture*>(data) + index) Unknown1412947a0Texture(static_cast<Unknown1412947a0Texture&&>(item));
        return index;
    }
};

// A BSTSmallArray of one resource handle entry.  src: PC_PDB_2019 (HandlesA)
struct Unknown1412947a0Handles {
    uint32_t capacityAndFlag;
    void* data;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t size;
};

namespace nsInventory3DManager {

// A queued load of the textures of a material swap.  src: PC_PDB_2019 0x1412947a0 (class layout)
class NewInventoryMenuItemMaterialSwapTextureLoadTask {
public:
    void AddTexture(const char* apTextureName, bool asRGB);

    // BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1> (QueuedFile at 0x00)
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
    // BSResource::IEntryDB::PostFlushNotify at 0x60
    void* postFlushVtable;
    uint32_t State;
    void* pNext;
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    bool bWarnOnError;
    Unknown1412947a0Handles HandlesA;
    uint32_t BusyList;
    Unknown1412947a0Array TexturesToLoadA;
    void* spMaterialTask;
};

// src: PC_PDB_2019 0x1412947a0
void NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture(const char* apTextureName, bool asRGB)
{
    TexturesToLoadA.Add(Unknown1412947a0Texture(BSFixedString(apTextureName), asRGB));
}

}
}   // namespace f4m_1412947a0

// @f4 0x141294aa0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_141294ab0 {
class BSShaderData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cf070;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294ab0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace f4m_141294ab0

// @f4 0x141294b70
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_141294b80 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294b80
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace f4m_141294b80

// @f4 0x141294d90
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::DestructItems   bstarray.inl:1452
namespace f4m_141294da0 {
namespace BSMaterialDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x100700];
    struct {
        ReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1458cf070;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = DAT_1458cf070;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry MaterialHandleEntry;

template <>
// src: PC_PDB_2019 0x141294da0
void BSTArray<MaterialHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    MaterialHandleEntry* items = static_cast<MaterialHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    MaterialHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~MaterialHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_141294da0

// @f4 0x141294e30
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::HandleEntry,BSTSmallArrayHeapAllocator<24> >::DestructItems   bstarray.inl:1452
namespace f4m_141294e40 {
namespace BSTextureDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct TextureReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_2(TextureReleaseQueue* queue, BSResource::EntryBase* entry);
struct TextureReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        TextureReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_2(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern TextureReleaseState* DAT_1458d0800;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    TextureReleaseState* state = DAT_1458d0800;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 63);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TextureHandleEntry;

template <>
// src: PC_PDB_2019 0x141294e40
void BSTArray<TextureHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    TextureHandleEntry* items = static_cast<TextureHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    TextureHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~TextureHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_141294e40

// @f4 0x141294ed0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141294ee0 {
class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESBoundObject : public TESForm {};
class AlchemyItem : public TESBoundObject {};
class BGSCreatedObjectManager {
public:
    class BSTCreatedObjectSmartPointerPolicy;
};
extern BGSCreatedObjectManager* DAT_1458d0788;
extern bool TESForm_IsCreated(const TESForm*);
extern void BGSCreatedObjectManager_DecrementRef(BGSCreatedObjectManager*, AlchemyItem*);

template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* form = pPtr;
        if (form && TESForm_IsCreated(form) && form->cFormType == 0x30)
            BGSCreatedObjectManager_DecrementRef(DAT_1458d0788, static_cast<AlchemyItem*>(form));
    }
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount() {
        const long newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};
template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};

struct BaseLoadedInventoryModel {
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    float PanMinima[2], PanMaxima[2];
    float fInitialDistance, fBoundRadius, HorizontalBound, VerticalBound, VerticalBoundOffset;
    ~BaseLoadedInventoryModel() {
        if (pModelObj && pModelObj->TestFlag(14))
            delete pModelObj;
    }
};

class NiNode;
class NiCamera;
struct LoadedInventoryModel : BaseLoadedInventoryModel {
    unsigned char LocationRotationInterp[72];
    NiNode* pLightOffsetNode;
    unsigned __int64 ItemHash;
    NiCamera* pRenderCamera;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141294ee0
void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    LoadedInventoryModel* first = static_cast<LoadedInventoryModel*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++first)
        first->~LoadedInventoryModel();
}
}   // namespace f4m_141294ee0

// @f4 0x142ac9f30
// `dynamic initializer for 'bShowInventory3D''   inventory3dmanager.cpp:61
namespace f4m_142ac9f40 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142ac9f40

// @f4 0x142ac9fb0
// `dynamic initializer for 'fInventory3DBoundRadiusMult''   inventory3dmanager.cpp:892
namespace f4m_142ac9fc0 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142ac9fc0

// @f4 0x142aca020
// `dynamic initializer for 'fInventory3DBoundRadiusScale''   inventory3dmanager.cpp:94
namespace f4m_142aca030 {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace f4m_142aca030

// @f4 0x142aca090
// `dynamic initializer for 'fInventory3DItemPosX''   inventory3dmanager.cpp:66
namespace f4m_142aca0a0 {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace f4m_142aca0a0

// @f4 0x142aca640
// `dynamic initializer for 'fInventory3DItemScreenPosY''   inventory3dmanager.cpp:83
namespace f4m_142aca650 {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace f4m_142aca650

// @f4 0x142aca6b0
// `dynamic initializer for 'fInventory3DItemZoomScale''   inventory3dmanager.cpp:89
namespace f4m_142aca6c0 {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace f4m_142aca6c0

// @f4 0x142aca720
// `dynamic initializer for 'fInventory3DItemZoomSpeed''   inventory3dmanager.cpp:85
namespace f4m_142aca730 {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace f4m_142aca730

// @f4 0x142bf2640
// `dynamic atexit destructor for 'bShowInventory3D''
namespace f4m_142bf2650 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142bf2650

// @f4 0x142bf2680
// `dynamic atexit destructor for 'fInventory3DBoundRadiusMult''
namespace f4m_142bf2690 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142bf2690

// @f4 0x142bf26c0
// `dynamic atexit destructor for 'fInventory3DBoundRadiusScale''
namespace f4m_142bf26d0 {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace f4m_142bf26d0

// @f4 0x142bf2700
// `dynamic atexit destructor for 'fInventory3DItemPosX''
namespace f4m_142bf2710 {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace f4m_142bf2710

// @f4 0x142bf2740
// `dynamic atexit destructor for 'fInventory3DItemPosXWide''
namespace f4m_142bf2750 {
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
}   // namespace f4m_142bf2750

// @f4 0x142bf2780
// `dynamic atexit destructor for 'fInventory3DItemPosY''
namespace f4m_142bf2790 {
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
}   // namespace f4m_142bf2790

// @f4 0x142bf27c0
// `dynamic atexit destructor for 'fInventory3DItemPosYOffset''
namespace f4m_142bf27d0 {
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
}   // namespace f4m_142bf27d0

// @f4 0x142bf2800
// `dynamic atexit destructor for 'fInventory3DItemPosYWide''
namespace f4m_142bf2810 {
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
}   // namespace f4m_142bf2810

// @f4 0x142bf2840
// `dynamic atexit destructor for 'fInventory3DItemPosZ''
namespace f4m_142bf2850 {
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
}   // namespace f4m_142bf2850

// @f4 0x142bf2880
// `dynamic atexit destructor for 'fInventory3DItemPosZOffset''
namespace f4m_142bf2890 {
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
}   // namespace f4m_142bf2890

// @f4 0x142bf28c0
// `dynamic atexit destructor for 'fInventory3DItemPosZWide''
namespace f4m_142bf28d0 {
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
}   // namespace f4m_142bf28d0

// @f4 0x142bf2900
// `dynamic atexit destructor for 'fInventory3DItemRotMouseSpeed''
namespace f4m_142bf2910 {
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
}   // namespace f4m_142bf2910

// @f4 0x142bf2940
// `dynamic atexit destructor for 'fInventory3DItemRotSpeed''
namespace f4m_142bf2950 {
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2950

// @f4 0x142bf2980
// `dynamic atexit destructor for 'fInventory3DItemScale''
namespace f4m_142bf2990 {
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
}   // namespace f4m_142bf2990

// @f4 0x142bf29c0
// `dynamic atexit destructor for 'fInventory3DItemScaleWide''
namespace f4m_142bf29d0 {
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
}   // namespace f4m_142bf29d0

// @f4 0x142bf2a00
// `dynamic atexit destructor for 'fInventory3DItemScreenPosX''
namespace f4m_142bf2a10 {
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142bf2a10

// @f4 0x142bf2a40
// `dynamic atexit destructor for 'fInventory3DItemScreenPosY''
namespace f4m_142bf2a50 {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace f4m_142bf2a50

// @f4 0x142bf2a80
// `dynamic atexit destructor for 'fInventory3DItemZoomScale''
namespace f4m_142bf2a90 {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace f4m_142bf2a90

// @f4 0x142bf2ac0
// `dynamic atexit destructor for 'fInventory3DItemZoomSpeed''
namespace f4m_142bf2ad0 {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2ad0

// @f4 0x142bf2b00
// `dynamic atexit destructor for 'fInventory3DItemZoomX''
namespace f4m_142bf2b10 {
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
}   // namespace f4m_142bf2b10

// @f4 0x142bf2b40
// `dynamic atexit destructor for 'fInventory3DItemZoomY''
namespace f4m_142bf2b50 {
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
}   // namespace f4m_142bf2b50

// @f4 0x142bf2b80
// `dynamic atexit destructor for 'fInventory3DItemZoomZ''
namespace f4m_142bf2b90 {
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
}   // namespace f4m_142bf2b90

// @f4 0x142bf2bc0
// `dynamic atexit destructor for 'fInventory3DMaxScreenThreshold''
namespace f4m_142bf2bd0 {
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
}   // namespace f4m_142bf2bd0

// @f4 0x142bf2c00
// `dynamic atexit destructor for 'fInventory3DMinScreenThreshold''
namespace f4m_142bf2c10 {
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
}   // namespace f4m_142bf2c10

// @f4 0x142bf2c40
// `dynamic atexit destructor for 'fInventory3DTransitionTime''
namespace f4m_142bf2c50 {
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
}   // namespace f4m_142bf2c50

// @f4 0x142bf2c80
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorB''
namespace f4m_142bf2c90 {
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142bf2c90

// @f4 0x142bf2cc0
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorG''
namespace f4m_142bf2cd0 {
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf2cd0

// @f4 0x142bf2d00
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorR''
namespace f4m_142bf2d10 {
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf2d10

// @f4 0x142bf2d40
// `dynamic atexit destructor for 'fInventoryLight2DimmerValue''
namespace f4m_142bf2d50 {
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
}   // namespace f4m_142bf2d50

// @f4 0x142bf2d80
// `dynamic atexit destructor for 'fInventoryLight2Radius''
namespace f4m_142bf2d90 {
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
}   // namespace f4m_142bf2d90

// @f4 0x142bf2dc0
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorB''
namespace f4m_142bf2dd0 {
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
}   // namespace f4m_142bf2dd0

// @f4 0x142bf2e00
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorG''
namespace f4m_142bf2e10 {
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
}   // namespace f4m_142bf2e10

// @f4 0x142bf2e40
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorR''
namespace f4m_142bf2e50 {
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
}   // namespace f4m_142bf2e50

// @f4 0x142bf2e80
// `dynamic atexit destructor for 'fInventoryLight3DimmerValue''
namespace f4m_142bf2e90 {
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);
}   // namespace f4m_142bf2e90

// @f4 0x142bf2ec0
// `dynamic atexit destructor for 'fInventoryLight3Radius''
namespace f4m_142bf2ed0 {
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
}   // namespace f4m_142bf2ed0

// @f4 0x142bf2f00
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorB''
namespace f4m_142bf2f10 {
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
}   // namespace f4m_142bf2f10

// @f4 0x142bf2f40
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorG''
namespace f4m_142bf2f50 {
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
}   // namespace f4m_142bf2f50

// @f4 0x142bf2f80
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorR''
namespace f4m_142bf2f90 {
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
}   // namespace f4m_142bf2f90

// @f4 0x142bf2fc0
// `dynamic atexit destructor for 'fInventoryLightDimmerValue''
namespace f4m_142bf2fd0 {
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
}   // namespace f4m_142bf2fd0

// @f4 0x142bf3000
// `dynamic atexit destructor for 'fInventoryLightRadius''
namespace f4m_142bf3010 {
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
}   // namespace f4m_142bf3010

// @f4 0x142bf3040
// `dynamic atexit destructor for 'fInventoryMenuLight2X''
namespace f4m_142bf3050 {
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
}   // namespace f4m_142bf3050

// @f4 0x142bf3080
// `dynamic atexit destructor for 'fInventoryMenuLight2Y''
namespace f4m_142bf3090 {
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
}   // namespace f4m_142bf3090

// @f4 0x142bf30c0
// `dynamic atexit destructor for 'fInventoryMenuLight2Z''
namespace f4m_142bf30d0 {
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
}   // namespace f4m_142bf30d0

// @f4 0x142bf3100
// `dynamic atexit destructor for 'fInventoryMenuLight3X''
namespace f4m_142bf3110 {
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
}   // namespace f4m_142bf3110

// @f4 0x142bf3140
// `dynamic atexit destructor for 'fInventoryMenuLight3Y''
namespace f4m_142bf3150 {
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
}   // namespace f4m_142bf3150

// @f4 0x142bf3180
// `dynamic atexit destructor for 'fInventoryMenuLight3Z''
namespace f4m_142bf3190 {
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
}   // namespace f4m_142bf3190

// @f4 0x142bf31c0
// `dynamic atexit destructor for 'fInventoryMenuLightX''
namespace f4m_142bf31d0 {
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
}   // namespace f4m_142bf31d0

// @f4 0x142bf3200
// `dynamic atexit destructor for 'fInventoryMenuLightY''
namespace f4m_142bf3210 {
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
}   // namespace f4m_142bf3210

// @f4 0x142bf3240
// `dynamic atexit destructor for 'fInventoryMenuLightZ''
namespace f4m_142bf3250 {
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
}   // namespace f4m_142bf3250

// @f4 0x142bf3280
// `dynamic atexit destructor for 'fModOffset''
namespace f4m_142bf3290 {
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
}   // namespace f4m_142bf3290

// @f4 0x142bf32c0
// `dynamic atexit destructor for 'fModZoom''
namespace f4m_142bf32d0 {
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
}   // namespace f4m_142bf32d0
