#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fb370
// BSNavmeshObstacleData::operator delete   bsnavmeshobstacledata.h:66
namespace f4m_1424fb380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSNavmeshObstacleData_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1424fb380

// @f4 0x1424fb450
// BSNavmeshObstacleData::`scalar deleting destructor'
namespace f4m_1424fb460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshObstacleData_dtor(void*, int);

void* BSNavmeshObstacleData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshObstacleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1424fb460

// @f4 0x142b3a600
// `anonymous namespace'::`dynamic initializer for 'OBSTACLE_MIN_ANGLE_DELTA''   bsnavmeshobstacledata.cpp:29
namespace f4m_142b3a610 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float OBSTACLE_MIN_ANGLE_DELTA_f;

void init_OBSTACLE_MIN_ANGLE_DELTA()
{
	OBSTACLE_MIN_ANGLE_DELTA_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b3a610
