#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>

typedef void (*populate_callback)(
  void* data,
  int row,
  int col,
  int total_rows,
  const char*
);

typedef struct ProcSelfMaps ProcSelfMaps;
// Returns NULL on failure, with a message in `error`.
ProcSelfMaps* ProcSelfMapsRead(char* error, size_t error_size);
void ProcSelfMapsFree(ProcSelfMaps* maps);
void PopulateProcSelfMapsDf(
  const ProcSelfMaps* maps,
  populate_callback cb,
  void* data
);

void populate_callback_df(
  void* data,
  int row,
  int col,
  int total_rows,
  const char* value
) {
  SEXP df = (SEXP)data;

  SEXP col_data = VECTOR_ELT(df, col);
  if (col_data == R_NilValue) {
    col_data = Rf_allocVector(STRSXP, (R_xlen_t)total_rows);
    SET_VECTOR_ELT(df, col, col_data);
  }

  SET_STRING_ELT(col_data, row, Rf_mkChar(value));
}

static SEXP maps_to_df(void* data) {
  const ProcSelfMaps* maps = (const ProcSelfMaps*)data;
  SEXP df = PROTECT(Rf_allocVector(VECSXP, 6));
  PopulateProcSelfMapsDf(maps, populate_callback_df, (void*)df);
  UNPROTECT(1);
  return df;
}

static void free_maps(void* data, Rboolean jump) {
  (void)jump;
  ProcSelfMapsFree((ProcSelfMaps*)data);
}

SEXP procmaps_procmap_get_df(void) {
  // Allocated up front: nothing between reading the map
  // and R_UnwindProtect() may raise an R error.
  SEXP cont = PROTECT(R_MakeUnwindCont());

  char error[256];
  ProcSelfMaps* maps = ProcSelfMapsRead(error, sizeof(error));
  if (maps == NULL) {
    Rf_error("Failed to read the memory map: %s", error);
  }

  // Frees the maps also if an allocation in maps_to_df() fails
  SEXP out = R_UnwindProtect(maps_to_df, maps, free_maps, maps, cont);
  UNPROTECT(1);
  return out;
}
