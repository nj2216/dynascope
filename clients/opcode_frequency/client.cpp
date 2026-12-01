#include "client_common.h"
#include <stdint.h>
static uint64_t counts[OP_LAST + 1];
static uint64_t invalid_count = 0;
static void *lock;
static file_t out;
static void count_opcode(int opcode) {
    dr_mutex_lock(lock);
    if (opcode >= 0 && opcode <= OP_LAST) ++counts[opcode]; else ++invalid_count;
    dr_mutex_unlock(lock);
}
static dr_emit_flags_t instrument(void *dc, void *tag, instrlist_t *bb, instr_t *in,
                                  bool trace, bool translating, void *user) {
    if (instr_is_app(in)) dr_insert_clean_call(dc, bb, in, (void *)count_opcode, false, 1,
                                               OPND_CREATE_INT32((int)instr_get_opcode(in)));
    return DR_EMIT_DEFAULT;
}
static void exit_event(void) {
    dr_fprintf(out, "opcode_id,opcode_name,count\n");
    for (int i = 0; i <= OP_LAST; ++i) if (counts[i] != 0)
        dr_fprintf(out, "%d,%s,%llu\n", i, decode_opcode_name((int)i),
                   (unsigned long long)counts[i]);
    dr_fprintf(out, "-1,invalid,%llu\n", (unsigned long long)invalid_count);
    dr_close_file(out); dr_mutex_destroy(lock);
    if (!drmgr_unregister_bb_insertion_event(instrument)) DR_ASSERT(false);
    drmgr_exit();
}
DR_EXPORT void dr_client_main(client_id_t id, int argc, const char *argv[]) {
    DS_CLIENT_INIT("opcode frequency (C++)"); lock = dr_mutex_create(); out = ds_open_output("opcode_frequency.csv");
    DS_REGISTER_BB(instrument); drmgr_register_exit_event(exit_event);
}
