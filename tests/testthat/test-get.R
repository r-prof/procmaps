test_that("error if ellipsis passed", {
  expect_error(procmap_get(TRUE))
  expect_error(procmap_get(bogus = TRUE))
})

test_that("returns data frame if asked", {
  check_as_tibble(NA)
  expect_s3_class(procmap_get(as_tibble = FALSE), "data.frame")
  expect_message(expect_s3_class(procmap_get(), "data.frame"))
})

test_that("returns tibble if asked or by default", {
  skip_if_not_installed("tibble")
  check_as_tibble(NA)
  expect_s3_class(procmap_get(as_tibble = TRUE), "tbl_df")
  expect_message(expect_s3_class(procmap_get(), "tbl_df"))
})

test_that("column data types", {
  map <- procmap_get(as_tibble = FALSE)
  classes <- unname(lapply(map, class))
  top_class <- vapply(classes, `[[`, 1, FUN.VALUE = character(1))
  expect_equal(top_class, rep("character", length(top_class)))
})

test_that("files exist", {
  skip_on_cran()
  skip_on_os("mac")

  paths <- procmap_get(as_tibble = FALSE)$pathname
  paths <- paths[paths != ""]
  paths <- paths[!grepl("^[[]", paths)]
  expect_equal(file.exists(paths), file.exists(dirname(paths)))

  lib_r <- path_is_libr(paths)
  expect_gt(sum(lib_r), 0)
})

test_that("addresses are 16 hex digits long", {
  map <- procmap_get(as_tibble = FALSE)
  expect_equal(grepl("[0-9a-f]{16}", map$from), rep(TRUE, nrow(map)))
  expect_equal(grepl("[0-9a-f]{16}", map$to), rep(TRUE, nrow(map)))
})

test_that("repeated calls give equal column lengths and non-empty addresses", {
  blocks <- list()
  for (i in 1:20) {
    # Large vectors are mapped separately
    blocks[[i]] <- numeric(1e5)
    data <- .Call(procmaps_c_procmap_get_df)

    expect_length(data, 6)
    expect_equal(lengths(data), rep(length(data[[1]]), 6))
    expect_gt(length(data[[1]]), 0)
    expect_true(all(nzchar(data[[1]])))
    expect_true(all(nzchar(data[[2]])))
  }
})
