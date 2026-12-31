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

SEXP procmaps_procmap_get_df(void) {
  SEXP out = PROTECT(Rf_allocVector(VECSXP, PROC_SELF_MAPS_COLS));
  PopulateProcSelfMapsDf(populate_callback_df, (void*)out);

  // The callback allocates the columns, but is not called without regions
  for (int col = 0; col < PROC_SELF_MAPS_COLS; ++col) {
    if (VECTOR_ELT(out, col) == R_NilValue) {
      SET_VECTOR_ELT(out, col, Rf_allocVector(STRSXP, 0));
    }
  }

  UNPROTECT(1);
  return out;
}
