#pragma once

class hkpEntity;
class hkpLinkedCollidable;
class hkpSimulationIsland;
struct hkpAgentNnEntry;
struct hkpCollisionInput;
struct hkpProcessCollisionInput;

class hkpWorldAgentUtil {
public:
    static hkpAgentNnEntry *addAgent(hkpLinkedCollidable *, hkpLinkedCollidable *, const hkpProcessCollisionInput &);
    static void removeAgent(hkpAgentNnEntry *);
    static void removeAgentAndItsToiEvents(hkpAgentNnEntry *);
    static hkpSimulationIsland *getIslandFromAgentEntry(hkpAgentNnEntry *, hkpSimulationIsland *, hkpSimulationIsland *);
    static void updateEntityShapeCollectionFilter(hkpEntity *, hkpCollisionInput &);
    static void invalidateTim(hkpEntity *, const hkpCollisionInput &);
    static void warpTime(hkpSimulationIsland *, float, float, const hkpCollisionInput &);
};
