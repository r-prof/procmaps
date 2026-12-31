#define __STDC_FORMAT_MACROS
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>

#include <exception>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

// Called by the CHECK_*() macros in gperftools.
// Throws instead of calling Rf_error(), so that destructors run.
// Unused on platforms where the iterator has no checks, such as macOS.
[[noreturn, gnu::unused]] static void glue_abort_msg(const char* format, ...) {
  char message[256];
  va_list args;
  va_start(args, format);
  vsnprintf(message, sizeof(message), format, args);
  va_end(args);
  // The messages in gperftools end with a newline.
  size_t len = std::strlen(message);
  if (len > 0 && message[len - 1] == '\n') {
    message[len - 1] = '\0';
  }
  throw std::runtime_error(message);
}

#include "vendor/gperftools/src/base/sysinfo.cc"

struct ProcSelfMaps {
  struct Row {
    std::string values[6];
  };
  std::vector<Row> rows;
};

static void ReadRows(std::vector<ProcSelfMaps::Row>& rows) {
  ProcMapsIterator::Buffer iterbuf;
  ProcMapsIterator it(0, &iterbuf);  // 0 means "current pid"

  uint64 start, end, offset;
  int64 inode;
  // Only valid until the next call to it.Next()
  char *flags, *filename;

  while (it.Next(&start, &end, &flags, &offset, &inode, &filename)) {
    ProcSelfMaps::Row row;
    char buffer[17];

    snprintf(buffer, sizeof(buffer), "%016" PRIx64, start);
    row.values[0] = buffer;

    snprintf(buffer, sizeof(buffer), "%016" PRIx64, end);
    row.values[1] = buffer;

    // We assume 'flags' looks like 'rwxp' or 'rwx'.
    char r = (flags && flags[0] == 'r') ? 'r' : '-';
    char w = (flags && flags[0] && flags[1] == 'w') ? 'w' : '-';
    char x = (flags && flags[0] && flags[1] && flags[2] == 'x') ? 'x' : '-';
    // p always seems set on linux, so we set the default to 'p', not '-'
    char p = (flags && flags[0] && flags[1] && flags[2] && flags[3] != 'p')
               ? '-'
               : 'p';
    snprintf(buffer, sizeof(buffer), "%c%c%c%c", r, w, x, p);
    row.values[2] = buffer;

    snprintf(buffer, sizeof(buffer), "%08" PRIx64, offset);
    row.values[3] = buffer;

    snprintf(buffer, sizeof(buffer), "%" PRId64, inode);
    row.values[4] = buffer;

    row.values[5] = filename ? filename : "";

    rows.push_back(std::move(row));
  }
}

extern "C" {
typedef void (*populate_callback)(
  void* data,
  int row,
  int col,
  int total_rows,
  const char*
);
ProcSelfMaps* ProcSelfMapsRead(char* error, size_t error_size) {
  try {
    std::unique_ptr<ProcSelfMaps> maps(new ProcSelfMaps);
    ReadRows(maps->rows);
    return maps.release();
  } catch (const std::exception& e) {
    snprintf(error, error_size, "%s", e.what());
  } catch (...) {
    snprintf(error, error_size, "Unknown C++ exception");
  }
  return NULL;
}

void ProcSelfMapsFree(ProcSelfMaps* maps) {
  delete maps;
}

// The callback may jump, keep objects with destructors out of this function
void PopulateProcSelfMapsDf(
  const ProcSelfMaps* maps,
  populate_callback cb,
  void* data
) {
  int total_rows = (int)maps->rows.size();
  for (int row = 0; row < total_rows; ++row) {
    for (int col = 0; col < 6; ++col) {
      cb(data, row, col, total_rows, maps->rows[row].values[col].c_str());
    }
  }
}
}
