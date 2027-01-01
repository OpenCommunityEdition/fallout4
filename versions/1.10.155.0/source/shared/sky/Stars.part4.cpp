#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1406593d0
// Stars::LoadGeometry   stars.cpp:90
namespace f4m_1406593e0 {
// Stars geometry handle shared with the model database.
extern unsigned char DAT_1459dba38[];

// Releases the model handle before a new request. // src: PDB 1.10.155
extern void BSResource_RHandleType_op_assign(void* aHandle, void* aValue);

// BSModelDB::Request: filename, destination handle, arguments, full path flag. // src: PDB 1.10.155
extern void BSModelDB_Request(const char* aFilename, void* aHandle, void* aArgs, unsigned int aFullPath);

struct NiNode;

// SkyObject layout up to the root node pointer. // src: PDB 1.10.155
struct SkyObject
{
    void* VTable;
    NiNode* spRoot;
};

// Stars layout: the stars node follows the inherited root node. // src: PDB 1.10.155
struct Stars : SkyObject
{
    NiNode* spStars;
    float fAlpha;
};

// NiNode layout up to the object flags and the detach virtual. // src: PDB 1.10.155
struct NiNode
{
    void* VTable;
    char Reserved[0x100];
    unsigned __int64 Flags;
};

// Vtable slots used by NiNode for detaching a child. // src: PDB 1.10.155
struct NiNodeVTable
{
    char Slots[0x1E8];
    void (*DetachChild_2)(NiNode* aParent, NiNode* aChild);
};

// Arguments passed to the model database request. // src: PDB 1.10.155
// The request header zeroes one 64-bit word; the following flag byte is
// updated in place by the database request.
struct ModelRequestArgs
{
    unsigned __int64 eLODFadeMult;
};

struct ModelRequestFlags
{
    unsigned __int64 eLODFadeMult;
    unsigned char Flags;
};

// Stars::LoadGeometry // src: PDB 1.10.155
void Stars_LoadGeometry(Stars* aStars, const char* apFilename)
{
    if (apFilename != nullptr && *apFilename != 0)
    {
        BSResource_RHandleType_op_assign(DAT_1459dba38, nullptr);

        ModelRequestArgs args = {};
        ModelRequestFlags* request = (ModelRequestFlags*)&args;
        request->Flags = (request->Flags & 0xED) | 0x2D;

        BSModelDB_Request(apFilename, DAT_1459dba38, &args, 1);

        aStars->spRoot->Flags |= 0x20;

        NiNode* root = aStars->spRoot;
        NiNode* stars = aStars->spStars;
        ((NiNodeVTable*)root->VTable)->DetachChild_2(root, stars);
    }
    else
    {
        aStars->spRoot->Flags &= ~0x20ull;
    }
}
}   // namespace f4m_1406593e0

// @f4 0x142b716c0
// `anonymous namespace'::`dynamic atexit destructor for 'hStars''
namespace f4m_142b716d0 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x8b700];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458cd0a0;
extern void* DAT_1459dba38;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void destroy_hStars()
{
    void* pEntry = DAT_1459dba38;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 511;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 69856])[0].BSResource_EntryQueue_Push(pEntry);
        }
    }
}
}   // namespace f4m_142b716d0
