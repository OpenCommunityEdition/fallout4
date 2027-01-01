#include "f4_common.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141d2ed00
// BSVisit::TraverseScenegraphGeometries<<lambda_4716c5ec0df63c0c0027c3cea10cc820> >   bsnodevisitation.h:130
namespace f4m_141d2ed10 {
namespace BSVisit {
enum BSVisitControl { Continue = 0, Stop = 1 };
}

struct Visitor {
    int32_t* counter;
    BSVisit::BSVisitControl operator()(struct BSGeometry* geom);
};

struct BSGeometry {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* GetGeometryData();
};

struct NiAVObject;
struct NiNode {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
    NiAVObject* GetAt(uint32_t i) const { return children[i]; }
};

struct NiAVObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual BSGeometry* IsGeometry();
};

BSVisit::BSVisitControl Visitor::operator()(BSGeometry* geom) {
    if (geom->GetGeometryData()) ++(*counter);
    return BSVisit::Continue;
}BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries(NiAVObject* apAVObject, Visitor& visitor) {
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            result = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->count;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i) {
                    result = BSVisit_TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d2ed10
