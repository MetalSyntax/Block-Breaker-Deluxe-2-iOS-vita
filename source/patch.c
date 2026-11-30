/**
 * @file patch.c
 * @brief Game-specific hooks, memory patches, and custom symbol intercepts.
 */
#include <stdio.h>
#include <string.h>

#include "imports.h"
#include "log.h"
#include "macho.h"
#include "patch.h"

// Game-specific import tables for the port being developed.
// Register any guest binary symbols you wish to intercept or replace here.
const import_entry patch_imports[] = {
    // Example:
    // F(my_custom_function, my_implementation),
};
const int patch_imports_count = sizeof(patch_imports) / sizeof(patch_imports[0]);

static void patch_unaligned_copy_loop(uint32_t addr, const char *label) {
    // Copia 0x1C8 bytes con ldm/stm sobre punteros desalineados (buffer + 1 + n).
    // iOS corregía la falta de alineación; en Cortex-A9 LDM/STM desalineado aborta siempre.
    // Bucle de 10 bytes -> copia byte a byte del mismo tamaño (r0/r2/r3/r4 no se usan después).
    static const uint16_t orig[5] = {0xCC0C, 0x3108, 0xC00C, 0x42A9, 0xD1FA};  // ldm r4!; adds r1,#8; stm r0!; cmp r1,r5; bne
    static const uint16_t safe[5] = {0x5C62, 0x5442, 0x3101, 0x42A9, 0xD1FA};  // ldrb r2,[r4,r1]; strb r2,[r0,r1]; adds r1,#1; cmp; bne
    uint32_t w0 = macho_read_text(addr - 2), w1 = macho_read_text(addr + 2), w2 = macho_read_text(addr + 6);
    if ((w0 >> 16) == orig[0] && (w1 & 0xFFFF) == orig[1] && (w1 >> 16) == orig[2] && (w2 & 0xFFFF) == orig[3] && (w2 >> 16) == orig[4])
        l_info("%s: copia sin ldm/stm desalineado (%d)", label, macho_patch_text(addr, safe, sizeof(safe)));
    else
        l_info("%s: bytes inesperados en 0x%X, sin parche", label, (unsigned)addr);
}

void patch_init(void) {
    l_info("Initializing game-specific patches...");
    patch_unaligned_copy_loop(0x1519E, "SaveWrite");
    patch_unaligned_copy_loop(0x15526, "SaveRead");
}

void patch_frame(void) {
    // Per-frame logic if required by target engine
}
