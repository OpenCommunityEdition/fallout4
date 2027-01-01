#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"

hclBendStiffnessConstraintSet::Link::Link() : m_weightA(0.0f), m_weightB(0.0f), m_weightC(0.0f), m_weightD(0.0f), m_bendStiffness(1.0f), m_restCurvature(0.0f), m_particleA(0), m_particleB(0), m_particleC(0), m_particleD(0) {}
