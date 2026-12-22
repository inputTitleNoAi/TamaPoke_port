#pragma once
// Select exactly one board for every translation unit. Default: 1.75.
#if defined(TP_BOARD_216) && defined(TP_BOARD_206)
#error "Select one TamaPoke board"
#elif defined(TP_BOARD_216)
#include "board_216.h"
#elif defined(TP_BOARD_206)
#include "board_206.h"
#else
#include "board_175.h"
#endif
