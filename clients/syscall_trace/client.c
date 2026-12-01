#include "client_common.h"
static file_t out; static void *lock;
static bool filter_syscall(void *dc, int number) { return true; }
static bool before_syscall(void *dc, int number) {
    dr_mutex_lock(lock); dr_fprintf(out,"%llu,%d\n",(unsigned long long)dr_get_thread_id(dc),number); dr_mutex_unlock(lock);
    return true;
}
static void exit_event(void) { dr_close_file(out); dr_mutex_destroy(lock); drmgr_unregister_pre_syscall_event(before_syscall); drmgr_unregister_filter_syscall_event(filter_syscall); drmgr_exit(); }
DR_EXPORT void dr_client_main(client_id_t id,int argc,const char *argv[]) { DS_CLIENT_INIT("system call trace"); lock=dr_mutex_create(); out=ds_open_output("syscalls.csv"); dr_fprintf(out,"thread_id,syscall_number\n"); if (!drmgr_register_filter_syscall_event(filter_syscall)) DR_ASSERT(false); if (!drmgr_register_pre_syscall_event(before_syscall)) DR_ASSERT(false); drmgr_register_exit_event(exit_event); }
