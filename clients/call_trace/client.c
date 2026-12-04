#include "client_common.h"
static file_t out; static void *lock;
static void record_call(app_pc pc) { dr_mutex_lock(lock); dr_fprintf(out,"%p\n",pc); dr_mutex_unlock(lock); }
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in) && instr_is_call(in))
        dr_insert_clean_call(dc,bb,in,(void *)record_call,false,1,OPND_CREATE_INTPTR((ptr_int_t)instr_get_app_pc(in)));
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) { dr_close_file(out); dr_mutex_destroy(lock); DS_CLEANUP_BB(instrument); }
DR_EXPORT void dr_client_main(client_id_t id,int argc,const char *argv[]) { DS_CLIENT_INIT("call-site trace"); lock=dr_mutex_create(); out=ds_open_output("calls.log"); dr_fprintf(out,"# call-site PC (absolute address; ASLR applies)\n"); DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event); }
