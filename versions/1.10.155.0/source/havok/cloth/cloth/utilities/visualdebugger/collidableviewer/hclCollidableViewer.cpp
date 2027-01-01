#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/collidableviewer/hclcollidableviewer.h"
#include "havok/source/common/base/object/hksingleton.h"

namespace { const hkQsTransformf &getScaledIdentity(); }

void hclCollidableViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Cloth Collidables", create);
}

void hclCollidableViewer::step(float afValue) {}

void hclCollidableViewer::collidableAddedCallback(const hclCollidable *apHclCollidable) {
    collidableAddedWithTransform(apHclCollidable, getScaledIdentity());
}
