#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"

const hclClothData *hclTransformSetUsageTracker::getClothData() const {
    return m_clothData;
}
