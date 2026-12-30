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

class Group {
public:
    Group();
    Group(const ResGroup* block, Pane* root_pane);
    Group(const Group& other, Pane* root_pane);
    virtual ~Group();

    const char* GetName() const { return m_Name; }
    void AppendPane(Pane* pane);

    /* 0x08 */ util::IntrusiveListNode m_Link;

private:
    /* 0x18 */ util::IntrusiveListNode m_PaneLinkList;
    /* 0x28 */ char m_Name[33];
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
