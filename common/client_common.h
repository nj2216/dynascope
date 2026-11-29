#ifndef DYNASCOPE_CLIENT_COMMON_H
#define DYNASCOPE_CLIENT_COMMON_H
#include <stdint.h>
#include "dr_api.h"
#include "drmgr.h"

#define DS_CLIENT_INIT(label) do { \
    dr_set_client_name("DynaScope: " label, "https://github.com/nj2216/dynascope"); \
    if (!drmgr_init()) DR_ASSERT(false); \
} while (0)

#define DS_REGISTER_BB(callback) do { \
    if (!drmgr_register_bb_instrumentation_event(NULL, callback, NULL)) DR_ASSERT(false); \
} while (0)

#define DS_CLEANUP_BB(callback) do { \
    if (!drmgr_unregister_bb_insertion_event(callback)) DR_ASSERT(false); \
    drmgr_exit(); \
} while (0)

static inline file_t ds_open_output(const char *name) {
    file_t f = dr_open_file(name, DR_FILE_WRITE_OVERWRITE | DR_FILE_ALLOW_LARGE);
    if (f == INVALID_FILE) dr_fprintf(STDERR, "DynaScope: could not open %s\n", name);
    return f;
}
#endif
