#pragma once

#include <cstddef>

/**
 * @file libms.h
 * @brief LibMessageStudio (reads the message files that are created by MessageStudio).
 */

extern "C" {

struct LMS_MessageBinary;

using LMS_AllocFunc = void* (*)(size_t size);
using LMS_FreeFunc = void (*)(void* ptr);

void LMS_SetMemFuncs(LMS_AllocFunc alloc, LMS_FreeFunc free);

/// @param data  A MsgStdBn file. It must not be freed while the message binary is being used.
LMS_MessageBinary* LMS_InitMessage(const void* data);
void LMS_CloseMessage(LMS_MessageBinary* msg);

/// @return -1 if the file does not have any text.
int LMS_GetTextNum(const LMS_MessageBinary* msg);
/// @return -1 if there is no such label and -2 if the file does not have any labels.
int LMS_GetTextIndexByLabel(const LMS_MessageBinary* msg, const char* label);
/// @return the text (its encoding depends on the file) or null.
const void* LMS_GetText(const LMS_MessageBinary* msg, int idx);
/// @return the size of a text in bytes (without its terminator) or -1.
int LMS_GetTextSize(const LMS_MessageBinary* msg, int idx);
}
