#pragma once

typedef struct {
    uint8_t index;
    char name[30];
    bool loop;
    float gain;
} presetSlot;

presetSlot presets[] = {
    {.index = 0, .name = "Gibson ES-175 neck", .loop = false, .gain = 3.0},
    {.index = 1, .name = "Sitar", .loop = false, .gain = 1.0},
    {.index = 2, .name = "Martin D-28", .loop = false, .gain = 1.0},
    {.index = 3, .name = "Stratocaster bridge+middle", .loop = false, .gain = 2.0},
    {.index = 4, .name = "Les Paul bridge", .loop = false, .gain = 1.0},

    {.index = 5, .name = "Telecaster neck", .loop = true, .gain = 1.0},
    {.index = 6, .name = "Telecaster neck HB", .loop = true, .gain = 1.0},
    {.index = 7, .name = "Telecaster both", .loop = true, .gain = 1.0},
    {.index = 8, .name = "Telecaster bridge HB", .loop = true, .gain = 1.0},
    {.index = 9, .name = "Telecaster bridge", .loop = true, .gain = 1.0},

    {.index = 10, .name = "Stratocaster neck", .loop = true, .gain = 1.0},
    {.index = 11, .name = "Stratocaster neck+middle", .loop = true, .gain = 1.0},
    {.index = 12, .name = "Stratocaster middle", .loop = true, .gain = 1.0},
    {.index = 13, .name = "Stratocaster bridge+middle", .loop = true, .gain = 1.0},
    {.index = 14, .name = "Stratocaster bridge", .loop = true, .gain = 1.0},

    {.index = 15, .name = "Les Paul neck HB", .loop = true, .gain = 1.0},
    {.index = 16, .name = "Les Paul neck P90", .loop = true, .gain = 1.0},
    {.index = 17, .name = "Les Paul both HB", .loop = true, .gain = 1.0},
    {.index = 18, .name = "Les Paul bridge P90", .loop = true, .gain = 1.0},
    {.index = 19, .name = "Les Paul bridge HB", .loop = true, .gain = 1.0},

    {.index = 20, .name = "Les Paul Special neck", .loop = true, .gain = 1.0},
    {.index = 21, .name = "Firebird neck", .loop = true, .gain = 1.0},
    {.index = 22, .name = "Les Paul Special Both", .loop = true, .gain = 1.0},
    {.index = 23, .name = "Firebird bridge", .loop = true, .gain = 1.0},
    {.index = 24, .name = "Les Paul Special bridge", .loop = true, .gain = 1.0},

    {.index = 25, .name = "Gretch 6120 neck", .loop = true, .gain = 1.0},
    {.index = 26, .name = "Gretch Duo Jet neck", .loop = true, .gain = 1.0},
    {.index = 27, .name = "Gretch 6120 both", .loop = true, .gain = 1.0},
    {.index = 28, .name = "Gretch Duo Jet bridge", .loop = true, .gain = 1.0},
    {.index = 29, .name = "Gretch 6120 bridge", .loop = true, .gain = 1.0},

    {.index = 30, .name = "Rickenbacker 370 neck", .loop = true, .gain = 1.0},
    {.index = 31, .name = "Rickenbacker 370-12 neck", .loop = true, .gain = 1.0},
    {.index = 32, .name = "Rickenbacker 370 both", .loop = true, .gain = 1.0},
    {.index = 33, .name = "Rickenbacker 370-12 bridge", .loop = true, .gain = 1.0},
    {.index = 34, .name = "Rickenbacker 370 neck", .loop = true, .gain = 1.0},

    {.index = 35, .name = "Gibson ES-335 neck", .loop = true, .gain = 1.0},
    {.index = 36, .name = "Epiphone Casino neck", .loop = true, .gain = 1.0},
    {.index = 37, .name = "Gibson ES-335 both", .loop = true, .gain = 1.0},
    {.index = 38, .name = "Epiphone Casino bridge", .loop = true, .gain = 1.0},
    {.index = 39, .name = "Gibson ES-335 bridge", .loop = true, .gain = 1.0},

    {.index = 40, .name = "Gibson ES-175 neck", .loop = true, .gain = 1.0},
    {.index = 41, .name = "Gibson Super neck", .loop = true, .gain = 1.0},
    {.index = 42, .name = "Gibson ES-175 both", .loop = true, .gain = 1.0},
    {.index = 43, .name = "Gibson Super bridge", .loop = true, .gain = 1.0},
    {.index = 44, .name = "Gibson ES-175 bridge", .loop = true, .gain = 1.0},

    {.index = 45, .name = "Gibson J-200", .loop = false, .gain = 1.5},
    {.index = 46, .name = "Guild F212", .loop = false, .gain = 1.5},
    {.index = 47, .name = "Martin O-18", .loop = false, .gain = 2.0},
    {.index = 48, .name = "Martin D12-28", .loop = false, .gain = 1.5},
    {.index = 49, .name = "Martin D-28", .loop = false, .gain = 1.5},

    {.index = 50, .name = "National Tricone", .loop = false, .gain = 1.5},
    {.index = 51, .name = "Gibson Banjo", .loop = false, .gain = 1.2},
    {.index = 52, .name = "Jerry Jones Shorthorn", .loop = false, .gain = 2.0},
    {.index = 53, .name = "Coral Sitar", .loop = false, .gain = 1.0},
    {.index = 54, .name = "Dobro Model 32", .loop = false, .gain = 1.5},
};
