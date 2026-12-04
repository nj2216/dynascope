#include "client_common.h"
static file_t out; static void *lock;
static void record_edge(app_pc source, app_pc target) {
    dr_mutex_lock(lock);
    dr_fprintf(out, "%p,%p\n", source, target);
    dr_mutex_unlock(lock);
}
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in) && instr_is_call_direct(in)) {
        app_pc target = instr_get_branch_target_pc(in);
        dr_insert_clean_call(dc, bb, in, (void *)record_edge, false, 2,
            OPND_CREATE_INTPTR((ptr_int_t)instr_get_app_pc(in)),
            OPND_CREATE_INTPTR((ptr_int_t)target));
    }
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) {
    dr_close_file(out); dr_mutex_destroy(lock); DS_CLEANUP_BB(instrument);
}
DR_EXPORT void dr_client_main(client_id_t id, int argc, const char *argv[]) {
    DS_CLIENT_INIT("direct call edges"); lock = dr_mutex_create();
    out = ds_open_output("call_edges.csv");
    dr_fprintf(out, "call_site_pc,direct_target_pc\n");
    DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event);
}
