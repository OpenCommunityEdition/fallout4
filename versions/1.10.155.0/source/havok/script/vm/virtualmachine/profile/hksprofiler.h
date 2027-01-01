#pragma once

namespace hkbInternal {

namespace hks {

namespace Profiler {

enum ProfGCPhases {
    GC_Starting,
    GC_MainStateMarking,
    GC_VisitStack,
    GC_GreyStack,
    GC_SafeValue,
    GC_LuaPlus,
    GC_StateStacks,
    GC_CompilerDataStructures,
    GC_StructProtos,
    GC_ProcessCoroutines,
    GC_CleanWeakTables,
    GC_UserdataFinalization,
    GC_ProcessInternList,
    GC_Sweeping,
    GC_Finished,
    NumProGCPhases,
};

}  // namespace Profiler

}  // namespace hks

}  // namespace hkbInternal
