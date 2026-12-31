#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>

#include "procmap.h"

static SEXP maps_to_df(void* data) {
  const ProcSelfMaps* maps = (const ProcSelfMaps*)data;
  R_xlen_t rows = (R_xlen_t)ProcSelfMapsRows(maps);

  SEXP df = PROTECT(Rf_allocVector(VECSXP, PROC_SELF_MAPS_COLS));
  for (int col = 0; col < PROC_SELF_MAPS_COLS; ++col) {
    // The columns stay NULL if there are no regions
    if (rows == 0) {
      continue;
    }
    SEXP col_data = Rf_allocVector(STRSXP, rows);
    // Protects col_data
    SET_VECTOR_ELT(df, col, col_data);
    for (R_xlen_t row = 0; row < rows; ++row) {
      const char* value = ProcSelfMapsValue(maps, (size_t)row, col);
      SET_STRING_ELT(col_data, row, Rf_mkChar(value));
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
