#pragma once

#include <nn/util/util_IntrusiveList.h>

namespace nn::util {

// FIXME: this should be defined by the SDK headers.

inline void IntrusiveListNode::LinkNext(IntrusiveListNode* first, IntrusiveListNode* last) {
    IntrusiveListNode* node = first->m_Prev;
    first->m_Prev = this;
    node->m_Next = m_Next;
    m_Next->m_Prev = node;
    m_Next = last;
}

}  // namespace nn::util
