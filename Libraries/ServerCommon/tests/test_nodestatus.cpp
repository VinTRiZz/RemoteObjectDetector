#include <gtest/gtest.h>

#include "CommonStructures/nodestatus.hpp"

#include <array>
#include <string>
#include <string_view>

namespace {

using ROD::NodeState;
using ROD::NodeStatus;

std::string makeSourceRaw(std::string_view name,
                          std::string_view spec,
                          std::string_view state,
                          std::string_view stateInfo,
                          std::string_view extraInfo)
{
    std::string source;
    source.reserve(name.size() + spec.size() + state.size() + stateInfo.size() + extraInfo.size() + 32);
    source.append(name);
    source.push_back(':');
    source.append(spec);
    source.push_back('\n');
    source.append(state);
    source.push_back(':');
    source.append(stateInfo);
    source.push_back('\n');
    source.append("#EXTRAINFO#");
    source.push_back('\n');
    source.append(extraInfo);
    return source;
}

std::string makeSource(std::string_view name,
                       std::string_view spec,
                       int state,
                       std::string_view stateInfo,
                       std::string_view extraInfo)
{
    return makeSourceRaw(name, spec, std::to_string(state), stateInfo, extraInfo);
}

void expectStatusEquals(const NodeStatus& actual, const NodeStatus& expected)
{
    EXPECT_EQ(actual.getName(), expected.getName());
    EXPECT_EQ(actual.getSpec(), expected.getSpec());
    EXPECT_EQ(actual.getState(), expected.getState());
    EXPECT_EQ(actual.getStateInfo(), expected.getStateInfo());
    EXPECT_EQ(actual.getExtraInfo(), expected.getExtraInfo());
}

}  // namespace

TEST(ServerCommon_NodeStatus, FieldsAssignmentAndEquality)
{
    NodeStatus status;

    EXPECT_TRUE(status.getName().empty());
    EXPECT_EQ(status.getState(), NodeState::Undefined);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getSpec().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());

    status.setName("node-1");
    EXPECT_EQ(status.getName(), "node-1");
    EXPECT_TRUE(status.getSpec().empty());
    EXPECT_EQ(status.getState(), NodeState::Undefined);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());

    status.setSpec("detector");
    EXPECT_EQ(status.getName(), "node-1");
    EXPECT_EQ(status.getSpec(), "detector");
    EXPECT_EQ(status.getState(), NodeState::Undefined);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());

    status.setState(NodeState::ProcessingState);
    EXPECT_EQ(status.getName(), "node-1");
    EXPECT_EQ(status.getSpec(), "detector");
    EXPECT_EQ(status.getState(), NodeState::ProcessingState);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());

    status.setStateInfo("task:42");
    EXPECT_EQ(status.getStateInfo(), "task:42");
    EXPECT_TRUE(status.getExtraInfo().empty());

    status.setExtraInfo("line1\nline2");
    EXPECT_EQ(status.getExtraInfo(), "line1\nline2");

    status.setName("node-2");
    status.setSpec("processing");
    status.setState(NodeState::IdleState);
    status.setStateInfo("waiting");
    status.setExtraInfo("extra");

    NodeStatus same;
    same.setName(status.getName());
    same.setSpec(status.getSpec());
    same.setState(status.getState());
    same.setStateInfo(status.getStateInfo());
    same.setExtraInfo(status.getExtraInfo());

    expectStatusEquals(same, status);
    EXPECT_EQ(same.toString(), status.toString());

    NodeStatus copy = status;
    expectStatusEquals(copy, status);
    EXPECT_EQ(copy.toString(), status.toString());

    NodeStatus restored;
    ASSERT_TRUE(restored.initFromString(status.toString()));
    expectStatusEquals(restored, status);

    NodeStatus different = status;
    different.setName("node-3");
    EXPECT_NE(different.getName(), status.getName());
    EXPECT_NE(different.toString(), status.toString());
}

TEST(ServerCommon_NodeStatus, InitFromStringParsesEveryState)
{
    const std::array<NodeState, 7> states {
        NodeState::Undefined,
        NodeState::ErrorState,
        NodeState::InitState,
        NodeState::IdleState,
        NodeState::ProcessingState,
        NodeState::PressedState,
        NodeState::DeinitState,
    };

    for (const auto state : states) {
        SCOPED_TRACE(static_cast<int>(state));

        const auto source = makeSource("node", "spec", static_cast<int>(state), "info", "extra");

        NodeStatus status;
        ASSERT_TRUE(status.initFromString(source));
        EXPECT_EQ(status.getName(), "node");
        EXPECT_EQ(status.getSpec(), "spec");
        EXPECT_EQ(status.getState(), state);
        EXPECT_EQ(status.getStateInfo(), "info");
        EXPECT_EQ(status.getExtraInfo(), "extra");
    }
}

TEST(ServerCommon_NodeStatus, InitFromStringAcceptsEmptyOptionalFields)
{
    NodeStatus status;
    ASSERT_TRUE(status.initFromString(makeSource("node", "", 3, "", "")));

    EXPECT_EQ(status.getName(), "node");
    EXPECT_TRUE(status.getSpec().empty());
    EXPECT_EQ(status.getState(), NodeState::ProcessingState);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());
}

