export module dagflow:pipeline;

import std;
import :node;


namespace dagflow {


export class Pipeline {

public:
  Pipeline() = default;

  void AddNode(Node node) { nodes_.push_back(std::move(node)); }

private:
  std::vector<Node> nodes_;
};

} // namespace dagflow