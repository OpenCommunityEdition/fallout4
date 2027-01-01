#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <string.h>

// @f4 0x14236d700
// Scaleform::SIMD::SSE::InstructionSet::Constant<4294967295,0,0,0>   sf_simd_sse.h:109
namespace f4m_14236d710 {
extern const __m128 DAT_1438a0560;

// Returns the shared constant vector.
__m128 SSE_InstructionSet_Constant_2() {
    return DAT_1438a0560;
}
}   // namespace f4m_14236d710

// @f4 0x14236d730
// Scaleform::SIMD::SSE::InstructionSet::PrefetchObj<Scaleform::Render::MeshBase>   sf_simd_sse.h:280
namespace f4m_14236d740 {
struct Object {
    char unknown000[0x20];
    char unknown020[0x20];
    char unknown040[0x20];
    char unknown060[0x20];
    char unknown080[0x20];
};

void SSE_InstructionSet_PrefetchObj(Object* object)
{
    _mm_prefetch(object->unknown080, _MM_HINT_T1);
    _mm_prefetch(object->unknown060, _MM_HINT_T1);
    _mm_prefetch(object->unknown040, _MM_HINT_T1);
    _mm_prefetch(object->unknown020, _MM_HINT_T1);
    _mm_prefetch(object->unknown000, _MM_HINT_T1);
}
}   // namespace f4m_14236d740

// @f4 0x14236d750
// Scaleform::SIMD::SSE::InstructionSet::PrefetchObj<Scaleform::Render::MeshKey>   sf_simd_sse.h:280
namespace f4m_14236d760 {
// Prefetch the second cache line of an object, then its first, ahead of use.
void PrefetchObject(const char* data) // src: reasoned
{
    _mm_prefetch(data + 0x20, _MM_HINT_T1);
    _mm_prefetch(data, _MM_HINT_T1);
}
}   // namespace f4m_14236d760

// @f4 0x14236d760
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<1,0,2,3>   sf_simd_sse.h:141
namespace f4m_14236d770 {
// SSE_InstructionSet_Shuffle: 8 bytes.

__m128 SSE_InstructionSet_Shuffle(__m128* a, __m128* b)
{
    return _mm_shuffle_ps(*a, *b, 0xE1);
}
}   // namespace f4m_14236d770

// @f4 0x14236d770
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<2,2,0,0>   sf_simd_sse.h:141
namespace f4m_14236d780 {
// Builds (a.z, a.z, b.x, b.x) from two aligned four-float vectors.
__m128 SSE_InstructionSet_Shuffle_2(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x0A);
}
}   // namespace f4m_14236d780

// @f4 0x14236d780
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<3,3,0,3>   sf_simd_sse.h:141
namespace f4m_14236d790 {
// Builds (a.w, a.w, b.x, b.w) from two aligned four-float vectors.
__m128 SSE_InstructionSet_Shuffle_3(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), _MM_SHUFFLE(3, 0, 3, 3));
}
}   // namespace f4m_14236d790

// @f4 0x14236d790
// Scaleform::SIMD::SSE::InstructionSet::Shuffle<0,2,0,1>   sf_simd_sse.h:141
namespace f4m_14236d7a0 {
// Builds a four-float vector from two inputs: x and z of the first,
// x and y of the second.
__m128 SSE_InstructionSet_Shuffle_4(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x48);
}
}   // namespace f4m_14236d7a0

// @f4 0x14236d810
// Scaleform::Render::MeshKeySet::MeshKeySet   render_meshkey.h:307
namespace f4m_14236d820 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142f00450[];
void Scaleform_RefCountImpl_AddRef(void*, void*, void*);

void* Render_MeshKeySet_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142f00450;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2, apArg3);
    }
    (&apArg1->m18)[0] = apArg2;
    apArg1->m20 = apArg3;
    Object2* sub = (Object2*)&apArg1->m28;
    sub->m0 = &apArg1->m28;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace f4m_14236d820

