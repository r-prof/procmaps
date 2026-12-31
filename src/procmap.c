#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>

#include "procmap.h"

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
  SEXP df = PROTECT(Rf_allocVector(VECSXP, PROC_SELF_MAPS_COLS));
  PopulateProcSelfMapsDf(maps, populate_callback_df, (void*)df);

  // The callback allocates the columns, but is not called without regions
  for (int col = 0; col < PROC_SELF_MAPS_COLS; ++col) {
    if (VECTOR_ELT(df, col) == R_NilValue) {
      SET_VECTOR_ELT(df, col, Rf_allocVector(STRSXP, 0));
    }
  }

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
