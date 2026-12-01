#include "client_common.h"
static uint64_t reads=0,writes=0; static void *lock; static file_t out;
static void count_refs(int r,int w) { dr_mutex_lock(lock); reads+=(uint64_t)r; writes+=(uint64_t)w; dr_mutex_unlock(lock); }
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (!instr_is_app(in)) return DR_EMIT_DEFAULT;
    int r=0,w=0;
    for (int i=0;i<instr_num_srcs(in);++i) if (opnd_is_memory_reference(instr_get_src(in,i))) ++r;
    for (int i=0;i<instr_num_dsts(in);++i) if (opnd_is_memory_reference(instr_get_dst(in,i))) ++w;
    if (r||w) dr_insert_clean_call(dc,bb,in,(void *)count_refs,false,2,OPND_CREATE_INT32(r),OPND_CREATE_INT32(w));
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) { dr_fprintf(out,"metric,value\nexecuted_memory_source_operands,%llu\nexecuted_memory_destination_operands,%llu\n",(unsigned long long)reads,(unsigned long long)writes); dr_close_file(out); dr_mutex_destroy(lock); DS_CLEANUP_BB(instrument); }
DR_EXPORT void dr_client_main(client_id_t id,int argc,const char *argv[]) { DS_CLIENT_INIT("memory operand counter"); lock=dr_mutex_create(); out=ds_open_output("memory_operands.csv"); DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event); }
