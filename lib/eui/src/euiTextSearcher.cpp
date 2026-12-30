#include "eui/euiTextSearcher.h"
#include <prim/seadStringBuilder.h>
#include "eui/euiLayoutEx.h"
#include "eui/euiMessageSet.h"
#include "eui/euiUtil.h"

namespace eui {

TextSearcher::TextSearcher(const MessageSet* message_set, TagProcessor* tag_processor)
    : mMessageSet(message_set), mTagProcessor(tag_processor) {}

void TextSearcher::SearchText(TextInfo* info, const char* message_id, nn::ui2d::Layout* layout,
                              nn::ui2d::TextBox* text_box, nn::ui2d::Layout* parts_layout) {
    if (!mMessageSet)
        return;

    sead::FixedStringBuilder<256> label;
    auto* layout_ex = static_cast<LayoutEx*>(layout);
    if (message_id) {
        switch (message_id[0]) {
        case '-':
        case '@':
            // The text is set later.
            break;
        case '=':
            CreateLayoutItemUniqueNameByPath(&label, message_id + 1, layout_ex);
            break;
        default:
            label.copy(message_id);
            break;
        }
    } else {
        // TODO: use the TextBox class.
        const auto* pane = reinterpret_cast<const nn::ui2d::Pane*>(text_box);
        CreateLayoutItemUniqueName(&label, pane->GetName(), layout_ex);
    }

    if (!label.isEmpty()) {
        const MessageString message = mMessageSet->tryFindMessage(label.cstr());
        if (message.getText()) {
            info->text = message.getText();
            info->length = message.getLength();
        }
    }

    if (info->forceAssignBufferLength != -1)
        info->bufferLength = info->forceAssignBufferLength;
}

}  // namespace eui
