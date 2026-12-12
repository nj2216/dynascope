#include "client_common.h"
#include "dr_ir_utils.h"

static uint64_t taken_branches = 0;
static uint64_t not_taken_branches = 0;
static void *lock;
static file_t out;

static void hit(app_pc branch_pc, app_pc target_pc, bool taken) {
    dr_mutex_lock(lock);
    if (taken)
        ++taken_branches;
    else
        ++not_taken_branches;
    dr_mutex_unlock(lock);
}

static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in) && instr_is_cbr(in))
        dr_insert_cbr_instrumentation(dc, bb, in, (void *)hit);
    return DR_EMIT_DEFAULT;
}

static void exit_event(void) {
    dr_fprintf(out, "metric,value\n");
    dr_fprintf(out, "conditional_branches_taken,%llu\n", (unsigned long long)taken_branches);
    dr_fprintf(out, "conditional_branches_not_taken,%llu\n", (unsigned long long)not_taken_branches);
    dr_close_file(out);
    dr_mutex_destroy(lock);
    DS_CLEANUP_BB(instrument);
}

DR_EXPORT void dr_client_main(client_id_t id, int argc, const char *argv[]) {
    DS_CLIENT_INIT("conditional branch counter");
    lock = dr_mutex_create();
    out = ds_open_output("branch_count.csv");
    DS_REGISTER_BB(instrument);
    drmgr_register_exit_event(exit_event);
}
