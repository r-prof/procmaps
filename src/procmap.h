#ifndef PROCMAPS_PROCMAP_H
#define PROCMAPS_PROCMAP_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PROC_SELF_MAPS_COLS 6

// A copy of the memory map of the current process, owned by C++.
// None of these functions calls the R API or lets a C++ exception escape.
typedef struct ProcSelfMaps ProcSelfMaps;

// Reads the map in one pass.
// Returns NULL on failure, with a message in `error`.
ProcSelfMaps* ProcSelfMapsRead(char* error, size_t error_size);
size_t ProcSelfMapsRows(const ProcSelfMaps* maps);
// `row` must be below `ProcSelfMapsRows()`, and `col` below
// `PROC_SELF_MAPS_COLS`.
// The result is valid until `maps` is freed.
const char* ProcSelfMapsValue(const ProcSelfMaps* maps, size_t row, int col);
void ProcSelfMapsFree(ProcSelfMaps* maps);

#ifdef __cplusplus
}
#endif

#endif  // PROCMAPS_PROCMAP_H
