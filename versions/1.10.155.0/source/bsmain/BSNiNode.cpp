#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cd4650
// BSNiNode::CreateClone   bsninode.cpp:128
namespace f4m_141cd4660 {
// Engine globals and helpers used by this function.
extern "C" {
    extern int   DAT_1438cce00;
    extern char  DAT_1438cc980;
    extern char  DAT_142e312a8;   // ??_7BSNiNode@@6B@  (src: RTTI)
    void  MemoryManager_UpdateInitState(void* guard, int* state);
    void* MemoryManager_Allocate(void* allocator, unsigned int size, unsigned int align, bool flag);
    void  NiNode_ctor(void* object, int arg);
    void  NiNode_CopyMembers(void* self, void* child, void* arg);
}

// The node begins with its virtual-table pointer.  src: RTTI (??_7BSNiNode@@6B@)
struct BSNiNodeHeader {
    void* vtable;
};

// Vtable shape used for the virtual call at +0x198 (slot 51).  src: RTTI
struct BSNiNodeView {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
};

// BSNiNode virtual slot 26: allocate a node, initialise it and attach it.
// src: RTTI (BSNiNode vtable slot 26)
void* BSNiNode_CreateClone(void* self, void* arg) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x140, 0x10, true);
    void* node;
    if (mem) {
        NiNode_ctor(mem, 0);
        ((BSNiNodeHeader*)mem)->vtable = &DAT_142e312a8;
        node = mem;
    } else {
        node = 0;
    }

    NiNode_CopyMembers(self, node, arg);
    ((BSNiNodeView*)node)->slot51();
    return node;
}
}   // namespace f4m_141cd4660

// @f4 0x141cd46f0
// BSNiNode::CopyMembers   bsninode.cpp:143
namespace f4m_141cd4700 {
void NiNode_CopyMembers();

void BSNiNode_CopyMembers(void)
{
    NiNode_CopyMembers();
    return;
}
}   // namespace f4m_141cd4700

// @f4 0x141cd4700
// BSNiNode::BSNiNode   bsninode.cpp:25
namespace f4m_141cd4710 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142e312a8[];
void NiNode_ctor(Object*, unsigned int);

Object* BSNiNode_ctor(Object* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = DAT_142e312a8;
	return apThis;
}
}   // namespace f4m_141cd4710

// @f4 0x141cd4a10
// BSNiNode::~BSNiNode   bsninode.cpp:118
namespace f4m_141cd4a20 {
struct DispatchObject141cd4a20 { const void* dispatch; };
extern const char DAT_142e312a8[];
void NiNode_dtor(DispatchObject141cd4a20* self);

void BSNiNode_dtor(DispatchObject141cd4a20* self)
{
    self->dispatch = DAT_142e312a8;
    NiNode_dtor(self);
}
}   // namespace f4m_141cd4a20

// @f4 0x141cd4a30
// BSNiNode::SetNewName   bsninode.cpp:153
namespace f4m_141cd4a40 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {};
class NiTimeController;
class NiExtraDataContainer;
template<class T> class NiPointer { public: T* m_pObject; };
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class BSNiNode {
public:
    static void SetNewName(NiNode* apNode, const char* apAppend);
};
const char* BSFixedString_QString(const BSFixedString* name);

// src: PC_PDB_2019 0x141cd4a40
void BSNiNode::SetNewName(NiNode* apNode, const char* apAppend)
{
    const char* name = BSFixedString_QString(&apNode->m_kName);
    size_t nameLength;
    if (name) nameLength = static_cast<unsigned int>(strlen(name)); else nameLength = 0;
    size_t size = nameLength + strlen(apAppend) + 1;
    char* newName = static_cast<char*>(MemoryManager::Instance().Allocate(size, 0, false));
    if (name) strcpy_s(newName, size, name);
    strcat_s(newName, size, apAppend);
}
}   // namespace f4m_141cd4a40

// @f4 0x141cd4af0
// BSNiNode::`scalar deleting destructor'
namespace f4m_141cd4b00 {
extern const void* const DAT_142e312a8[];
void NiNode_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSNiNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSNiNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e312a8;
    NiNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd4b00

// @f4 0x141cd4b50
// BSNiNode::GetRTTI   bsninode.h:31
namespace f4m_141cd4b60 {
struct NiRTTI;
extern const NiRTTI BSNiNode_ms_RTTI;

class BSNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSNiNode::GetRTTI() const
{
    return &BSNiNode_ms_RTTI;
}
}   // namespace f4m_141cd4b60

// @f4 0x142af4cd0
// `dynamic initializer for 'BSNiNode::ms_RTTI''   bsninode.cpp:17
namespace f4m_142af4ce0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiNode type by name.  src: STRING "BSNiNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNiNode_ms_RTTI, "BSNiNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142af4ce0
