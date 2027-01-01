#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"

hclBendLinkConstraintSet::Link::Link() : m_particleA(0), m_particleB(0), m_bendMinLength(0.0f), m_stretchMaxLength(0.0f), m_bendStiffness(1.0f), m_stretchStiffness(1.0f) {}
