#pragma once

#include <nn/ui2d/ui2d_TextSearcher.h>

namespace eui {

class MessageSet;
class TagProcessor;

/// Gets the texts of text boxes from a message file.
class TextSearcher : public nn::ui2d::TextSearcher {
public:
    TextSearcher(const MessageSet* message_set, TagProcessor* tag_processor);
    ~TextSearcher() override = default;

    void SearchText(TextInfo* info, const char* message_id, nn::ui2d::Layout* layout,
                    nn::ui2d::TextBox* text_box, nn::ui2d::Layout* parts_layout) override;

    TagProcessor* getTagProcessor() const { return mTagProcessor; }

private:
    const MessageSet* mMessageSet;
    TagProcessor* mTagProcessor;
};

}  // namespace eui
