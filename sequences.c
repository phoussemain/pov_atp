// needs a python code that generates 16 byte numbers, but would consume too much memory

// ==================== sequences.c ====================
#include "sequences.h"

// Example shapes: Adjust these 16-bit binary masks to match your LED layout.
// 1 = LED ON, 0 = LED OFF.
const uint16_t NEEDLE_HOUR   = 0b0000000000001111; // Inner 4 LEDs
const uint16_t NEEDLE_MINUTE = 0b0000000011111111; // Inner 8 LEDs
const uint16_t NEEDLE_SECOND = 0b0000111111111111; // Inner 12 LEDs
const uint16_t MARKER_HOUR   = 0b1100000000000000; // Outer 2 LEDs (for the 12 hour marks)