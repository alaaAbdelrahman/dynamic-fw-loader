#include "keypad_stub.h"

#define MODULE_ID MODULE_KEYPAD

//Keypad module interface
bool Keypad_Init(void)
{
    if (!loader_is_loaded(MODULE_ID))
        loader_load_module(MODULE_ID);

    typedef Keypad module interface
bool (*func_t)(void);
    func_t f = (func_t)loader_get_function(MODULE_ID, 0);

    if (f) return f();
    return 0;
}

void Keypad_Deinit(void)
{
    if (!loader_is_loaded(MODULE_ID))
        loader_load_module(MODULE_ID);

    typedef void (*func_t)(void);
    func_t f = (func_t)loader_get_function(MODULE_ID, 1);

    if (f) f();
}

bool Keypad_Is_Key_Pressed(void)
{
    if (!loader_is_loaded(MODULE_ID))
        loader_load_module(MODULE_ID);

    typedef bool (*func_t)(void);
    func_t f = (func_t)loader_get_function(MODULE_ID, 2);

    if (f) return f();
    return 0;
}

uint8_t Keypad_Get_Key(void)
{
    if (!loader_is_loaded(MODULE_ID))
        loader_load_module(MODULE_ID);

    typedef uint8_t (*func_t)(void);
    func_t f = (func_t)loader_get_function(MODULE_ID, 3);

    if (f) return f();
    return 0;
}

void Keypad_Debounce_Delay(void)
{
    if (!loader_is_loaded(MODULE_ID))
        loader_load_module(MODULE_ID);

    typedef void (*func_t)(void);
    func_t f = (func_t)loader_get_function(MODULE_ID, 4);

    if (f) f();
}

