/*
 * Copyright (C) 2017 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "slicer/common.h"

#include <stdio.h>
#include <stdlib.h>
#include <cstdarg>
#include <set>
#include <utility>

#ifdef __ANDROID__
#include <android/log.h>
#endif

namespace slicer {

namespace {

void log_helper(bool fatal, const char* fmt, const char* expr, int line, const char* file) {
#ifdef __ANDROID__
  __android_log_print(fatal ? ANDROID_LOG_FATAL : ANDROID_LOG_WARN,
                      "slicer",
                      fmt,
                      expr,
                      file,
                      line);
#else
  printf("\n");
  printf(fmt, expr, file, line);
  printf("\n\n");
#endif
}

} // namespace

// Helper for the default SLICER_CHECK() policy
void _checkFailed(const char* expr, int line, const char* file) {
  log_helper(true, "SLICER_CHECK failed [%s] at %s:%d", expr, line, file);
  abort();
}

// keep track of the failures we already saw to avoid spamming with duplicates
thread_local std::set<std::pair<int, const char*>> weak_failures;

// Helper for the default SLICER_WEAK_CHECK() policy
//
// TODO: implement a modal switch (abort/continue)
//
void _weakCheckFailed(const char* expr, int line, const char* file) {
  auto failure_id = std::make_pair(line, file);
  if (weak_failures.find(failure_id) == weak_failures.end()) {
    log_helper(false, "SLICER_WEAK_CHECK failed [%s] at %s:%d", expr, line, file);
    weak_failures.insert(failure_id);
  }
}

// Prints a formatted message and aborts
void _fatal(const char* format, ...) {
  va_list args;
  va_start(args, format);
#ifdef __ANDROID__
  __android_log_vprint(ANDROID_LOG_FATAL, "slicer", format, args);
#else
  vprintf(format, args);
#endif
  va_end(args);
  abort();
}

} // namespace slicer

