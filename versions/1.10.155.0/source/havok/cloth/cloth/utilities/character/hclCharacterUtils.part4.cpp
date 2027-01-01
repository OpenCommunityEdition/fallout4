#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141dddf90
// hclCharacterUtils::constructInstanceToDataCollidableMap   hclcharacterutils.cpp:23
namespace f4m_141dddfa0 {
// hclCharacterUtils_constructInstanceToDataCollidableMap: 199 bytes.
// Real name (PC_PDB_2019): hclCharacterUtils::constructInstanceToDataCollidableMap
// Declaration: static void hclCharacterUtils::constructInstanceToDataCollidableMap(hclClothInstance const* clothInstance, hkPointerMap<hclCollidable const*,hclCollidable const*,hkContainerHeapAllocator>& mapOut)
// Decorated: ?constructInstanceToDataCollidableMap@hclCharacterUtils@@SAXPEBVhclClothInstance@@AEAV?$hkPointerMap@PEBVhclCollidable@@PEBV1@UhkContainerHeapAllocator@@@@@Z
// Original source file: Havok/Cloth/Cloth/Utilities/Character/hclCharacterUtils.cpp
// Tag it: // src: PC_PDB_2019 0x141dddfa0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141dddfa0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
unsigned hkMapBase_insert(void* map, void* allocator, unsigned __int64 key, unsigned __int64 value);   // hkMapBase<uint64,uint64>::insert

class hclCollidable;

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclSimClothData
{
    char pad00[0xa8];
    hkArray<const hclCollidable*> m_collidables;    // 0xa8
};

struct hclSimClothInstance
{
    char pad00[0xd0];
    const hclCollidable** m_collidables;            // 0xd0
};

struct hclClothData
{
    char pad00[0x18];
    hkArray<hclSimClothData*> m_simClothDatas;      // 0x18
};

struct hclClothInstance
{
    char pad00[0x10];
    const hclClothData* m_clothData;                // 0x10
    char pad18[0x8];
    hkArray<hclSimClothInstance*> m_simClothInstances;  // 0x20
};

struct hkContainerHeapAllocator;
template <typename K, typename V, typename A>
struct hkPointerMap
{
    void* m_elem;
    unsigned m_numElems;
    unsigned m_hashMod;
};

class hclCharacterUtils
{
public:
    static void constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut);
};

// src: PC_PDB_2019 0x141dddfa0
void hclCharacterUtils::constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut)
{
    const hclClothData* clothData = clothInstance->m_clothData;
    for (int i = 0; i < clothData->m_simClothDatas.m_size; ++i)
    {
        const hclSimClothData* simData = clothData->m_simClothDatas.m_data[i];
        const hclSimClothInstance* simInstance = clothInstance->m_simClothInstances.m_data[i];
        for (int j = 0; j < simData->m_collidables.m_size; ++j)
        {
            hkMapBase_insert(&mapOut, hkContainerHeapAllocator_s_alloc, (unsigned __int64)simInstance->m_collidables[j], (unsigned __int64)simData->m_collidables.m_data[j]);
        }
    }
}
}   // namespace f4m_141dddfa0

// @f4 0x141dde0c0
// hclCharacterUtils::repositionPerInstanceCollidables   hclcharacterutils.cpp:58
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dde0d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Partial Havok cloth types (only the members this function reads; layouts from the PDB / disassembly).
class hclSimClothData
{
public:
    struct CollidableTransformMap
    {
        int m_transformSetIndex;                                    // 0x80
        hkArray<hkInt32, hkContainerHeapAllocator> m_transformIndices;  // 0x88
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;        // 0x98
    };

    char pad00[0x80];
    CollidableTransformMap m_collidableTransformMap;                // 0x80
};

class hclTransformSet
{
public:
    char pad00[0x10];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;     // 0x10
};

class hclCollidable
{
public:
    char pad00[0x20];
    hkTransformf m_transform;                                       // 0x20
    hkVector4f m_linearVelocity;                                    // 0x60
    hkVector4f m_angularVelocity;                                   // 0x70
};

class hclSimClothInstance
{
public:
    char pad00[0x10];
    const hclSimClothData* m_simClothData;                          // 0x10
    char pad18[0xd0 - 0x18];
    hkArray<hclCollidable*, hkContainerHeapAllocator> m_instanceCollidables;    // 0xd0
};

class hclClothInstance
{
public:
    char pad00[0x40];
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;        // 0x40
};

class hclCharacterUtils
{
public:
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);
};

