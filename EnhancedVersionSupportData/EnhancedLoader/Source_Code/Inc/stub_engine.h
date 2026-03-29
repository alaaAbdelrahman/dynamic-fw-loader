/* stub_engine.h */
#ifndef STUB_ENGINE_H
#define STUB_ENGINE_H

#include <stdint.h>
#include "loader.h"

void     stub_call    (module_id_t id, uint16_t func_id);
uint32_t stub_call_ret(module_id_t id, uint16_t func_id);

#endif