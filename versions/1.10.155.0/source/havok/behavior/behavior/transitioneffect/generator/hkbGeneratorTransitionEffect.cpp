#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"

hkbGenerator *hkbGeneratorTransitionEffect::getTransitionGenerator() const {
    return m_transitionGenerator;
}