// src: PC_PDB_2019 0x141dde0d0
void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hclTransformSet* transformSet = clothInstance->m_transformSets[simClothData->m_collidableTransformMap.m_transformSetIndex];

    for (int i = 0; i < simClothInstance->m_instanceCollidables.getSize(); i++)
    {
        hclCollidable* collidable = simClothInstance->m_instanceCollidables[i];
        const hkMatrix4f& boneTransform = transformSet->m_transforms[simClothData->m_collidableTransformMap.m_transformIndices[i]];

        hkMatrix4f worldFromCollidable;
        worldFromCollidable.setMulAffine(boneTransform, simClothData->m_collidableTransformMap.m_offsets[i]);
        worldFromCollidable.get(collidable->m_transform);
        collidable->m_linearVelocity.setZero();
        collidable->m_angularVelocity.setZero();
    }
}
}   // namespace f4m_141dde0d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dde3c0
// hclCharacterUtils::resetPreviousTransferMotionTransform   hclcharacterutils.cpp:283
namespace f4m_141dde3d0 {
struct SourceData_141dde3d0 {
    __m128 unk00;                     
    __m128 unk10;                     
    __m128 unk20;                     
    __m128 unk30;                     
};

struct Target_141dde3d0 {
    uint8_t unk00[0x120];             
    SourceData_141dde3d0 data;        
};

struct FlagResult_141dde3d0 {
    uint8_t unk00[0x1e];              
    uint8_t allowed;                  
};

struct ErrorContext_141dde3d0 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    char message[0x200];              
};

extern char DAT_142e45f50[];

FlagResult_141dde3d0* hclSimClothInstance_getSimulationInfo(Target_141dde3d0* target);
void hkErrStream_ctor(ErrorContext_141dde3d0* context, char* message, uint32_t capacity);
void hkOstream_op_shift_left(ErrorContext_141dde3d0* context, const char* text);
void hkError_messageWarning(uint32_t id, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(ErrorContext_141dde3d0* context);

void hclCharacterUtils_resetPreviousTransferMotionTransform(Target_141dde3d0* target, const SourceData_141dde3d0* data)
{
    if (hclSimClothInstance_getSimulationInfo(target)->allowed) {
        target->data = *data;
        return;
    }

    ErrorContext_141dde3d0 context;
    hkErrStream_ctor(&context, context.message, 0x200);
    hkOstream_op_shift_left(&context, DAT_142e45f50);
    hkError_messageWarning(0x763ab3b, context.message, "Utilities\\Character\\hclCharacterUtils.cpp", 0x122);
    hkErrStream_dtor(&context);
}
}   // namespace f4m_141dde3d0

// @f4 0x141dde480
// hclCharacterUtils::resetPreviousTransferMotionTransform   hclcharacterutils.cpp:295
namespace f4m_141dde490 {
struct hkOstream_141dde490
{
    char reserved[0x20];
};

void hkErrStream_ctor(hkOstream_141dde490* stream, char* buffer, int size) throw();
hkOstream_141dde490* hkOstream_op_shift_left(hkOstream_141dde490* stream, const char* text) throw();
void hkError_messageWarning(uint32_t id, const char* message, const char* file, int line) throw();
void hkErrStream_dtor(hkOstream_141dde490* stream) throw();

extern const char DAT_142e45f50[];

struct Info_141dde490
{
    char pad00[0x1e];
    char flag;                      // 0x1e
};

struct Node_141dde490
{
    char pad00[0x150];
    int32_t index;                  // 0x150
    int32_t subIndex;               // 0x154
};

struct Entry_141dde490
{
    char pad00[0x10];
    char* items;                    // 0x10
};

struct Input_141dde490
{
    char pad00[0x10];
    Node_141dde490* node;           // 0x10
    char pad18[0x120 - 0x18];
    char target[1];                 // 0x120
};

Info_141dde490* hclSimClothInstance_getSimulationInfo(Input_141dde490* input);
void hkTransformf_set4x4ColumnMajor(void* target, void* item);

struct Owner_141dde490
{
    char pad00[0x40];
    Entry_141dde490** entries;      // 0x40

    void hclCharacterUtils_resetPreviousTransferMotionTransform_2(Input_141dde490* input);
};

void Owner_141dde490::hclCharacterUtils_resetPreviousTransferMotionTransform_2(Input_141dde490* input)
{
    if (hclSimClothInstance_getSimulationInfo(input)->flag)
    {
        Node_141dde490* node = input->node;
        hkTransformf_set4x4ColumnMajor(input->target, entries[node->index]->items + (int64_t)node->subIndex * 64);
    }
    else
    {
        char buffer[0x200];
        hkOstream_141dde490 stream;
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkOstream_op_shift_left(&stream, DAT_142e45f50);
        hkError_messageWarning(0x763ab3b, buffer, "Utilities\\Character\\hclCharacterUtils.cpp", 0x134);
        hkErrStream_dtor(&stream);
    }
}
}   // namespace f4m_141dde490

