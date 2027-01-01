#include "havok/source/cloth/cloth/utilities/visualdebugger/collidableviewer/hclcollidableviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/geometryviewer/hclgeometryviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/particleradiusviewer/hclparticleradiusviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/simclothviewer/hclsimclothviewer.h"

void hclClothContext::registerAllClothProcesses() {
    hclCollidableViewer::registerViewer();
    hclSimParticlePositionViewer::registerViewer();
    hclSimNormalsViewer::registerViewer();
    hclSimStandardLinksViewer::registerViewer();
    hclSimStretchLinksViewer::registerViewer();
    hclSimBendLinksViewer::registerViewer();
    hclSimBendStiffnessViewer::registerViewer();
    hclSimVolumeTransformsViewer::registerViewer();
    hclParticleRadiusViewer::registerViewer();
    hclGeometryViewer::registerViewer();
}
