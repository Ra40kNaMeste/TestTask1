#include "node_builder_context.h"
#include "nodes.h"
#include "xml_parser.h"
#include <algorithm>
#include <memory>
#include <vector>
NodeBuilderContext::NodeBuilderContext(
    std::shared_ptr<System> system,
    const std::map<BlockTypes, std::shared_ptr<INodeBuilder>> &builders) {
  _system = system;
  _builders = builders;
}

std::vector<std::string> NodeBuilderContext::interpret_previous(int id) {
  auto blocks = get_previous_blocks(id);
  std::vector<std::string> res;
  for (auto block : blocks) {
    if (std::find(_names.begin(), _names.end(), block.Name) == _names.end())
      interpret_block(block);
    res.push_back(block.Name);
  }
  return res;
}
std::vector<std::string> NodeBuilderContext::get_previous(int id) {
  auto blocks = get_previous_blocks(id);
  std::vector<std::string> res;
  for (auto block : blocks) {
    res.push_back(block.Name);
  }
  return res;
}

void NodeBuilderContext::push_node(std::shared_ptr<NodeBase> node) {
  if (std::find(_names.begin(), _names.end(), node->get_name()) ==
      _names.end()) {
    _nodes.push_back(node);
    _names.push_back(node->get_name());
  }
}
void NodeBuilderContext::lazy_push_back(std::shared_ptr<NodeBase> node) {
  _lazy_nodes.push_back(node);
}
void NodeBuilderContext::interpret_block(const Block &block) {
  _builders.at(block.BlockType)->interpret(this, block);
}

std::vector<Block> NodeBuilderContext::get_previous_blocks(int id) {
  std::vector<Block> result;

  std::vector<Line> filteredBranches;
  for (const auto &line : _system->lines) {
    if (std::find_if(line.branches.begin(), line.branches.end(),
                     [&](const Dst &i) { return i.TargetId == id; }) !=
        line.branches.end()) {
      filteredBranches.push_back(line);
    }
  }
  if (!filteredBranches.empty()) {
    std::sort(filteredBranches.begin(), filteredBranches.end(),
              [&](const Line &a, const Line &b) {
                auto dst1 = std::find_if(
                    a.branches.begin(), a.branches.end(),
                    [&](const Dst &i) { return i.TargetId == id; });
                auto dst2 = std::find_if(
                    b.branches.begin(), b.branches.end(),
                    [&](const Dst &i) { return i.TargetId == id; });
                return dst1->Port < dst2->Port;
              });
    for (auto line : filteredBranches) {
      auto block = std::find_if(
          _system->blocks.begin(), _system->blocks.end(),
          [&](const Block &block) { return block.SID == line.Src.TargetId; });
      if (block != _system->blocks.end()) {
        result.push_back(Block(*block));
      }
    }
  }
  return result;
}
std::vector<std::shared_ptr<NodeBase>> NodeBuilderContext::get_nodes() {
  for (auto node : _lazy_nodes) {
    push_node(node);
  }
  return _nodes;
}
