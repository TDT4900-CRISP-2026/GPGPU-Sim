

#include <cstddef>

#define GCSTACK gcstack_stall_t
#define GCSTACK_GLOBAL gcstack_global
#define GCSTACK_DEBUG gcstack_debug_t
#define GCSTACK_ISSUE gcstack_local_issue
#define GCSTACK_EXECUTE gcstack_local_execute



typedef double global_cycle;
typedef long long local_cycle;

enum GCSTACK
{
    IDLE_WARP,                  // Invalid warp or empty ibuffer.
    FINISHED_EXECUTION,         // Warp has finished execution.
    EMPTY_IBUFFER,              // The instruction buffer is empty.
    LAST_INSTRUCTION,           // Last instruction is about to complete.
    SYNCHRONIZATION,            // Waiting at a barrier.
    CONTROL_HAZARD,             // Incorrect branch.
    MEMORY_OPERATION,           // Waiting on load/store operation.
    LONG_COMPUTATION,           // Waiting for results of computation.
    STRUCTURAL_HAZARD,          // No available functional units.
    STRUCTURAL_HAZARD_MEMORY,   // No available LD/ST units.
    STRUCTURAL_HAZARD_COMPUTE,  // No available ALLU units.
    NO_STALL
};



struct GCSTACK_GLOBAL
{
    global_cycle tot = 0;           // Total cycles.
    global_cycle base = 0;          // Productive cycles.
    global_cycle idle = 0;          // Empty pipeline.
    global_cycle sync = 0;          // Barrier synchronization.
    global_cycle control = 0;       // Control hazards.
    global_cycle mem_data = 0;      // Data hazards on LD/ST operations.
    global_cycle com_data = 0;      // Data hazards on long computations.
    global_cycle mem_struct = 0;    // Structural hazards on LD/ST units.
    global_cycle com_struct = 0;    // Structural hazards on ALU units.

    global_cycle finished = 0;
    global_cycle empty_ibuf = 0;
    global_cycle last_ins = 0;

    global_cycle issue_tot_struct = 0;
    global_cycle execute_tot_struct = 0;
};

struct GCSTACK_DEBUG
{
    global_cycle execute_kernel_not_null = 0;
    global_cycle issue_kernel_not_null = 0;
    global_cycle execute_n_warp_slots_null = 0;
    global_cycle issue_n_warp_slots_null = 0;

    global_cycle execute_mem_struct = 0;
    global_cycle execute_com_struct = 0;
    global_cycle execute_inst_was_issued = 0;
    global_cycle execute_inst_was_not_issued = 0;
};


struct GCSTACK_ISSUE
{
    local_cycle base = 0;       // Active cycles.
    local_cycle idle = 0;       // Cycles with no valid warp or empty ibuffer.
    local_cycle sync = 0;       // Cycles waiting at barrier.
    local_cycle control = 0;    // Cycles with control hazards.
    local_cycle mem_data = 0;   // Cycles waiting for memory operation to finish.
    local_cycle com_data = 0;   // Cycles waiting for long computatino to finish.
    global_cycle tot_struct = 0;    // Total structural hazards.

    local_cycle finished = 0;
    local_cycle empty_ibuf = 0;
    local_cycle last_ins = 0;
};


struct GCSTACK_EXECUTE
{
    local_cycle mem_struct = 0; // Cycles with no available LD/ST unit.
    local_cycle com_struct = 0; // Cycles with no available ALU unit.

    local_cycle tot_struct = 0;
};
