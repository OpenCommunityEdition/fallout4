#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428a24a0
// BSCombinedNode::BSCombinedNode   bscombinednode.cpp:25
namespace f4m_1428a24b0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_14309ae98[];
void NiNode_ctor(Object*, unsigned int);

Object* BSCombinedNode_ctor(Object* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = DAT_14309ae98;
	return apThis;
}
}   // namespace f4m_1428a24b0

// @f4 0x1428a24f0
// BSCombinedNode::UpdateDownwardPass   bscombinednode.cpp:35
namespace f4m_1428a2500 {
struct Scratch_1428a2500 {
    void* value;
};
void* BSVisit_TraverseScenegraphGeometries(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries with a scratch output it does not read back.
void* BSCombinedNode_UpdateDownwardPass(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return BSVisit_TraverseScenegraphGeometries(object, &scratch, argument);
}
}   // namespace f4m_1428a2500

// @f4 0x1428a2510
// BSCombinedNode::UpdateSelectedDownwardPass   bscombinednode.cpp:48
namespace f4m_1428a2520 {
struct Scratch_1428a2500 {
    void* value;
};
void* BSVisit_TraverseScenegraphGeometries_2(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries_2 with a scratch output it does not read back.
void* BSCombinedNode_UpdateSelectedDownwardPass(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return BSVisit_TraverseScenegraphGeometries_2(object, &scratch, argument);
}
}   // namespace f4m_1428a2520

// @f4 0x1428a2530
// BSCombinedNode::UpdateRigidDownwardPass   bscombinednode.cpp:61
namespace f4m_1428a2540 {
struct Scratch_1428a2500 {
    void* value;
};
void* BSVisit_TraverseScenegraphGeometries_3(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls BSVisit_TraverseScenegraphGeometries_3 with a scratch output it does not read back.
void* BSCombinedNode_UpdateRigidDownwardPass(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return BSVisit_TraverseScenegraphGeometries_3(object, &scratch, argument);
}
}   // namespace f4m_1428a2540

// @f4 0x1428a2550
// <lambda_92e4693626099b75350a1a4e27dbc911>::operator()   bscombinednode.cpp:37
namespace f4m_1428a2560 {
class Object_1428a2560 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t lambda_92e46936_op_call(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2560

// @f4 0x1428a2570
// <lambda_92e4693626099b75350a1a4e27dbc911>::<helper_func_cdecl>   bscombinednode.cpp:41
namespace f4m_1428a2580 {
class Object_1428a2580 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t lambda_92e46936(Object_1428a2580* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2580

// @f4 0x1428a25a0
// <lambda_47e356581107be0853a480eaee2dbbd5>::operator()   bscombinednode.cpp:50
namespace f4m_1428a25b0 {
class Object_1428a2560 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t lambda_47e35658_op_call(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a25b0

// @f4 0x1428a25c0
// <lambda_47e356581107be0853a480eaee2dbbd5>::<helper_func_cdecl>   bscombinednode.cpp:54
namespace f4m_1428a25d0 {
// Forwards to the handler in the fifty-second virtual slot of the object's table.
typedef void (*NotifyHandler)(void* self);

unsigned int lambda_47e35658(void* self)
{
	(*reinterpret_cast<NotifyHandler*>(*reinterpret_cast<char**>(self) + 0x198))(self);
	return 0;
}
}   // namespace f4m_1428a25d0

// @f4 0x1428a25f0
// <lambda_aa06b2d00b476c8c818b804b7f9cb66b>::operator()   bscombinednode.cpp:63
namespace f4m_1428a2600 {
class Object_1428a2560 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t lambda_aa06b2d0_op_call(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2600

// @f4 0x1428a2610
// <lambda_aa06b2d00b476c8c818b804b7f9cb66b>::<helper_func_cdecl>   bscombinednode.cpp:67
namespace f4m_1428a2620 {
class Object_1428a2580 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t lambda_aa06b2d0(Object_1428a2580* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2620

// @f4 0x1428a2640
// BSVisit::TraverseScenegraphGeometries<<lambda_47e356581107be0853a480eaee2dbbd5> >   bsnodevisitation.h:130
namespace f4m_1428a2650 {
struct NiNode_1428a2650;
struct BSGeom_1428a2650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a2650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a2650* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a2650* IsGeometry();
};
struct NiNode_1428a2650 : public NiAVObject_1428a2650 {
    uint8_t pad08[0x120];
    NiAVObject_1428a2650** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a2650 {

    uint32_t operator()(BSGeom_1428a2650* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2650
uint32_t Traverse_1428a2650(NiAVObject_1428a2650* obj, Functor_1428a2650& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a2650* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a2650* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a2650* child = node->children[i];
                    res = Traverse_1428a2650(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a2650

// @f4 0x1428a2700
// BSVisit::TraverseScenegraphGeometries<<lambda_92e4693626099b75350a1a4e27dbc911> >   bsnodevisitation.h:130
namespace f4m_1428a2710 {
struct NiNode_1428a2710;
struct BSGeom_1428a2710 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a2710 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a2710* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a2710* IsGeometry();
};
struct NiNode_1428a2710 : public NiAVObject_1428a2710 {
    uint8_t pad08[0x120];
    NiAVObject_1428a2710** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a2710 {

    uint32_t operator()(BSGeom_1428a2710* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2710
uint32_t Traverse_1428a2710(NiAVObject_1428a2710* obj, Functor_1428a2710& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a2710* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a2710* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a2710* child = node->children[i];
                    res = Traverse_1428a2710(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a2710

// @f4 0x1428a27c0
// BSVisit::TraverseScenegraphGeometries<<lambda_aa06b2d00b476c8c818b804b7f9cb66b> >   bsnodevisitation.h:130
namespace f4m_1428a27d0 {
struct NiNode_1428a27d0;
struct BSGeom_1428a27d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a27d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a27d0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a27d0* IsGeometry();
};
struct NiNode_1428a27d0 : public NiAVObject_1428a27d0 {
    uint8_t pad08[0x120];
    NiAVObject_1428a27d0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a27d0 {

    uint32_t operator()(BSGeom_1428a27d0* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a27d0
uint32_t Traverse_1428a27d0(NiAVObject_1428a27d0* obj, Functor_1428a27d0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a27d0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a27d0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a27d0* child = node->children[i];
                    res = Traverse_1428a27d0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a27d0

// @f4 0x1428a2880
// BSCombinedNode::`scalar deleting destructor'
namespace f4m_1428a2890 {
extern const void* const DAT_14309ae98[];
void NiNode_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSCombinedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSCombinedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_14309ae98;
    NiNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_1428a2890
