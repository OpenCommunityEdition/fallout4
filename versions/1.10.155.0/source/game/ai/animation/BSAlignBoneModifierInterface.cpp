#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x140833280
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140833290 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140833290

// @f4 0x1408332d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408332e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408332e0

// @f4 0x140833320
// BSAlignBoneModifierInterface::BSAlignBoneModifierInterface   bsalignbonemodifierinterface.cpp:76
namespace f4m_140833330 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d073a8[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility_140833330
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility_140833330* DAT_145a59060;

void BSIAlignBoneModifierSingleton_ctor(UtilityBase* base);

LimbIKUtility_140833330* BSAlignBoneModifierInterface_ctor(LimbIKUtility_140833330* object)
{
    BSIAlignBoneModifierSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    DAT_145a59060 = part ? (LimbIKUtility_140833330*)(part - 1) : 0;
    object->base.vtable = DAT_142d073a8;
    return object;
}
}   // namespace f4m_140833330

// @f4 0x140833b10
// <lambda_22a7799a9f6c591e68bb35bab09db421>::operator()   aiprocess.h:1380
namespace f4m_140833b20 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_22a7799a_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_140833b20

// @f4 0x140833b40
// <lambda_1c656b469fb8a76e1ec392397f872895>::operator()   aiprocess.h:1395
namespace f4m_140833b50 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_1c656b46_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_140833b50

// @f4 0x140833b60
// `anonymous namespace'::MirrorTransform   bsalignbonemodifierinterface.cpp:34
namespace f4m_140833b70 {
namespace
{
// src: PC_PDB_2019 0x140833b70
void MirrorTransform(const hkQsTransformf& arInC, hkQsTransformf& arOut)
{
    const hkQuaternionf invariantC(0.0f, 0.0f, 1.0f, 0.0f);
    hkQuaternionf rotation;
    rotation.setMulInverse(arInC.m_rotation, invariantC);
    arOut.m_rotation.setMul(invariantC, rotation);
    arOut.m_translation.setRotatedDir(invariantC, arInC.m_translation);
    arOut.m_translation.setNeg<4>(arOut.m_translation);
}
}
}   // namespace f4m_140833b70

// @f4 0x140833db0
// <lambda_ba3b76c9b5a28882a768022715c37d03>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140833dc0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ba3b76c9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140833dc0

// @f4 0x140833e30
// <lambda_cc8de5ae3b2efafec9ca603623baa8b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140833e40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_cc8de5ae_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140833e40

// @f4 0x140833ec0
// <lambda_7746d87e828f175423c975d98e5ed13b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140833ed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7746d87e_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140833ed0

// @f4 0x140833f10
// <lambda_7746d87e828f175423c975d98e5ed13b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140833f20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7746d87e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140833f20

// @f4 0x140833f90
// <lambda_4de0ea8d9a37b0cd1e0634fcb1586580>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140833fa0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4de0ea8d_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140833fa0

// @f4 0x140833fb0
// <lambda_4de0ea8d9a37b0cd1e0634fcb1586580>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140833fc0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4de0ea8d(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140833fc0

// @f4 0x140834020
// <lambda_f6f0d1511b0acf5067ff14939babba72>::operator()   aiprocess.h:1441
namespace f4m_140834030 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_f6f0d151_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140834030

// @f4 0x140834060
// <lambda_55d5d40485e224d2b5a4ab93abf065f6>::operator()   aiprocess.h:1453
namespace f4m_140834070 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_55d5d404_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140834070

// @f4 0x1408340a0
// <lambda_fddc439a7c4fa8027898b2c0cf893625>::operator()   aiprocess.h:1441
namespace f4m_1408340b0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fddc439a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408340b0

// @f4 0x140834200
// BSAlignBoneModifierInterface::`scalar deleting destructor'
namespace f4m_140834210 {
extern void* DAT_145a59060;
extern const void* const DAT_142d073a8[];
void BSIAlignBoneModifierSingleton_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSAlignBoneModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSAlignBoneModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d073a8;
    DAT_145a59060 = nullptr;
    BSIAlignBoneModifierSingleton_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140834210

// @f4 0x140834340
// NI2HKNS   bhkconvert.h:449
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140834350 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void NiQuaternion_FromRotation(const NiMatrix3& arRotation);  // FromRotation
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    float m_Translate[3];   // 0x30
    float m_fScale;         // 0x3c
};

// Translation, rotation and scale as laid out by hkQsTransformf.
struct QsTransformLayout
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern const __m128 DirectX_g_XMMask3;  // xyz lane mask

// NI2HKNS: converts a Gamebryo transform to a Havok translation/rotation/scale transform.
QsTransformLayout& NI2HKNS_f(QsTransformLayout& arhkTran, NiTransform const& arNiTran)
{
    NiQuaternion rotation;
    rotation.NiQuaternion_FromRotation(arNiTran.m_Rotate);

    arhkTran.m_rotation.m_vec(0) = rotation.m_fX;
    arhkTran.m_rotation.m_vec(1) = rotation.m_fY;
    arhkTran.m_rotation.m_vec(2) = rotation.m_fZ;
    arhkTran.m_rotation.m_vec(3) = rotation.m_fW;
    arhkTran.m_rotation.normalize();

    __m128 translateAndScale = *reinterpret_cast<const __m128*>(arNiTran.m_Translate);
    arhkTran.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translateAndScale);
    arhkTran.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 0xff);
    return arhkTran;
}
}   // namespace f4m_140834350
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140834420
// hkVector4f::_setRotatedDir   hkvector4f.inl:10
namespace f4m_140834430 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkVector4f::*force_emit)(hkQuaternionfParameter, hkVector4fParameter) = &hkVector4f::_setRotatedDir;
}   // namespace f4m_140834430

