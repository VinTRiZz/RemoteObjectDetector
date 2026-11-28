#include "nodestatus.hpp"

#include <stdexcept>
#include <string>
#include <string_view>
#include <algorithm>

namespace ROD {

// FORMAT:
/*
    NodeName:NodeSpecialization
    NodeStatusInt:TaskInfo
    #EXTRAINFO#
    ExtraInfoSpace
*/
// ExtraInfoSpace -- all extra fields inserted will be treated as an extra info

static constexpr inline auto EXTRA_INFO_BEGINTEXT {"#EXTRAINFO#"};

bool NodeStatus::initFromString(std::string_view source) noexcept
{
    // Check for name / spec existance
    auto splitterNameSpecPos = source.find_first_of(':');
    auto nameSpecEndDelimPos = source.find_first_of('\n', splitterNameSpecPos);
    if ((nameSpecEndDelimPos == std::string::npos) |
        (splitterNameSpecPos == std::string::npos) |
        (splitterNameSpecPos == 0) // Empty name
        ) [[unlikely]] {
        return false;
    }

    // Check for state info
    auto splitterStatePos = source.find_first_of(':', nameSpecEndDelimPos);
    auto stateEndDelimPos = source.find_first_of('\n', splitterStatePos);
    if ((stateEndDelimPos == std::string::npos) |
        (splitterStatePos == std::string::npos) |
        (splitterStatePos == (nameSpecEndDelimPos + 1)) // Empty state
        ) [[unlikely]] {
        return false;
    }

    // Check for extra info marker
    std::string_view expectedExtraInfoStart = EXTRA_INFO_BEGINTEXT;
    const auto begPtr = source.data() + std::min(stateEndDelimPos, source.size());
    const auto endPtr = source.data() + source.size();
    auto extraInfoStart =
        std::search(begPtr, endPtr,
                    expectedExtraInfoStart.data(), expectedExtraInfoStart.data() + expectedExtraInfoStart.size());
    if (extraInfoStart == endPtr) [[unlikely]] {
        return false;
    }

    try {
        auto input = std::string(source.substr(nameSpecEndDelimPos + 1, splitterStatePos - nameSpecEndDelimPos - 1));
        std::size_t idx {};
        auto state = NodeState(std::stoi(input, &idx));
        if ((idx != input.size()) | (state > NodeState::DeinitState) | (state < NodeState::Undefined)) {
            return false;
        }
        m_state = state;
    } catch (const std::invalid_argument& ex) {
        return false;
    } catch (const std::out_of_range& ex) {
        return false;
    } catch (const std::overflow_error& ex) {
        return false;
    }

    m_name = source.substr(0, splitterNameSpecPos); // This pos is length too
    m_spec = source.substr(splitterNameSpecPos + 1, nameSpecEndDelimPos - splitterNameSpecPos - 1);
    m_stateInfo = source.substr(splitterStatePos + 1, stateEndDelimPos - splitterStatePos - 1);
    m_extraInfo = source.substr(extraInfoStart + expectedExtraInfoStart.size() - source.data() + 1);
    return true;
}

std::string NodeStatus::toString()
{
    return
        m_name + ':' + m_spec + '\n'
        + std::to_string(static_cast<int>(m_state)) + ':' + m_stateInfo + '\n'
        + EXTRA_INFO_BEGINTEXT + '\n'
        + m_extraInfo;
}

std::string NodeStatus::getName() const {
    return m_name;
}

void NodeStatus::setName(const std::string& iName) {
    m_name = iName;
}

NodeState NodeStatus::getState() const {
    return m_state;
}

void NodeStatus::setState(NodeState iState) {
    m_state = iState;
}

std::string NodeStatus::getStateInfo() const {
    return m_stateInfo;
}

void NodeStatus::setStateInfo(const std::string& info) {
    m_stateInfo = info;
}

std::string NodeStatus::getSpec() const {
    return m_spec;
}

void NodeStatus::setSpec(const std::string& iSpec) {
    m_spec = iSpec;
}

std::string NodeStatus::getExtraInfo() const {
    return m_extraInfo;
}

void NodeStatus::setExtraInfo(const std::string& iExtraInfo) {
    m_extraInfo = iExtraInfo;
}

}  // namespace ROD
