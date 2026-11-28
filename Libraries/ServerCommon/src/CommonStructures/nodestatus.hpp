#pragma once

#include <string>

namespace ROD {

/**
 * @brief The NodeState enum    Determines lifecycle of a single server (node)
 */
enum class NodeState
{
    Undefined = -1,
    ErrorState,         // When node is working, but got non-critical error during operation execution
    InitState,          // Node is initing, not awailable for tasks
    IdleState,          // Node is waiting for tasks
    ProcessingState,    // Node is processing current task
    PressedState,       // Node can not process any more tasks (backpressure case)
    DeinitState,        // Node is deiniting, not awailable for tasks
};

/**
 * @brief The NodeStatus class  Node status item, used to exchange statuses
 */
class NodeStatus {
public:
    /**
     * @brief initFromString    Init node status from a string with info
     * @param source            Source string to init from
     * @return                  false if there's invalid format or values
     */
    bool initFromString(std::string_view source) noexcept;
    [[nodiscard]] std::string toString();

    [[nodiscard]] std::string getName() const;
    void setName(const std::string& iName);

    [[nodiscard]] NodeState getState() const;
    void setState(NodeState iState);

    [[nodiscard]] std::string getStateInfo() const;
    void setStateInfo(const std::string& info);

    [[nodiscard]] std::string getSpec() const;
    void setSpec(const std::string& iSpec);

    [[nodiscard]] std::string getExtraInfo() const;
    void setExtraInfo(const std::string& iExtraInfo);

private:
    // Common information
    std::string     m_name;
    NodeState       m_state {NodeState::Undefined};

    std::string     m_stateInfo;    // User-readable info (for example, task description or error text. Expect HEX format)
    std::string     m_spec;         // Specialization of a node, for future use mostly
    std::string     m_extraInfo;    // For service-specified information
};

}  // namespace ROD
