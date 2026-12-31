#ifndef PROCMAPS_PROCMAP_H
#define PROCMAPS_PROCMAP_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PROC_SELF_MAPS_COLS 6

// A copy of the memory map of the current process, owned by C++.
// None of these functions lets a C++ exception escape.
typedef struct ProcSelfMaps ProcSelfMaps;

// Reads the map in one pass.
// Returns NULL on failure, with a message in `error`.
ProcSelfMaps* ProcSelfMapsRead(char* error, size_t error_size);
void ProcSelfMapsFree(ProcSelfMaps* maps);

// Receives a single value of the memory map.
// `value` is valid only during the call.
typedef void (*populate_callback)(
  void* data,
  int row,
  int col,
  int total_rows,
  const char* value
);

// Calls `cb` for each value in `maps`, row by row, and passes on `data`.
// The callback may raise an R error, which does not free `maps`.
void PopulateProcSelfMapsDf(
  const ProcSelfMaps* maps,
  populate_callback cb,
  void* data
);

#ifdef __cplusplus
}
#endif

#endif  // PROCMAPS_PROCMAP_H
