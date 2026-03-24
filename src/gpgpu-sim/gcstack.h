typedef double global_cycle;
typedef long long local_cycle;

struct gcstack_global
{
    global_cycle base = 0;
    global_cycle idle = 0;
    global_cycle sync = 0;
    global_cycle control = 0;
    global_cycle mem_data = 0;
    global_cycle com_data = 0;
    global_cycle mem_struct = 0;
    global_cycle com_struct = 0;

    global_cycle tmp_struct = 0;
};

struct gcstack_local_issue
{
    local_cycle base = 0;
    local_cycle idle = 0;
    local_cycle sync = 0;
    local_cycle control = 0;
    local_cycle mem_data = 0;
};

struct gcstack_local_execute
{
    local_cycle mem_struct = 0;
    local_cycle com_struct = 0;
};
