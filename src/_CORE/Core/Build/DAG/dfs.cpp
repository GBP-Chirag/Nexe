/*
  
 Creator : Chirag Balakrishna
 Mail : chiragbalakrishna580@gmail.com
 Version : 0.1.2
 Date : 13-12-2026
 License : GPL V3
 
 */

#ifndef NEXE_CORE_BUILD_DAG_DFS_H
#define NEXE_CORE_BUILD_DAG_DFS_H

#include <algorithm>
#include <functional>
#include <string>
#include <unordered_set>
#include <vector>

class DFS {
    /* This class implements a depth-first search (DFS) algorithm for traversing a directed acyclic graph (DAG). It provides functionality to traverse the graph in either preorder or postorder, allowing users to specify the desired traversal order. The DFS class also defines a Node structure to represent nodes in the graph, each containing a name and a list of child nodes.
    The NodeHasher struct is provided to enable hashing of Node pointers, allowing them to be used in unordered containers. Overall, this class serves as a foundation for performing DFS on a DAG, enabling efficient traversal and exploration of the graph's structure.

    */
public:
    enum class Order {
        PREORDER,
        POSTORDER
    };

    struct Node final {
        std::string name;
        std::vector<Node*> children;

        explicit Node(const std::string& name)
            : name(name) {}
    };

    struct NodeHasher final {
        std::size_t operator()(const Node* node) const noexcept {
            return std::hash<const Node*>{}(node);
        }
    };

    explicit DFS(Order order = Order::PREORDER,
                 std::function<bool(const Node*, const Node*)> edgeOrder = nullptr,
                 bool transpose = false)
        : order(order), edgeOrder(edgeOrder), transpose(transpose) {}

    std::vector<const Node*> traverse(const Node* root) {
        std::vector<const Node*> result;
        std::unordered_set<const Node*, NodeHasher> visited;

        std::function<void(const Node*)> visit;
        visit = [&](const Node* node) {
            if (node == nullptr || !visited.insert(node).second) {
                return;
            }

            std::vector<Node*> children = node->children;
            if (edgeOrder) {
                std::sort(children.begin(), children.end(),
                          [this](const Node* lhs, const Node* rhs) {
                              return edgeOrder(lhs, rhs);
                          });
            }
            if (transpose) {
                std::reverse(children.begin(), children.end());
            }

            if (order == Order::PREORDER) {
                result.push_back(node);
            }

            for (Node* child : children) {
                visit(child);
            }

            if (order == Order::POSTORDER) {
                result.push_back(node);
            }
        };

        visit(root);
        return result;
    }

    std::vector<const Node*> dfs(const Node* root) {
        return traverse(root);
    }

private:
    Order order;
    std::function<bool(const Node*, const Node*)> edgeOrder;
    bool transpose;
};

struct ordered_node final {
    DFS::Node* node;
    DFS::Order order;

    ordered_node(DFS::Node* n, DFS::Order o)
        : node(n), order(o) {}
};

struct CompareOrderedNode final {
    bool operator()(const ordered_node& lhs, const ordered_node& rhs) const {
        return lhs.node->name < rhs.node->name;
    }
};

struct boolean_transpose final {};
std::unordered_set<DFS::Node*> marked;

#endif // NEXE_CORE_BUILD_DAG_DFS_H

