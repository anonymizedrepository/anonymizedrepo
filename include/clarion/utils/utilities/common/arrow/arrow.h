#ifndef CLARION_UTILS_UTILITIES_COMMON_ARROW_ARROW_H
#define CLARION_UTILS_UTILITIES_COMMON_ARROW_ARROW_H

#include <clarion/utils/utilities/common/arrow/arrow_export.h>
#include <clarion/utils/utilities/common/arrow/column_builder.h>

#ifdef CLARION_UTILS_ENABLE_ARROW_IPC
#include <clarion/utils/utilities/common/arrow/ipc_reader.h>
#include <clarion/utils/utilities/common/arrow/ipc_writer.h>
#include <clarion/utils/utilities/common/arrow/parallel_reader.h>
#include <clarion/utils/utilities/common/arrow/partition_router.h>
#include <clarion/utils/utilities/common/arrow/partition_writer.h>
#endif

#endif  // CLARION_UTILS_UTILITIES_COMMON_ARROW_ARROW_H
