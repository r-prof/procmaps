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
// Returns 0 on failure, with a message in `error`.
int PopulateProcSelfMapsDf(
  populate_callback cb,
  void* data,
  char* error,
  size_t error_size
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

SEXP procmaps_procmap_get_df(void) {
  SEXP out = PROTECT(Rf_allocVector(VECSXP, 6));

  char error[256];
  if (!PopulateProcSelfMapsDf(
        populate_callback_df,
        (void*)out,
        error,
        sizeof(error)
      )) {
    Rf_error("Failed to read the memory map: %s", error);
  }

  UNPROTECT(1);
  return out;
}