// @f4 0x140834560
// hkQsTransformf::setMul   hkqstransformf.inl:261
namespace f4m_140834570 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&, const hkQsTransformf&) = &hkQsTransformf::setMul;
}   // namespace f4m_140834570

// @f4 0x140834660
// hkQuaternionf::setMul   hkquaternionf.inl:104
namespace f4m_140834670 {
// addr: 0x140834670
// src: PC_PDB_2019 0x140834670
// src: reasoned, Havok quaternion product of the first and second operand


struct hkQuaternionf_140834670
{
    __m128 m_vec;    // 0x00
};

void hkQuaternionf_setMul(hkQuaternionf_140834670* self, const hkQuaternionf_140834670* q0, const hkQuaternionf_140834670* q1)
{
    const __m128 a = q0->m_vec;
    const __m128 b = q1->m_vec;
    const __m128 aw = _mm_shuffle_ps(a, a, 0xff);
    const __m128 bw = _mm_shuffle_ps(b, b, 0xff);
    const __m128 c0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9));
    const __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b);
    __m128 v = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);
    v = _mm_add_ps(v, _mm_mul_ps(aw, b));
    v = _mm_add_ps(v, _mm_mul_ps(bw, a));
    const __m128 x2 = _mm_mul_ps(b, a);
    const __m128 d = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0)), _mm_shuffle_ps(x2, x2, 0xaa));
    const __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), d);
    self->m_vec = _mm_shuffle_ps(v, _mm_unpackhi_ps(v, w), 0xc4);
}
}   // namespace f4m_140834670

// @f4 0x142a6e0c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e0d0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a6e0d0

// @f4 0x142a6e0f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e100 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e100

// @f4 0x142a6e100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6e110 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6e110

// @f4 0x142a6e110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6e120 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6e120

// @f4 0x142a6e120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a6e130 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6e130

// @f4 0x142a6e130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6e140 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6e140

// @f4 0x142a6e140
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6e150 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6e150

// @f4 0x142a6e160
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6e170 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6e170

// @f4 0x142a6e180
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6e190 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6e190

// @f4 0x142a6e190
// `anonymous namespace'::`dynamic initializer for 'WeaponForeGripTargetRootC''   bsalignbonemodifierinterface.cpp:26
namespace f4m_142a6e1a0 {
struct BSFixedString;
extern BSFixedString WeaponForeGripTargetRootC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_WeaponForeGripTargetRootC();
int atexit_f(void (*function)());

// Builds the global "P-Foregrip" string and schedules its release.  src: STRING "P-Foregrip"
int init_WeaponForeGripTargetRootC()
{
    BSFixedString_ctor(&WeaponForeGripTargetRootC_f, "P-Foregrip");
    return atexit_f(destroy_WeaponForeGripTargetRootC);
}
}   // namespace f4m_142a6e1a0

// @f4 0x142a6e1c0
// `anonymous namespace'::`dynamic initializer for 'WeaponGripTargetRootC''   bsalignbonemodifierinterface.cpp:25
namespace f4m_142a6e1d0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString WeaponGripTargetRootC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void destroy_WeaponGripTargetRootC();

// Static initializer: builds the "P-Grip" name and registers its release at exit.
void init_WeaponGripTargetRootC()
{
    BSFixedString_ctor(&WeaponGripTargetRootC_f, "P-Grip");
    atexit_f(destroy_WeaponGripTargetRootC);
}
}   // namespace f4m_142a6e1d0

// @f4 0x142a6e1f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6e200 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6e200

// @f4 0x142a6e210
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6e220 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6e220

// @f4 0x142a6e230
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a6e240 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a6e240

// @f4 0x142a6e250
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6e260 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6e260

// @f4 0x142a6e270
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6e280 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6e280

// @f4 0x142a6e290
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6e2a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a59054;
extern float DAT_145a59058;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a59054 = fBS2HkScaleSC_f;
    DAT_145a59058 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6e2a0

// @f4 0x142a6e2c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6e2d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59044;
extern float DAT_145a59048;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a59044 = fHk2BSScaleSC;
    DAT_145a59048 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6e2d0

// @f4 0x142bc3540
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc3550 {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void destroy_HandleEntries()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = DAT_1438cd038 + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bc3550

// @f4 0x142bc35a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc35b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc35b0

// @f4 0x142bc35b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc35c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc35c0

// @f4 0x142bc35c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc35d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc35d0

// @f4 0x142bc35d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc35e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc35e0

// @f4 0x142bc35e0
// `anonymous namespace'::`dynamic atexit destructor for 'WeaponForeGripTargetRootC''
namespace f4m_142bc35f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponForeGripTargetRootC_f;
void BSFixedString_dtor(void *object);

void destroy_WeaponForeGripTargetRootC() { BSFixedString_dtor(&WeaponForeGripTargetRootC_f); }
}   // namespace f4m_142bc35f0

// @f4 0x142bc35f0
// `anonymous namespace'::`dynamic atexit destructor for 'WeaponGripTargetRootC''
namespace f4m_142bc3600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponGripTargetRootC_f;
void BSFixedString_dtor(void *object);

void destroy_WeaponGripTargetRootC_2() { BSFixedString_dtor(&WeaponGripTargetRootC_f); }
}   // namespace f4m_142bc3600
