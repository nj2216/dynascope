#include "client_common.h"
static file_t out; static void *lock;
static void record_instruction(app_pc pc,int opcode) { dr_mutex_lock(lock); dr_fprintf(out,"%p,%d,%s\n",pc,opcode,decode_opcode_name(opcode)); dr_mutex_unlock(lock); }
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in)) dr_insert_clean_call(dc,bb,in,(void *)record_instruction,false,2,
        OPND_CREATE_INTPTR((ptr_int_t)instr_get_app_pc(in)),OPND_CREATE_INT32((int)instr_get_opcode(in)));
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) { dr_close_file(out); dr_mutex_destroy(lock); DS_CLEANUP_BB(instrument); }
DR_EXPORT void dr_client_main(client_id_t id,int argc,const char *argv[]) { DS_CLIENT_INIT("instruction trace"); lock=dr_mutex_create(); out=ds_open_output("instructions.csv"); dr_fprintf(out,"pc,opcode_id,opcode_name\n"); DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event); }
