#include "lms_Internal.h"

namespace {

uint32_t GetU32(const LMSi_Block& block, int idx) {
    return reinterpret_cast<const uint32_t*>(block.data)[idx];
}

/// Tags are embedded in texts as (0xe, group, type, parameter size, parameters...)
template <typename T>
int GetTextSize(const uint8_t* text) {
    const uint8_t* ptr = text;
    while (true) {
        const T c = *reinterpret_cast<const T*>(ptr);
        size_t size;
        if (c == 0xe) {
            const auto* param_size =
                reinterpret_cast<const uint16_t*>(ptr + sizeof(T) + 2 * sizeof(uint16_t));
            size = sizeof(T) + 3 * sizeof(uint16_t) + *param_size;
        } else if (c == 0xf) {
            size = 6;
        } else if (c == 0) {
            break;
        } else {
            size = sizeof(T);
        }
        ptr += size;
    }
    return ptr - text;
}

}  // namespace

extern "C" {

LMS_MessageBinary* LMS_InitMessage(const void* data) {
    auto* msg = static_cast<LMS_MessageBinary*>(LMSi_Malloc(sizeof(LMS_MessageBinary)));
    msg->data = static_cast<const uint8_t*>(data);
    LMSi_AnalyzeMessageBinary(msg, "MsgStdBn", 3);
    msg->label_block = LMSi_SearchBlockByName(msg, "LBL1");
    msg->text_block = LMSi_SearchBlockByName(msg, "TXT2");
    msg->attribute_block = LMSi_SearchBlockByName(msg, "ATR1");
    msg->attribute_offset_block = LMSi_SearchBlockByName(msg, "ATO1");
    msg->style_block = LMSi_SearchBlockByName(msg, "TSY1");
    return msg;
}

void LMS_CloseMessage(LMS_MessageBinary* msg) {
    if (msg->blocks)
        LMSi_Free(msg->blocks);
    LMSi_Free(msg);
}

int LMS_GetTextNum(const LMS_MessageBinary* msg) {
    if (msg->text_block == -1)
        return -1;
    return *reinterpret_cast<const int32_t*>(msg->blocks[msg->text_block].data);
}

int LMS_GetTextIndexByLabel(const LMS_MessageBinary* msg, const char* label) {
    if (msg->label_block == -1)
        return -2;

    int length = 0;
    while (label[length])
        ++length;

    const LMSi_Block& block = msg->blocks[msg->label_block];
    const unsigned num_slots = GetU32(block, 0);
    const uint32_t slot = 1 + 2 * LMSi_GetHashTableIndexFromLabel(label, num_slots);
    const uint32_t num_labels = GetU32(block, slot);
    uint32_t next_offset = GetU32(block, slot + 1);
    for (uint32_t i = 0; i < num_labels; ++i) {
        // Each entry consists of the length of the label, the label and the text index.
        const size_t offset = next_offset;
        const uint8_t label_length = block.data[offset];
        if (label_length == length &&
            LMSi_MemCmp(label, reinterpret_cast<const char*>(&block.data[offset + 1]), length)) {
            return *reinterpret_cast<const int32_t*>(&block.data[offset + 1 + label_length]);
        }
        next_offset = uint32_t(offset) + label_length + 5;
    }
    return -1;
}

const void* LMS_GetText(const LMS_MessageBinary* msg, int idx) {
    if (msg->text_block == -1)
        return nullptr;

    const uint8_t* data = msg->blocks[msg->text_block].data;
    const auto* table = reinterpret_cast<const int32_t*>(data);
    if (table[0] <= idx)
        return nullptr;
    return &data[static_cast<uint32_t>(table[1 + idx])];
}

int LMS_GetTextSize(const LMS_MessageBinary* msg, int idx) {
    const auto* text = static_cast<const uint8_t*>(LMS_GetText(msg, idx));
    if (!text)
        return -1;

    switch (msg->encoding) {
    case LMSi_Encoding_UTF8:
        return GetTextSize<uint8_t>(text);
    case LMSi_Encoding_UTF16:
        return GetTextSize<uint16_t>(text);
    case LMSi_Encoding_UTF32:
        return GetTextSize<uint32_t>(text);
    default:
        return -1;
    }
}
}
