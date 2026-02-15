#ifndef KEYPAD_STUB_H
#define KEYPAD_STUB_H

#include <stdint.h>
#include <stdbool.h>

//Keypad module interface
bool Keypad_Init(void);
void Keypad_Deinit(void);
bool Keypad_Is_Key_Pressed(void);
uint8_t Keypad_Get_Key(void);
void Keypad_Debounce_Delay(void);

#endif
