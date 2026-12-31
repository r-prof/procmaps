#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>

#include "procmap.h"

static SEXP maps_to_df(const ProcSelfMaps* maps) {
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

SEXP procmaps_procmap_get_df(void) {
  char error[256];
  ProcSelfMaps* maps = ProcSelfMapsRead(error, sizeof(error));
  if (maps == NULL) {
    Rf_error("Failed to read the memory map: %s", error);
  }

  SEXP out = maps_to_df(maps);
  ProcSelfMapsFree(maps);
  return out;
}
