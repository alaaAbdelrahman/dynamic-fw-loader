/*
 * stub_engine.c
 * ============================================================
 * Shared engine used by every stub.
 * ensure_loaded() is the lazy-load gate — module is loaded
 * on first call, fast-path on subsequent calls.
 * ============================================================
 */

#include "stub_engine.h"
#include "loader.h"

static void ensure_loaded(module_id_t id)
{
    /*
     * loader_is_loaded() is a single comparison — very fast.
     * loader_load_module() runs the full 7-step sequence only
     * on first call.  Subsequent calls return immediately via
     * the already-loaded fast path inside loader_load_module().
     */
    if (!loader_is_loaded(id))
        loader_load_module(id);
}

void stub_call(module_id_t id, uint16_t func_id)
{
    ensure_loaded(id);
    typedef void (*fn_t)(void);
    fn_t f = (fn_t)loader_get_function(id, func_id);
    if (f) f();
}

uint32_t stub_call_ret(module_id_t id, uint16_t func_id)
{
    ensure_loaded(id);
    typedef uint32_t (*fn_t)(void);
    fn_t f = (fn_t)loader_get_function(id, func_id);
    return f ? f() : 0U;
}