#include "lms_Internal.h"

extern "C" {

// NON_MATCHING: two swapped instructions
void LMSi_AnalyzeMessageBinary(LMS_MessageBinary* msg, const char* signature, int version) {
    const auto* header = reinterpret_cast<const LMSi_FileHeader*>(msg->data);
    msg->encoding = header->encoding;
    msg->num_blocks = header->num_blocks;
    if (msg->num_blocks != 0)
        msg->blocks = static_cast<LMSi_Block*>(LMSi_Malloc(sizeof(LMSi_Block) * msg->num_blocks));
    else
        msg->blocks = nullptr;
    msg->file_size = *reinterpret_cast<const uint32_t*>(msg->data + 0x12);

    size_t offset = sizeof(LMSi_FileHeader);
    for (int i = 0; i < msg->num_blocks; ++i) {
        LMSi_Block& block = msg->blocks[i];
        block.data = &msg->data[offset + 0x10];
        size_t pos = offset;
        for (int j = 0; j < 4; ++j, ++pos)
            block.signature[j] = msg->data[pos];
        block.size = *reinterpret_cast<const uint32_t*>(&msg->data[pos]);
        block.type = *reinterpret_cast<const uint16_t*>(&msg->data[pos + 4]);
        // Each block has a 0x10 byte header and is padded.
        offset = (offset + block.size + 0x1f) & ~0xf;
    }
}

int LMSi_SearchBlockByName(const LMS_MessageBinary* msg, const char* signature) {
    for (uint16_t i = 0; i < msg->num_blocks; ++i) {
        if (LMSi_MemCmp(msg->blocks[i].signature, signature, 4))
            return i;
    }
    return -1;
}

unsigned LMSi_GetHashTableIndexFromLabel(const char* label, unsigned num_slots) {
    unsigned hash = 0;
    while (*label)
        hash = hash * 0x492 + static_cast<unsigned char>(*label++);
    return hash % num_slots;
}
}
