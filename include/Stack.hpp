#ifndef STACK_HPP
#define STACK_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

/**
 * ============================================================================
 * Class Template: Stack<T>
 * End-sem concept: Class Templates (generic programming).
 *
 * Description:
 * A last-in-first-out container written once and usable for any type T,
 * including move-only types such as std::unique_ptr<Command>. It is used by
 * CommandManager for the undo and redo stacks.
 * Misuse (pop or peek on an empty stack) throws std::underflow_error.
 * ============================================================================
 */
template <typename T>
class Stack {
private:
    std::vector<T> m_items;

public:
    void push(T item) {
        m_items.push_back(std::move(item));
    }

    T pop() {
        if (m_items.empty()) {
            throw std::underflow_error("Stack::pop called on an empty stack");
        }
        T top = std::move(m_items.back());
        m_items.pop_back();
        return top;
    }

    const T& peek() const {
        if (m_items.empty()) {
            throw std::underflow_error("Stack::peek called on an empty stack");
        }
        return m_items.back();
    }

    bool empty() const noexcept { return m_items.empty(); }
    std::size_t size() const noexcept { return m_items.size(); }
    void clear() noexcept { m_items.clear(); }
};

#endif // STACK_HPP
