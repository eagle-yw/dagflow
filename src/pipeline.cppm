export module dagflow:pipeline;

import std;
import :context;
import :node;
import :executor;

namespace dagflow {


export class Pipeline {

public:
  Pipeline() = default;

  void addNode(Node node) { 
    nodes_.insert({node.name(), std::move(node)});
  }
  
  void addEdges(std::string a, std::string b) {
    edges_[a].push_back(b);
  }

  void feed() {
    executor_->submit([]() {
      std::println("Pipeline::feed()");
    });
  }

private:
  // Detect if the directed graph described by `nodes_` and `edges_` has a cycle.
  auto hasCycle() const -> bool {
    // Kahn's algorithm: if we cannot process all nodes, there is a cycle.
    std::unordered_map<std::string, int> indeg;

    // initialize indegree for nodes we know about
    for (auto const &p : nodes_) {
      indeg.emplace(p.first, 0);
    }

    // also account for nodes mentioned in edges but not present in nodes_
    for (auto const &p : edges_) {
      indeg.try_emplace(p.first, 0);
      for (auto const &to : p.second) {
        indeg[to] += 1;
      }
    }

    std::queue<std::string> q;
    for (auto const &p : indeg) {
      if (p.second == 0) q.push(p.first);
    }

  std::size_t processed = 0;
    while (!q.empty()) {
      auto cur = q.front(); q.pop();
      ++processed;
      auto it = edges_.find(cur);
      if (it == edges_.end()) continue;
      for (auto const &nei : it->second) {
        auto it2 = indeg.find(nei);
        if (it2 == indeg.end()) continue;
        if (--(it2->second) == 0) q.push(it2->first);
      }
    }

    return processed != indeg.size();
  }

  // Return a topological ordering of node names. If a cycle exists, returns empty vector.
  auto topoSort() const -> std::vector<std::string> {
    std::unordered_map<std::string, int> indeg;
    for (auto const &p : nodes_) indeg.emplace(p.first, 0);
    for (auto const &p : edges_) {
      indeg.try_emplace(p.first, 0);
      for (auto const &to : p.second) indeg[to] += 1;
    }

    std::queue<std::string> q;
    for (auto const &p : indeg) if (p.second == 0) q.push(p.first);

    std::vector<std::string> order;
    while (!q.empty()) {
      auto cur = q.front(); q.pop();
      order.push_back(cur);
      auto it = edges_.find(cur);
      if (it == edges_.end()) continue;
      for (auto const &nei : it->second) {
        auto it2 = indeg.find(nei);
        if (it2 == indeg.end()) continue;
        if (--(it2->second) == 0) q.push(it2->first);
      }
    }

    if (order.size() != indeg.size()) return {}; // cycle detected
    return order;
  }

  // Execute nodes in topological order by calling their process(ctx).
  auto execute(Context &ctx) -> void {
    auto order = topoSort();
    if (order.empty() && hasCycle()) {
      throw std::runtime_error("Pipeline contains a cycle; cannot execute");
    }
    for (auto const &name : order) {
      auto it = nodes_.find(name);
      if (it == nodes_.end()) {
        throw std::runtime_error(std::string("Missing node for name: ") + name);
      }
      it->second.process(ctx);
    }
  }

private:
  std::unique_ptr<Executor> executor_; 
  std::map<std::string, Node> nodes_;
  std::map<std::string, std::vector<std::string>> edges_;
};

} // namespace dagflow