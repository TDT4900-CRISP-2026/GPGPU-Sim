

#include <cstddef>
#include <unordered_map>

#define GCSTACK gcstack_stall_t
#define GCSTACK_GLOBAL_KERNEL gcstack_kernel_t
#define GCSTACK_SHADER_CORE gcstack_shader_core_t
#define GCSTACK_DEBUG gcstack_shader_core_debug_t
#define GCSTACK_ISSUE gcstack_shader_core_issue_t
#define GCSTACK_EXECUTE gcstack_shader_core_execute_t



typedef double global_cycle;
typedef long long local_cycle;

/**
 * Event-types which are measured in GCStack.
*/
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
    STRUCTURAL_HAZARD_COMPUTE,  // No available ALU units.
    NO_STALL                    // Did not stall (base).
};



struct GCSTACK_SHADER_CORE;
struct GCSTACK_DEBUG;
struct GCSTACK_ISSUE;
struct GCSTACK_EXECUTE;

/**
 * A kernel-instance holds a map of GCStack-data objects for each shader-core
 * which partakes in the execution of the kernel.
 * It is indexed by the ID of the shader-core: m_sid (unsigned)
 * Points towards the GCStack-data for the shader-core: GCSTACK_SHADER_CORE (struct)
*/
typedef std::unordered_map<unsigned, GCSTACK_SHADER_CORE> GCSTACK_GLOBAL_KERNEL;

/**
 * Holds GCStack-data measured for a shader-core on a given kernel.
*/
struct GCSTACK_SHADER_CORE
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

    global_cycle finished = 0;       // Warp is complete and no writes pending in scoreboard.
    global_cycle empty_ibuf = 0;    // Instruction-buffer is empty.
    global_cycle last_ins = 0;      // Warp is complete but the scoreboard has pending pending writes.

    global_cycle issue_tot_struct = 0;      // Structural hazards in ISSUE-stage.
    global_cycle execute_tot_struct = 0;    // Structural hazards in EXECUTE-stage.

    unsigned kernel_uid;
};


/**
 * GCStack-measurement for debug-purposes.
*/
struct GCSTACK_DEBUG
{
    global_cycle issue_kernel_not_null = 0;     // ISSUE-stage runs a kernel.
    global_cycle execute_kernel_not_null = 0;   // EXECUTE-stage runs a kernel.
    global_cycle issue_n_warp_slots_null = 0;   // Warp-slots is set to 0 in ISSUE-stage.
    global_cycle execute_n_warp_slots_null = 0; // Warp-slots is set to 0 in EXECUTE-stage.

    global_cycle execute_mem_struct = 0;            // Unscaled num of structural hazards on LD/ST units.
    global_cycle execute_com_struct = 0;            // Unscaled num of structural hazards on ALU units.
    global_cycle execute_inst_was_issued = 0;       // Unscaled num of cycles where EXECUTE issued.
    global_cycle execute_inst_was_not_issued = 0;   // Unscaled num of cycles where EXECUTE did not issue.
};


/**
 * Holds temporary GCStack-data measured from the warp-scheduler in the
 * ISSUE-stage in a given cycle.
*/
struct GCSTACK_ISSUE
{
    local_cycle base = 0;           // Active cycles.
    local_cycle idle = 0;           // Cycles with no valid warp or empty ibuffer.
    local_cycle sync = 0;           // Cycles waiting at barrier.
    local_cycle control = 0;        // Cycles with control hazards.
    local_cycle mem_data = 0;       // Cycles waiting for memory operation to finish.
    local_cycle com_data = 0;       // Cycles waiting for long computatino to finish.
    global_cycle tot_struct = 0;    // Total structural hazards.
    local_cycle finished = 0;        // Cycles where the warp has completed.
    local_cycle empty_ibuf = 0;     // Cycles with empty instruction-buffer.
    local_cycle last_ins = 0;       // Cycles where the warp is complete but the scoreboard has pending pending writes.
};


/**
 * Holds temporary GCStack-data measured from the EXECUTE-stage in a given cycle.
*/
struct GCSTACK_EXECUTE
{
    local_cycle mem_struct = 0; // Cycles with no available LD/ST unit.
    local_cycle com_struct = 0; // Cycles with no available ALU unit.
    local_cycle tot_struct = 0; // Total number of cycles with structural hazards.
};
