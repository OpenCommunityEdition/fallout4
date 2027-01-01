#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1428c4440
// <lambda_c9393e93558ea2c7bf6b6a09102769fd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428c4450 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_c9393e93_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428c4450

// @f4 0x1428c44d0
// <lambda_f3711cc4feaee89a9e58f7ade062ca32>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428c44e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f3711cc4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c44e0

// @f4 0x1428c44f0
// <lambda_f3711cc4feaee89a9e58f7ade062ca32>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428c4500 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f3711cc4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c4500

// @f4 0x1428c4580
// DirectX::XMMATRIX::operator*=   directxmathmatrix.inl:3046
namespace f4m_1428c4590 {
struct Matrix_1428c4590 {
    __m128 rows[4];
};
Matrix_1428c4590* DirectX_XMMatrixMultiply(Matrix_1428c4590* result, const Matrix_1428c4590* a, const void* b);

// Replaces the matrix with DirectX_XMMatrixMultiply's product of it and b.
Matrix_1428c4590* DirectX_XMMATRIX_op_multiply(Matrix_1428c4590* matrix, const void* b)
{
    Matrix_1428c4590 product;
    *matrix = *DirectX_XMMatrixMultiply(&product, matrix, b);
    return matrix;
}
}   // namespace f4m_1428c4590

// @f4 0x142b4fa70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4fa80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b4fa80

// @f4 0x142c0b7b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0b7c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0b7c0