TEST(ServerCommon_NodeStatus, InitFromStringPreservesMultilineExtraInfo)
{
    const std::string extraInfo = "first line\nsecond line\nthird line";

    NodeStatus status;
    ASSERT_TRUE(status.initFromString(makeSource("node", "spec", 2, "info", extraInfo)));

    EXPECT_EQ(status.getName(), "node");
    EXPECT_EQ(status.getSpec(), "spec");
    EXPECT_EQ(status.getState(), NodeState::IdleState);
    EXPECT_EQ(status.getStateInfo(), "info");
    EXPECT_EQ(status.getExtraInfo(), extraInfo);
}

TEST(ServerCommon_NodeStatus, InitFromStringPreservesSpecialCharacters)
{
    const std::string spec = "spec:with:colons";
    const std::string stateInfo = "0xDEAD:BEEF: details";
    const std::string extraInfo = "#EXTRAINFO# inside extra info\nline2";

    NodeStatus status;
    ASSERT_TRUE(status.initFromString(makeSource("node", spec, 4, stateInfo, extraInfo)));

    EXPECT_EQ(status.getName(), "node");
    EXPECT_EQ(status.getSpec(), spec);
    EXPECT_EQ(status.getState(), NodeState::PressedState);
    EXPECT_EQ(status.getStateInfo(), stateInfo);
    EXPECT_EQ(status.getExtraInfo(), extraInfo);
}

TEST(ServerCommon_NodeStatus, InitFromStringReplacesPreviousContent)
{
    NodeStatus status;
    ASSERT_TRUE(status.initFromString(makeSource("first", "spec1", 1, "info1", "extra1")));
    ASSERT_TRUE(status.initFromString(makeSource("second", "", 5, "", "")));

    EXPECT_EQ(status.getName(), "second");
    EXPECT_TRUE(status.getSpec().empty());
    EXPECT_EQ(status.getState(), NodeState::DeinitState);
    EXPECT_TRUE(status.getStateInfo().empty());
    EXPECT_TRUE(status.getExtraInfo().empty());
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsEmptyOrIncompleteString)
{
    NodeStatus status;

    EXPECT_FALSE(status.initFromString(""));
    EXPECT_FALSE(status.initFromString("\n"));
    EXPECT_FALSE(status.initFromString("node:spec"));
    EXPECT_FALSE(status.initFromString("node:spec\n3:info"));
    EXPECT_FALSE(status.initFromString("node:spec\n"));
    EXPECT_FALSE(status.initFromString("node:spec\n3:info\n"));
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsInvalidNameSpecLine)
{
    NodeStatus status;

    EXPECT_FALSE(status.initFromString(makeSourceRaw("", "spec", "3", "info", "extra")));
    EXPECT_FALSE(status.initFromString("nodeSpec\n3:info\n#EXTRAINFO#\nextra"));
    EXPECT_FALSE(status.initFromString("node:spec#EXTRAINFO#\n3:info\n"));
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsInvalidStateLine)
{
    NodeStatus status;

    EXPECT_FALSE(status.initFromString("node:spec\n3info\n#EXTRAINFO#\nextra"));
    EXPECT_FALSE(status.initFromString("node:spec\n3:info#EXTRAINFO#extra"));
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsInvalidStateValue)
{
    const std::array<std::string, 9> states {
        "",
        "abc",
        "3abc",
        "3.5",
        "+",
        "-",
        "6",
        "-2",
        "999999999999999999999",
    };

    for (const auto& state : states) {
        SCOPED_TRACE(state);

        NodeStatus status;
        EXPECT_FALSE(status.initFromString(makeSourceRaw("node", "spec", state, "info", "extra")));
    }
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsMissingExtraInfoMarker)
{
    NodeStatus status;

    EXPECT_FALSE(status.initFromString("node:spec\n3:info\nextra"));
    EXPECT_FALSE(status.initFromString("node:spec\n3:info\n"));
}

TEST(ServerCommon_NodeStatus, InitFromStringRejectsMisplacedExtraInfoMarker)
{
    NodeStatus status;

    EXPECT_FALSE(status.initFromString("#EXTRAINFO#node:spec\n3:info\n"));
    EXPECT_FALSE(status.initFromString("node:#EXTRAINFO#spec\n3:info\n"));
    EXPECT_FALSE(status.initFromString("node:spec\n#EXTRAINFO#\n3:info\n"));
    EXPECT_FALSE(status.initFromString("node:spec\n3:#EXTRAINFO#info\nextra"));
}

TEST(ServerCommon_NodeStatus, InitFromStringFailureDoesNotChangeExistingFields)
{
    NodeStatus status;
    ASSERT_TRUE(status.initFromString(makeSource("node", "spec", 3, "info", "extra")));

    const NodeStatus expected = status;

    EXPECT_FALSE(status.initFromString(""));
    expectStatusEquals(status, expected);

    EXPECT_FALSE(status.initFromString("node:spec\ninvalid:info\n#EXTRAINFO#\nextra"));
    expectStatusEquals(status, expected);

    EXPECT_FALSE(status.initFromString("node:spec\n3:info\nextra"));
    expectStatusEquals(status, expected);
}
