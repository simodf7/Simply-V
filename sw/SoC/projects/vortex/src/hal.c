#include "hal.h"
#include "print.h"
#include "simplyv.h"
#include <stdarg.h>
#include <stdint.h>


#ifndef HAL_CLK_HZ
#define HAL_CLK_HZ 20000000ULL          /* MAIN_CLOCK_FREQ_MHZ = 20 */
#endif


void hal_printf(const char *restrict format, ...){
   va_list args;
   va_start(args, format);
   vprintf(format, args);
   va_end(args);
}

void hal_init(){
  simplyv_init();      // TinyIO Initialization
}


uint64_t hal_get_cycles(void) {
    uint64_t c;
    __asm__ volatile ("csrr %0, mcycle" : "=r"(c));
    return c;
}
uint64_t hal_get_cycles_hz(void) { return HAL_CLK_HZ; }

