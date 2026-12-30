#pragma once

#include <cstddef>
#include <cstdint>
#include "libms.h"

enum LMSi_Encoding : uint8_t {
    LMSi_Encoding_UTF8 = 0,
    LMSi_Encoding_UTF16 = 1,
    LMSi_Encoding_UTF32 = 2,
};

struct LMSi_FileHeader {
    /* 0x00 */ char signature[8];
    /* 0x08 */ uint16_t byte_order;
    /* 0x0a */ uint16_t _a;
    /* 0x0c */ LMSi_Encoding encoding;
    /* 0x0d */ uint8_t version;
    /* 0x0e */ uint16_t num_blocks;
    /* 0x10 */ uint16_t _10;
    /* 0x12 */ uint16_t file_size[2];
    /* 0x16 */ uint8_t reserved[10];
};
static_assert(sizeof(LMSi_FileHeader) == 0x20);

struct LMSi_Block {
    /* 0x00 */ const uint8_t* data;
    /* 0x08 */ char signature[4];
    /* 0x0c */ uint32_t size;
    /* 0x10 */ uint16_t type;
};
static_assert(sizeof(LMSi_Block) == 0x18);

struct LMS_MessageBinary {
    /* 0x00 */ const uint8_t* data;
    /* 0x08 */ size_t file_size;
    /* 0x10 */ LMSi_Encoding encoding;
    /* 0x12 */ uint16_t num_blocks;
    /* 0x18 */ LMSi_Block* blocks;
    // Indices into the array of blocks. -1 if there is no such block.
    /* 0x20 */ int32_t label_block;
    /* 0x24 */ int32_t text_block;
    /* 0x28 */ int32_t attribute_block;
    /* 0x2c */ int32_t attribute_offset_block;
    /* 0x30 */ int32_t style_block;
};
static_assert(sizeof(LMS_MessageBinary) == 0x38);

extern "C" {
void* LMSi_Malloc(size_t size);
void LMSi_Free(void* ptr);
int LMSi_MemCmp(const char* a, const char* b, int size);

void LMSi_AnalyzeMessageBinary(LMS_MessageBinary* msg, const char* signature, int version);
int LMSi_SearchBlockByName(const LMS_MessageBinary* msg, const char* signature);
unsigned LMSi_GetHashTableIndexFromLabel(const char* label, unsigned num_slots);
}
