#include <math.h>
#include "bsmain/xinisetting.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bsmeshcombiner.h"
#include "bsshader/bsmeshlodtrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);

namespace {

BSFixedString MarkerName("EditorMarker");

}  // namespace

void BSMeshCombiner::AddLODTriShape(BSMeshLODTriShape *apShape, bool abPreserveMarkers, BSLeafAnimNode *apRootLeafAnim) {
    unsigned int addindex = -1;
    unsigned short uioffset = 0;
    unsigned int l = 0;
    while (l < 3) {
        unsigned int uicount = apShape->QNumPrimitivesAtLevel(l);
        if (uicount)
            AddTriShape(apShape, abPreserveMarkers, uioffset, uicount, l, apRootLeafAnim, &addindex);
        unsigned short c = uicount;
        c += c * 2;
        uioffset += c;
        ++l;
    }
}

bool BSMeshCombiner::CanCombine(BSTriShape *apShape0, BSTriShape *apShape1) {
    unsigned __int64 a = apShape0->GetVertexDesc();
    unsigned __int64 b = apShape1->GetVertexDesc();
    bool bflagsMatch = a == b;
    bool bvertexDescsMatch = MaterialsCompatible(apShape0, apShape1);
    if (bflagsMatch && bvertexDescsMatch) {
        BSShaderProperty *p = static_cast<BSShaderProperty *>(apShape0->QProperty(1));
        BSShaderProperty *pShaderProperty = static_cast<BSShaderProperty *>(apShape1->QProperty(1));
        unsigned __int64 uiValue = p->QFlags();
        unsigned __int64 uiOtherValue = pShaderProperty->QFlags();
        unsigned __int64 diff = uiValue ^ uiOtherValue;
        if (!(diff & 0xFFFFFDFFFFFFFFFF))
            return true;
    }
    return false;
}

bool BSMeshCombiner::CanCombine(BSLeafAnimNode *apNode, float afReferenceAmplitude, float afFrequency) {
    return fabs(apNode->QFrequency() - afFrequency) <= 0.0001f && fabs(apNode->QReferenceAmplitude() - afReferenceAmplitude) <= 0.0001f;
}