// @f4 0x14236d960
// Scaleform::Render::MeshKey::CalcMatrixKey   render_meshkey.cpp:170
namespace f4m_14236d970 {
// src: PC_PDB_2019 0x14236d970
// Recovered from RetiredSDK/scaleform_sdk Src/Render/Render_MeshKey.cpp (SF_ENABLE_SIMD path).

extern "C" {
extern const __m128i DAT_146591a60;   // Constant<0,0,0,0>()   -> { 0, 0, 0, 0 }
extern const __m128  DAT_1438a0550;   // Constant<0x7fffffff x4> (Abs mask)
extern const __m128  DAT_1438a0560;   // Constant<0xffffffff,0,0,0>
extern const __m128  c0100_f;   // c0100 = { 0, 1.0f, 0, 0 }
}

namespace Scaleform {
namespace Render {

template <typename T> class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;
};

typedef Matrix2x4<float> Matrix2F;

// Scaleform::SIMD::SSE::InstructionSet helpers (Src/Kernel/SF_SIMD_SSE.h).
namespace IS {
typedef __m128 Vector4f;

inline Vector4f Shuffle0(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x00); }
inline Vector4f Shuffle55(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x55); }
inline Vector4f ShuffleA(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0a); }
inline Vector4f Shuffle04(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x04); }
inline Vector4f ShuffleCF(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xcf); }
inline Vector4f Shuffle48(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x48); }
inline Vector4f ShuffleE1(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xe1); }
inline Vector4f Shuffle0E(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0e); }

inline Vector4f UnpackLo(Vector4f a, Vector4f b) { return _mm_unpacklo_ps(a, b); }
inline Vector4f Multiply(Vector4f a, Vector4f b) { return _mm_mul_ps(a, b); }
inline Vector4f Subtract(Vector4f a, Vector4f b) { return _mm_sub_ps(a, b); }
inline Vector4f Add(Vector4f a, Vector4f b) { return _mm_add_ps(a, b); }
inline Vector4f MultiplyAdd(Vector4f a, Vector4f b, Vector4f c) { return Add(Multiply(a, b), c); }
inline Vector4f And(Vector4f a, Vector4f b) { return _mm_and_ps(a, b); }
inline Vector4f ReciprocalSqrt(Vector4f a) { return _mm_rsqrt_ps(a); }
inline Vector4f Reciprocal(Vector4f a) { return _mm_rcp_ps(a); }
inline bool CompareEQ_Any(Vector4f a, Vector4f b)
{
    Vector4f result = _mm_cmpneq_ps(a, b);
    return (_mm_movemask_ps(result) & 0xF) != 0xF;
}
inline Vector4f CompareGE(Vector4f a, Vector4f b) { return _mm_cmpge_ps(a, b); }
inline Vector4f Zero() { return _mm_castsi128_ps(DAT_146591a60); }
inline Vector4f Select(Vector4f r0, Vector4f r1, Vector4f mask)
{
    return _mm_xor_ps(r0, _mm_and_ps(mask, _mm_xor_ps(r1, r0)));
}
} // namespace IS

class MeshKey {
public:
    static bool CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
    static bool CalcMatrixKey_NonOpt(const Matrix2F& m, float* key, Matrix2F* m2);
};

