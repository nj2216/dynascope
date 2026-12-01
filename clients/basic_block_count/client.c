#include "client_common.h"
static uint64_t blocks = 0; static void *lock; static file_t out;
static void hit(void) { dr_mutex_lock(lock); ++blocks; dr_mutex_unlock(lock); }
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in) && drmgr_is_first_nonlabel_instr(dc, in))
        dr_insert_clean_call(dc, bb, in, (void *)hit, false, 0);
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) { dr_fprintf(out,"metric,value\nbasic_block_executions,%llu\n",(unsigned long long)blocks); dr_close_file(out); dr_mutex_destroy(lock); DS_CLEANUP_BB(instrument); }
DR_EXPORT void dr_client_main(client_id_t id,int argc,const char *argv[]) { DS_CLIENT_INIT("basic block counter"); lock=dr_mutex_create(); out=ds_open_output("bbcount.csv"); DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event); }
