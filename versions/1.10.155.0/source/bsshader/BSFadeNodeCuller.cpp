#include "bsshader/bsfadenodeculler.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

void BSFadeNodeCuller::Process(const NiCamera *apCamera, NiAVObject *apAVObject, NiVisibleArray *apVisibleArray) {
    m_pkCamera = apCamera;
}
