#ifndef PROCMAPS_PROCMAP_H
#define PROCMAPS_PROCMAP_H

#ifdef __cplusplus
extern "C" {
#endif

#define PROC_SELF_MAPS_COLS 6

// Receives a single value of the memory map.
// `value` is valid only during the call.
typedef void (*populate_callback)(
  void* data,
  int row,
  int col,
  int total_rows,
  const char* value
);

// Calls `cb` for each value in the memory map of the current process,
// row by row, and passes on `data`.
void PopulateProcSelfMapsDf(populate_callback cb, void* data);

#ifdef __cplusplus
}
#endif

#endif  // PROCMAPS_PROCMAP_H
