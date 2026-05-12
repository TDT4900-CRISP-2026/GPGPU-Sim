

#include <cstddef>
#include <unordered_map>
#include <vector>

#define GCSTACK_EVENT gcstack_event_t
#define GCSTACK_EVENT_ENTRY gcstack_event_entry_t
#define GCSTACK_GLOBAL_KERNEL gcstack_kernel_t
#define GCSTACK_STALL_EVENT_VECTOR gcstack_stall_event_vector_t
#define GCSTACK_SHADER_CORE_KERNEL gcstack_shader_core_kernel_t
#define GCSTACK_LOCAL gcstack_local_t
#define GCSTACK_DEBUG gcstack_shader_core_debug_t




typedef double global_cycle;
typedef long long local_cycle;

class kernel_info_t;
class shader_core_ctx;

/**
 * Event-types which are measured in GCStack.
*/
enum GCSTACK_EVENT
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
    NO_STRUCTURAL_HAZARD,       // No structural hazard in EX-stage.
    NO_STALL                    // Did not stall (base).
};


struct GCSTACK_EVENT_ENTRY
{
    GCSTACK_EVENT event;
    kernel_info_t *kernel;
};



// struct GCSTACK_SHADER_CORE;
struct GCSTACK_SHADER_CORE_KERNEL;
struct GCSTACK_DEBUG;
struct GCSTACK_LOCAL;

/**
 * A kernel-instance holds a map of GCStack-data objects for each shader-core
 * which partakes in the execution of the kernel.
 * It is indexed by the ID of the shader-core: m_sid (unsigned)
 * Points towards the GCStack-data for the shader-core: GCSTACK_SHADER_CORE_KERNEL (struct)
*/
typedef std::unordered_map<shader_core_ctx*, GCSTACK_SHADER_CORE_KERNEL> GCSTACK_GLOBAL_KERNEL;

typedef std::vector<GCSTACK_EVENT_ENTRY> GCSTACK_STALL_EVENT_VECTOR;



struct GCSTACK_SHADER_CORE_KERNEL
{
    global_cycle tot = 0;
    global_cycle base = 0;
    global_cycle idle = 0;
    global_cycle sync = 0;
    global_cycle control = 0;
    global_cycle mem_data = 0;
    global_cycle com_data = 0;
    global_cycle mem_struct = 0;
    global_cycle com_struct = 0;
    global_cycle finished = 0;
    global_cycle empty_ibuf = 0;
    global_cycle last_ins = 0;
    global_cycle issue_tot_struct = 0;
    global_cycle execute_tot_struct = 0;
    global_cycle debug_empty_cores = 0;
    global_cycle launch_latency = 0;

    unsigned n_warp_schedulers = 0;
    unsigned n_warps_from_kernel = 0;
    unsigned n_ins_from_kernel = 0;
    unsigned n_warps_in_shader_core = 0;
    unsigned n_ins_in_shader_core = 0;
    bool did_issue_something = false;
    std::size_t n_warp_slots = 0;
};





struct GCSTACK_LOCAL
{
    unsigned long base = 0;           // Active cycles.
    unsigned long tot = 0;            // Total cycles.

    unsigned long idle = 0;           // Cycles with no valid warp or empty ibuffer.
    unsigned long finished = 0;        // Cycles where the warp has completed.
    unsigned long last_ins = 0;       // Cycles where the warp is complete but the scoreboard has pending pending writes.
    unsigned long empty_ibuf = 0;     // Cycles with empty instruction-buffer.
    unsigned long sync = 0;           // Cycles waiting at barrier.
    unsigned long control = 0;        // Cycles with control hazards.
    unsigned long mem_data = 0;       // Cycles waiting for memory operation to finish.
    unsigned long com_data = 0;       // Cycles waiting for long computatino to finish.
    unsigned long tot_struct = 0;     // Total structural hazards.
    unsigned long mem_struct = 0;     // Cycles with no available LD/ST unit.
    unsigned long com_struct = 0;     // Cycles with no available ALU unit.
    unsigned long launch_latency = 0;
    unsigned long no_struct = 0;

    unsigned long issue_tot_struct = 0;
    unsigned long execute_tot_struct = 0;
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
