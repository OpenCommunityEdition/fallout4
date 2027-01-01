#include "bsshader/bsfadenode.h"
#include "bsshader/bsfadenodeculler.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

void BSFadeNodeCuller::Process(const NiCamera *apCamera, NiAVObject *apAVObject, NiVisibleArray *apVisibleArray) {
    m_pkCamera = apCamera;
}

void BSFadeNodeCuller::Process(NiAVObject *apObject) {
    if (apObject->QTopFadeNode()) {
        BSFadeNode *pn = apObject->IsFadeNode();
        if (pn) {
            pn->SetPreProcessedNode(true);
            const NiBound &bound = pn->GetWorldBound();
            unsigned int i = 0;
            for (; i < 6; ++i) {
                if (m_kPlanes.GetPlane(i).Distance(bound.GetCenter()) <= -bound.GetRadius())
                    break;
            }
            pn->SetNotVisible(i != 6);
        } else {
            return;
        }
    } else {
        return;
    }
}
