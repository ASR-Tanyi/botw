/**
 * @file ui2d_Group.h
 * @brief Groups of panes.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

class Pane;
struct ResGroup;

struct PaneLink {
    util::IntrusiveListNode m_Link;
    Pane* target;
};

class Group {
public:
    using PaneLinkList =
        util::IntrusiveList<PaneLink,
                            util::IntrusiveListMemberNodeTraits<PaneLink, &PaneLink::m_Link>>;

    Group();
    explicit Group(const char* name);
    Group(const ResGroup* block, Pane* root_pane);
    Group(const Group& other, Pane* root_pane);
    virtual ~Group();

    const char* GetName() const { return m_pName; }
    void AppendPane(Pane* pane);
    const PaneLinkList& GetPaneLinkList() const { return m_PaneLinkList; }

    /* 0x08 */ util::IntrusiveListNode m_Link;

private:
    /* 0x18 */ PaneLinkList m_PaneLinkList;
    /* 0x28 */ const char* m_pName;
    /* 0x30 */ u32 _30;
};

class GroupContainer {
public:
    using GroupList =
        util::IntrusiveList<Group, util::IntrusiveListMemberNodeTraits<Group, &Group::m_Link>>;

    GroupContainer() = default;
    ~GroupContainer();

    void AppendGroup(Group* group);
    Group* FindGroupByName(const char* name);
    const Group* FindGroupByName(const char* name) const;

    GroupList& GetGroupList() { return m_GroupList; }
    const GroupList& GetGroupList() const { return m_GroupList; }

private:
    GroupList m_GroupList;
};

}  // namespace nn::ui2d