// @f4 0x141dde620
// hclCharacterUtils::getTransformSetTransformUsage   hclcharacterutils.cpp:314
namespace f4m_141dde630 {
// Looks up the current element (index at +0x18 into the table at +0x58 of the object at +0x10) and returns, as a
// Havok-style boolean, what hclCharacterUtils_getTransformSetTransformUsage answers for it with the other four arguments passed on.
struct hkBool
{
	char m_bool;

	hkBool() {}
	hkBool(bool a_value) { m_bool = static_cast<char>(a_value); }
	operator bool() const { return m_bool != 0; }
};

struct Element;

struct ElementTable
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Element** elements;
};

struct Cursor
{
	void* unk00;
	void* unk08;
	ElementTable* table;
	int32_t index;
};

hkBool hclCharacterUtils_getTransformSetTransformUsage(Element* a_element, void* a_first, void* a_second, void* a_third, void* a_fourth);

hkBool hclCharacterUtils_getTransformSetTransformUsage_2(Cursor* a_cursor, void* a_first, void* a_second, void* a_third, void* a_fourth)
{
	bool result = hclCharacterUtils_getTransformSetTransformUsage(a_cursor->table->elements[a_cursor->index], a_first, a_second, a_third, a_fourth);
	return result;
}
}   // namespace f4m_141dde630

// @f4 0x141ddeef0
// hclCharacterUtils::_teleport   hclcharacterutils.cpp:224
namespace f4m_141ddef00 {
struct Collidable {
    char pad0[0x20];
    hkTransformf m_transform; // +0x20..+0x5f
    hkVector4f m_linearVel;   // +0x60
    hkVector4f m_angularVel;  // +0x70
};

struct ConstraintSet {
    char pad0[0x18];
    int m_type; // +0x18
};

struct ConstraintEntry {
    int m_index;
    struct State {
        char pad0[0x10];
        hkTransformf m_transform; // +0x10
    }* m_state;
};

struct SimClothData {
    char pad0[0x40];
    hkUint32 m_numParticles; // +0x40
    char pad44[0x74];
    hkArray<ConstraintSet*> m_constraintSets; // +0xb8, size +0xc0
};

class hclSimClothInstance {
public:
    char pad0[0x10];
    SimClothData* m_data; // +0x10
    hkArray<hkVector4f> m_positions;     // +0x18..+0x27
    hkArray<hkVector4f> m_prevPositions; // +0x28..+0x37
    char pad38[0x78];
    hkArray<ConstraintEntry> m_constraintEntries; // +0xb0, size +0xb8
    char padc0[0x10];
    hkArray<Collidable*> m_collidables; // +0xd0, size +0xd8
    char pade0[0x40];
    hkTransformf m_worldFromSimCloth; // +0x120

    ConstraintEntry::State* findState(int idx) {
        for (int i = 0; i < m_constraintEntries.getSize(); ++i) {
            if (m_constraintEntries[i].m_index == idx) {
                return m_constraintEntries[i].m_state;
            }
        }
        return 0;
    }

    void hclCharacterUtils_teleport(const hkQsTransformf& xform, hkBool transformCollidables);
};

void hclSimClothInstance::hclCharacterUtils_teleport(const hkQsTransformf& xform, hkBool transformCollidables) {
    hkUint32 numParticles = m_data->m_numParticles;
    for (hkUint32 i = 0; i < numParticles; ++i) {
        m_positions[i].setTransformedPos(xform, m_positions[i]);
        m_prevPositions[i].setTransformedPos(xform, m_prevPositions[i]);
    }
    m_worldFromSimCloth.setMul(xform, m_worldFromSimCloth);

    for (int i = 0; i < m_data->m_constraintSets.getSize(); ++i) {
        const ConstraintSet* cs = m_data->m_constraintSets[i];
        if (cs->m_type == 6) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(xform, st->m_transform);
        } else if (cs->m_type == 0x11) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(xform, st->m_transform);
        }
    }

    if (transformCollidables) {
        hkTransformf xformT;
        {
            hkFloat32 mat[16];
            xform.get4x4ColumnMajor(mat);
            xformT.set4x4ColumnMajor(mat);
        }

        for (int i = 0; i < m_collidables.getSize(); ++i) {
            Collidable* c = m_collidables[i];
            hkTransformf oldT;
            oldT = c->m_transform;
            c->m_transform.setMul(xformT, oldT);
            c->m_linearVel.setRotatedDir(xform.m_rotation, c->m_linearVel);
            c->m_angularVel.setRotatedDir(xform.m_rotation, c->m_angularVel);
        }
    }
}
}   // namespace f4m_141ddef00

// @f4 0x141ddf220
// hkMatrix4f::setMulAffine   hkmatrix4f.inl:353
namespace f4m_141ddf230 {
// src: PC_PDB_2019 0x141ddf230
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkMatrix4f::*force_emit)(const hkMatrix4f&, const hkMatrix4f&) = &hkMatrix4f::setMulAffine;
}   // namespace f4m_141ddf230