bool MeshKey::CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2)
{
    if (m2)
        return CalcMatrixKey_NonOpt(m, key, m2);

    IS::Vector4f vx = _mm_load_ps(m.M[0]);
    IS::Vector4f t0 = IS::Multiply(vx, vx);
    IS::Vector4f vy = _mm_load_ps(m.M[1]);
    IS::Vector4f x2x2y2y2 = IS::Shuffle0(vx, vy);
    IS::Vector4f x3x3y3y3 = IS::Shuffle55(vx, vy);
    IS::Vector4f y2y2x2x2 = IS::Shuffle0(vy, vx);

    IS::Vector4f dxdxdydy = IS::Subtract(x3x3y3y3, x2x2y2y2);
    IS::Vector4f pxpxpypy = IS::Multiply(x3x3y3y3, x2x2y2y2);
    IS::Vector4f d = IS::MultiplyAdd(vy, vy, t0);
    IS::Vector4f pypypxpx = IS::ShuffleA(pxpxpypy, pxpxpypy);

    IS::Vector4f dxy2_dxy2_dyx2_dyx2 = IS::Multiply(dxdxdydy, y2y2x2x2);
    IS::Vector4f rsqrt = IS::ReciprocalSqrt(d);
    IS::Vector4f dyx2_dyx2_dxy2_dxy2 = IS::ShuffleA(dxy2_dxy2_dyx2_dyx2, dxy2_dxy2_dyx2_dyx2);
    IS::Vector4f t1 = IS::And(IS::Subtract(dyx2_dyx2_dxy2_dxy2, dxy2_dxy2_dyx2_dyx2), DAT_1438a0550);
    IS::Vector4f t2 = IS::Add(pxpxpypy, pypypxpx);

    IS::Vector4f h_w_h_w = IS::Multiply(IS::UnpackLo(t1, t2), IS::Shuffle0(rsqrt, rsqrt));
    bool degenerate = IS::CompareEQ_Any(IS::Shuffle04(d, h_w_h_w), IS::Zero());
    IS::Vector4f w_w_h_w = IS::ShuffleCF(h_w_h_w, h_w_h_w);

    IS::Vector4f dhw_w_h_w = IS::Subtract(h_w_h_w, IS::And(w_w_h_w, DAT_1438a0560));
    IS::Vector4f dhw_h_d3_d2 = IS::Shuffle48(dhw_w_h_w, rsqrt);
    IS::Vector4f rsp_dhw_h_d3_d2 = IS::Reciprocal(dhw_h_d3_d2);

    IS::Vector4f key_2a_2b_1_0 = IS::MultiplyAdd(h_w_h_w, rsp_dhw_h_d3_d2, c0100_f);
    IS::Vector4f key_2b_2a_1_0 = IS::ShuffleE1(key_2a_2b_1_0, key_2a_2b_1_0);
    IS::Vector4f key_0 = IS::Select(key_2a_2b_1_0, key_2b_2a_1_0, IS::CompareGE(w_w_h_w, IS::Zero()));
    IS::Vector4f keydata = IS::Shuffle0E(rsp_dhw_h_d3_d2, key_0);

    _mm_store_ps(key, keydata);
    return !degenerate;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14236d970

// @f4 0x14236de30
// Scaleform::Render::MeshKeySet::CreateKey   render_meshkey.cpp:344
namespace f4m_14236de40 {
// memcpy_0  // src: PDB 1.10.155
extern "C" void* memcpy_f(void* dest, const void* src, __int64 count);

namespace Scaleform {
namespace Render {

struct MeshBase;
struct MeshKey;

// Scaleform::Ptr<T>  // src: PDB 1.10.155
template <class T>
struct Ptr {
    T* pObject;
};

// Scaleform::ListNode<T> / List<T>  // src: PDB 1.10.155
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    ListNode<T> Root;
};

// Scaleform::Render::MemoryHeap's vtable; Alloc_2 lives at offset 0x50.  // src: PDB 1.10.155
struct RenderHeapVtable {
    void* reserved[10];
    void* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct RenderHeap {
    RenderHeapVtable* vtable;
};

// Scaleform::Render::MeshKeyManager  // src: PDB 1.10.155
struct MeshKeyManager {
    unsigned char reserved[0x58];
    RenderHeap* pRenderHeap;
};

struct MeshKeySet;

// Scaleform::Render::MeshKey  // src: PDB 1.10.155
struct MeshKey {
    MeshKey* pPrev;        // 0x00
    MeshKey* pNext;        // 0x08
    MeshKeySet* pKeySet;   // 0x10
    Ptr<MeshBase> pMesh;   // 0x18
    unsigned short Size;   // 0x20
    unsigned short Flags;  // 0x22
    unsigned int UseCount; // 0x24
    float Data;            // 0x28

    MeshKey() : pMesh(), Size(0), Flags(0), UseCount(1) {}
};

// Scaleform::Render::MeshKeySet  // src: PDB 1.10.155
struct MeshKeySet {
    unsigned char reserved[0x18];  // 0x00
    Ptr<MeshKeyManager> pManager;  // 0x18
    void* pDelegate;               // 0x20
    List<MeshKey> Meshes;          // 0x28

    MeshKey* CreateKey(const float* keyData, unsigned int flags);
};

// Scaleform::Render::MeshKeySet::CreateKey  // src: PC_PDB_2019 0x14236de40
MeshKey* MeshKeySet::CreateKey(const float* keyData, unsigned int flags)
{
    int keyWords = 3;
    if ((flags & 0x10) != 0)
        keyWords = 13;
    unsigned int dataWords = keyWords + 1;

    RenderHeap* heap = pManager.pObject->pRenderHeap;
    void* mem = heap->vtable->Alloc_2(heap, 4LL * (dataWords - 1) + 48, 0);
    if (mem == nullptr)
        return nullptr;
    MeshKey* key = new (mem) MeshKey();
    key->pKeySet = this;
    key->Size = (unsigned short)dataWords;
    key->Flags = (unsigned short)flags;
    memcpy_f(&key->Data, keyData, 4LL * dataWords);
    key->pPrev = Meshes.Root.pPrev;
    key->pNext = (MeshKey*)&Meshes;
    Meshes.Root.pPrev->pNext = key;
    Meshes.Root.pPrev = key;
    return key;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14236de40

// @f4 0x14236df00
// Scaleform::Render::MeshKeyManager::CreateMatchingKey   render_meshkey.cpp:523
namespace f4m_14236df10 {
struct Result0;

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
};

Result0* Render_MeshKeySet_findMatchingKey(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
void Render_MeshKeySet_CreateKey(unsigned __int64, unsigned __int64, unsigned int);

void Render_MeshKeyManager_CreateMatchingKey(void*, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Result0* r0 = Render_MeshKeySet_findMatchingKey(auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4, auiArg5);
	Result0* v0 = r0;
	if (v0)
	{
	++v0->u24;
	return;
	}
	Render_MeshKeySet_CreateKey(auiArg1, auiArg4, (unsigned int)auiArg3);
}
}   // namespace f4m_14236df10

// @f4 0x14236e230
// Scaleform::Render::MeshKeySet::DestroyKey   render_meshkey.cpp:364
namespace f4m_14236e240 {
class Heap_14236e240
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};

extern Heap_14236e240* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl
{
public:
    virtual void v0();
    void Scaleform_RefCountImpl_Release();       // Release
};

namespace Render {

class MeshKeySet;

class MeshKeyManager
{
    friend class MeshKeySet;
    void destroyKeySet(MeshKeySet* apKeySet);
};

class GpuBuffer_14236e240
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release();
};

class MeshBase : public RefCountVImpl
{
public:
    char pad08[0x58 - 8];
    GpuBuffer_14236e240* pBuffer;           // 0x58
};

class MeshKey
{
public:
    MeshKey* pPrev;                         // 0x00
    MeshKey* pNext;                         // 0x08
    MeshKeySet* pKeySet;                    // 0x10
    MeshBase* pMesh;                        // 0x18
};

class MeshKeySet
{
public:
    void DestroyKey(MeshKey* key);

    char pad00[0x18];
    MeshKeyManager* pManager;               // 0x18
    char pad20[8];
    struct MeshList
    {
        MeshKey* pRootPrev;                 // 0x28
        MeshKey* pFirst;                    // 0x30
        bool IsEmpty() const { return pFirst == (const MeshKey*)this; }
    } Meshes;
};

// src: PC_PDB_2019 0x14236e240
void MeshKeySet::DestroyKey(MeshKey* key)
{
    key->pPrev->pNext = key->pNext;
    key->pNext->pPrev = key->pPrev;
    key->pPrev = (MeshKey*)-1;
    key->pNext = (MeshKey*)-1;
    MeshBase* mesh = key->pMesh;
    if (mesh)
    {
        if (mesh->pBuffer)
            mesh->pBuffer->Release();
        mesh->pBuffer = 0;
        if (key->pMesh)
            key->pMesh->Scaleform_RefCountImpl_Release();
        key->pMesh = 0;
    }
    Scaleform_Memory_pGlobalHeap->Free(key);
    if (Meshes.IsEmpty())
        pManager->destroyKeySet(this);
}

}
}
}   // namespace f4m_14236e240

// @f4 0x14236e400
// Scaleform::Render::MeshKey::GetKeySize   render_meshkey.cpp:29
namespace f4m_14236e410 {
uint32_t Render_MeshKey_GetKeySize(uint8_t flags)
{
    uint32_t result = 3;
    if ((flags & 0x10) != 0)
        result = 0xd;
    return result + 1;
}
}   // namespace f4m_14236e410

// @f4 0x14236e7a0
// Scaleform::Render::MeshKeySet::OnEvict   render_meshkey.cpp:416
namespace f4m_14236e7b0 {
struct Node14236e7b0 {
    Node14236e7b0* prev;   // 00
    Node14236e7b0* next;   // 08
    char pad10[8];
    void* key;             // 18
    char pad20[4];
    int32_t count;         // 24
};

struct Owner14236e7b0 {
    char pad00[0x28];
    Node14236e7b0 anchor;  // 28
    void Render_MeshKeySet_OnEvict(void* key);
};

void Render_MeshKeySet_DestroyKey(Owner14236e7b0* self, Node14236e7b0* node, void* key);

void Owner14236e7b0::Render_MeshKeySet_OnEvict(void* key)
{
    for (Node14236e7b0* n = anchor.next; n != &anchor; n = n->next) {
        if (key == n->key) {
            if (n->count == 0)
                Render_MeshKeySet_DestroyKey(this, n, key);
            return;
        }
    }
}
}   // namespace f4m_14236e7b0

// @f4 0x14236ec00
// Scaleform::Render::MeshKeyManager::destroyKeySetList_NTS   render_meshkey.cpp:575
namespace f4m_14236ec10 {
namespace Scaleform
{
	// Scaleform::RefCountVImpl::Release
	void Scaleform_RefCountImpl_Release(void* object);

	namespace Render
	{
		struct MeshKeySet;

		// Links embedded in every list element.
		struct MeshKeySetNode
		{
			MeshKeySet* pPrev;
			MeshKeySet* pNext;
		};

		// Object that owns a key set; detached when the set is destroyed.
		struct MeshKeySetOwner
		{
			char pad00[0x18];
			void* pRefHolder;	// 18, reference released on detach
			MeshKeySet* pKeySet;	// 20
		};

		// src: RTTI (MeshKeySet)
		struct MeshKeySet : public MeshKeySetNode
		{
			virtual ~MeshKeySet();

			char pad18[0x08];
			MeshKeySetOwner* pDelegate;	// 20
		};

		// Intrusive circular list; the root acts as a sentinel element.
		struct MeshKeySetList
		{
			MeshKeySetNode Root;

			MeshKeySetList()
			{
				Root.pNext = Root.pPrev = sentinel();
			}

			MeshKeySet* sentinel()
			{
				return static_cast<MeshKeySet*>(&Root);
			}

			bool IsEmpty() const
			{
				return Root.pNext == static_cast<const MeshKeySet*>(&Root);
			}

			MeshKeySet* GetFirst()
			{
				return Root.pNext;
			}

			MeshKeySet* GetLast()
			{
				return Root.pPrev;
			}

			// Moves every element of src to the front of this list.
			void PushListToFront(MeshKeySetList& src)
			{
				if (!src.IsEmpty())
				{
					MeshKeySet* first = src.GetFirst();
					MeshKeySet* last = src.GetLast();
					src.Root.pNext = src.Root.pPrev = src.sentinel();
					last->pNext = Root.pNext;
					first->pPrev = sentinel();
					Root.pNext->pPrev = last;
					Root.pNext = first;
				}
			}
		};

		// Scaleform::List<Scaleform::Render::MeshKeySet,Scaleform::Render::MeshKeySet>::IsEmpty
		bool Scaleform_List_IsEmpty_2(const MeshKeySetList* list);

		class MeshKeyManager
		{
		public:
			enum KeySetListType
			{
				KeySetList_Active,
				KeySetList_Killed,
			};

			void destroyKeySetList_NTS(KeySetListType type);

			char pad00[0x38];
			MeshKeySetList KeySets[2];	// 38
		};

		// Destroys every key set on one of the manager's lists. Sets on lists other than the killed one
		// first detach from their owner. Caller holds the manager's lock.
		// src: PC_PDB_2019 0x14236ec10
		void MeshKeyManager::destroyKeySetList_NTS(KeySetListType type)
		{
			if (KeySets[type].IsEmpty())
			{
				return;
			}

			MeshKeySetList list;
			list.PushListToFront(KeySets[type]);
			do
			{
				MeshKeySet* keySet = list.GetFirst();
				if (type != KeySetList_Killed && keySet->pDelegate)
				{
					MeshKeySetOwner* owner = keySet->pDelegate;
					owner->pKeySet = 0;
					void* ref = _InterlockedExchangePointer(&owner->pRefHolder, 0);
					if (ref)
					{
						Scaleform_RefCountImpl_Release(ref);
					}
					keySet->pDelegate = 0;
				}
				keySet->pPrev->pNext = keySet->pNext;
				keySet->pNext->pPrev = keySet->pPrev;
				keySet->pPrev = reinterpret_cast<MeshKeySet*>(-1);
				keySet->pNext = reinterpret_cast<MeshKeySet*>(-1);
				delete keySet;
			} while (!Scaleform_List_IsEmpty_2(&list));
		}
	}
}
}   // namespace f4m_14236ec10

// @f4 0x14236ee50
// Scaleform::Render::MeshKeySetHandle::releaseCache   render_meshkey.cpp:324
namespace f4m_14236ee60 {
void Render_MeshKeyManager_providerLost(void* object, void** slot);
void Scaleform_RefCountImpl_Release(void* object);

void Render_MeshKeySetHandle_releaseCache(void** slot)
{
    void* object = InterlockedExchangePointer(slot, NULL);
    if (object != NULL)
    {
        Render_MeshKeyManager_providerLost(object, slot);
        Scaleform_RefCountImpl_Release(object);
    }
}
}   // namespace f4m_14236ee60

// @f4 0x14236eea0
// Scaleform::Render::MeshKeySet::releaseDelegate_RenderThread   render_meshkey.cpp:456
namespace f4m_14236eeb0 {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

void Render_MeshKeySet_releaseDelegate_RenderThread(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = 0;
    const uint64_t atomicValue3 = static_cast<uint64_t>(reinterpret_cast<std::atomic<uint64_t>*>(value1 + 0x18)->exchange(static_cast<uint64_t>(0)));
    if (atomicValue3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
        return;
    }
    Scaleform_RefCountImpl_Release(atomicValue3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return;
}
}   // namespace f4m_14236eeb0

// @f4 0x142b31840
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b31850 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31850()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31850
